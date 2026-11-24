#pragma once

#include <assist/core/model/nodes/BlockNode.h>
#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/dsl/BaseParser.h>
#include <assist/ast/AstPluginState.h>

extern "C" const TSLanguage *tree_sitter_grammar_plugins();

namespace assist::dsl {

/*!
 * \brief The BaseFilter class provides an interface to create proximity filter components
 */
class DSL_plugins : public BaseDSLParser {
public:
    explicit DSL_plugins(bool loadPlugins = true) : m_loadPlugins(loadPlugins) {}

    virtual ~DSL_plugins() {}

    bool write_dsl(std::ostream& os,const ast::AstElement * elmt,unsigned indent) override {
        const auto * root = elmt ? elmt->is<ast::AstRootElement>() : nullptr;
        if (!root) return false;

        bool comma = false;
        for (const auto & plugin : ast::AstPluginState::modelPlugins(root)) {
            if (comma) os << ", ";
            else write_indent(os,indent+1);
            comma = true;
            os << plugin;
        }
        os << std::endl;

        return true;
    }

    bool read_dsl(ast::AstElement * elmt) override {
        auto section = elmt->as<ast::AstSectionElement>();
        if (!section) return false;
        if (!section->hasSourceText()) {
            std::cerr << "[DSL plugins] No source text provided" << std::endl;
            return false;
        }

        TSParser *parser = ts_parser_new();
        ts_parser_set_language(parser,tree_sitter_grammar_plugins());
        TSTree *tree = ts_parser_parse_string(parser,nullptr,section->getSourceText().c_str(),section->getSourceText().size());
        TSNode root = ts_tree_root_node(tree);

        if (ts_node_has_error(root)) {
            printErrors(root, section->getSourceText().c_str());
            return false;
        }

        bool res = parsePluginList(root,section);

        ts_tree_delete(tree);
        ts_parser_delete(parser);

        return res;
    }

    bool parsePluginList(TSNode node, ast::AstSectionElement * section) {
        uint32_t count = ts_node_named_child_count(node);

        bool res = true;
        for (uint32_t i = 0; i < count; i++) {
            TSNode child = ts_node_named_child(node, i);
            const char *type = ts_node_type(child);

            if (strcmp(type, "plugin_list") == 0) {
                if(! parsePlugin(child,section)) res = false;
            }
        }

        return res;
    }

    bool parsePlugin(TSNode node, ast::AstSectionElement * section) {
        uint32_t count = ts_node_named_child_count(node);

        bool res = true;
        for (uint32_t i = 0; i < count; i++) {
            TSNode child = ts_node_named_child(node, i);
            const std::string plugin = text(section->getSourceText(),child);
            ast::AstPluginState::addModelPlugin(section, plugin);
            if (m_loadPlugins && !ast::AstPluginState::loadPlugin(plugin))
                res = false;
        }
        return res;
    }


private:
    bool m_loadPlugins = true;
};

}
