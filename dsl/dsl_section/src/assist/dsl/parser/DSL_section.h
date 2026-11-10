#pragma once

#include <assist/core/model/nodes/BlockNode.h>
#include <assist/dsl/BaseParser.h>
#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/dsl/parser/DSL_plugins.h>
#include <assist/dsl/parser/DSL_assist.h>
#include <assist/dsl/parser/SectionPreamble.h>
#include <assist/ast/AstPluginState.h>
#include <algorithm>

extern "C" const TSLanguage *tree_sitter_grammar_section();

namespace assist::dsl {

/*!
 * \brief The BaseFilter class provides an interface to create proximity filter components
 */
class DSL_section : public BaseDSLParser, public ast::AstParser {
public:

    static const char * parser_name() { return "ts"; }

    static const char * parser_ext() { return ".ts"; }

    const char * getName() const override { return parser_name(); }

    bool read(std::istream& in,ast::AstElement * elmt) override {
        auto ast_root = elmt->as<ast::AstRootElement>();
        if (!ast_root) return false;

        std::ostringstream oss;
        oss << in.rdbuf();

        // The section grammar must not consume comments globally: the source
        // inside each @section is owned by that section's specialized parser.
        // Mask any free-form preamble text, retaining Tree-sitter offsets.
        const std::string source = oss.str();
        const auto preamble = detail::splitSectionPreamble(source);
        const std::string& grammarSource = preamble.grammarSource;

        TSParser *parser = ts_parser_new();
        ts_parser_set_language(parser,tree_sitter_grammar_section());
        TSTree *tree = ts_parser_parse_string(parser,nullptr,grammarSource.c_str(),grammarSource.size());
        TSNode root = ts_tree_root_node(tree);

        const bool valid = !ts_node_has_error(root);
        if (!valid)
            printErrors(root, source.c_str());

        // Dispatch original (not masked) bytes to all section parsers.
        bool res = valid && parseSection(root,source.c_str(),ast_root);
        if (res)
            ast_root->setDescription(preamble.description);

        ts_tree_delete(tree);
        ts_parser_delete(parser);

        return res;
    }

    bool read_dsl(ast::AstElement * elmt) override {
        auto section = elmt->as<ast::AstSectionElement>();
        if (!section) return false;

        if (section->getParser().empty()) {
            DSL_assist p;
            return p.read_dsl(elmt);
        } else {
            auto parser = GrammarParserRegistry::getParser(section->getParser());
            if (parser == NULL) {
                std::cerr << "[Dsl Section] error cannot find parser for section '" << section->getParser() << "'" << std::endl;
                return false;
            }
            return parser->read_dsl(section);
        }
    }

    bool parseSection(TSNode node, const char * source, ast::AstRootElement * root) {
        uint32_t count = ts_node_named_child_count(node);

        bool res = true;
        for (uint32_t i = 0; i < count; i++) {
            TSNode child = ts_node_named_child(node, i);
            const char *type = ts_node_type(child);

            if (strcmp(type, "section") == 0) {
                TSNode nameNode = ts_node_child_by_field_name(child,"name",strlen("name"));
                TSNode contentNode = ts_node_child_by_field_name(child,"content",strlen("content"));
                std::string name = text(source,nameNode);

                if (!ts_node_is_null(contentNode)) {
                    std::string content = text(source,contentNode);

                    std::string section_name = (name == "assist") ? "" : name;

                    auto section = ast::AstSectionElement::create(section_name);
                    section->setParser(name);
                    section->setSourceText(content);
                    if (read_dsl(section.get())) root->addSection(section);
                    else res = false;
                }
            }
        }

        return res;
    }

    bool write(std::ostream& ss,const ast::AstElement * elmt,unsigned indent) override {
        return write_dsl(ss,elmt,indent);
    }

    bool write_dsl(std::ostream& os,const ast::AstElement * elmt,unsigned indent) override {
        auto root = elmt->is<ast::AstRootElement>();
        if (!root) return false;

        DSL_plugins plugins;
        DSL_assist assist;

        // Keep the scene description exactly as written, including optional
        // comment markers and blank lines, across save/incremental save.
        const auto& description = root->getDescription();
        if (!description.empty()) {
            os << description;
            if (description.back() != '\n') os << '\n';
        }

        os << "@plugins:" << std::endl;
        plugins.write_dsl(os,elmt,indent);

        // A legacy .ts source can contain the *whole* model as an @xml:
        // document. On incremental save, the runtime graph is emitted as a
        // native @assist: section and that old XML section is AST_RESTORED.
        // Do not publish the entire model twice on the first migration.
        const auto liveAssistModel = std::any_of(
            root->getSections().begin(), root->getSections().end(),
            [](const auto& section) {
                return section && section->getStatus() != ast::AstElement::AST_RESTORED &&
                    (section->getParser().empty() || section->getParser() == "assist");
            });

        for (const auto& s : root->getSections()) {
            if (!s) continue;
            if (s->getSectionName() == ast::AstPluginState::ModelSectionName) continue;

            // The AST's section parser determines the serialized dialect,
            // not the section's historical name or the source extension.
            // SofaRoot's own nested XML section remains owned by its parser.
            const std::string parser = s->getParser().empty()
                ? (s->getSectionName().empty() ? "assist" : s->getSectionName())
                : s->getParser();
            if (parser == "plugins") continue; // already written above

            if (parser == "xml" &&
                s->getStatus() == ast::AstElement::AST_RESTORED &&
                liveAssistModel && s->hasSourceText()) {
                const auto& source = s->getSourceText();
                const auto first = source.find_first_not_of(" \t\r\n");
                if (first != std::string::npos &&
                    source.compare(first, 5, "<?xml") == 0)
                    continue; // replaced complete legacy model, not a fragment
            }

            auto registered = parser == "assist"
                ? nullptr : GrammarParserRegistry::getParser(parser);
            if (parser != "assist" && !registered) {
                std::cerr << "[DSL Section] Cannot serialize section: parser '"
                          << parser << "' is not registered." << std::endl;
                return false;
            }
            os << "@" << parser << ":" << std::endl;
            // A top-level XML section belongs to the XML writer, exactly as
            // nested @xml[] belongs to that writer inside a SofaRoot.
            if (parser == "assist") {
                if (!assist.write_dsl(os, s.get(), indent)) return false;
            } else if (!registered->write_dsl(os, s.get(), indent)) {
                return false;
            }
        }

        return true;
    }

};

}
