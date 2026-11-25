#pragma once

#include <assist/core/model/links/Signals.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <string>
#include <algorithm>
#include <cstring>
#include <cctype>
#include <vector>
#include <utility>
#include <unordered_set>
#include <tree_sitter/api.h>
#include <assist/core/ObjectFactory.h>
#include <assist/dsl/BaseParser.h>
#include <assist/dsl/GrammarParserRegistry.h>
#include <assist/dsl/parser/AssistCommentPreprocessor.h>

extern "C" const TSLanguage *tree_sitter_grammar_assist();

namespace assist::dsl {

class DSL_assist : public BaseDSLParser {
public:

    virtual ~DSL_assist() {}

    inline void write_indent_and_comment(std::ostream& os, int indent,ast::AstElement::Ast_Status status) {
        for (int i = 0; i < indent; ++i) {
            os << "    ";
        }
        if (status == ast::AstElement::AST_RESTORED) os << "// ";
    }

    std::string formatAttributeValue(const std::string& value) {
        bool multiline = value.find('\n') != std::string::npos ||
                         value.find('\r') != std::string::npos;

        bool has_leading_space =
            !value.empty() && std::isspace(static_cast<unsigned char>(value.front()));

        bool has_trailing_space =
            !value.empty() && std::isspace(static_cast<unsigned char>(value.back()));


        if (multiline)
        {
            return "[\n" + value + "\n]";
        }

        if (has_leading_space || has_trailing_space)
        {
            return "\"" + value + "\"";
        }

        return value;
    }

    void writeNode(std::ostream& os, const ast::AstNodeElement* node, unsigned indent) {
        const auto is_xml_route = [](const std::string& name) {
            return !name.empty() && name.front() == '/';
        };
        // AstParamContainer stores attributes in an unordered map. Serialize
        // them canonically so a load/save cycle cannot reshuffle live links.
        std::vector<std::pair<std::string, ast::AstAttribute::SPtr>> orderedAttributes;
        orderedAttributes.reserve(node->getAttributes().size());
        for (const auto& [name, value] : node->getAttributes())
            orderedAttributes.emplace_back(name, value);
        std::sort(orderedAttributes.begin(), orderedAttributes.end(),
                  [](const auto& lhs, const auto& rhs) { return lhs.first < rhs.first; });
        auto attr = node->getAttribute("name");
        if (attr == NULL) os << "Unnamed ";
        else os << attr->getValue();

        os << " : ";

        auto attr_namespace = node->getAttribute("namespace");
        if (attr_namespace)
            os << attr_namespace->getValue() << "::";

        os << node->getClassName();

        auto attr_template = node->getAttribute("template");
        if (attr_template)
            os << "<" << attr_template->getValue() << ">";

        os << "\n";

        //----------------------------------------------------
        // values
        //----------------------------------------------------

        for (const auto& [name, attr] : orderedAttributes)
        {
            if (!attr->hasValue()) continue;
            if (attr->getName() == "name") continue;

            write_indent_and_comment(os, indent + 1,
                node->getStatus() == ast::AstElement::AST_RESTORED
                ? node->getStatus() : attr->getStatus());

            os << "." << name << " = "
               << formatAttributeValue(attr->getValue())
               << "\n";
        }

        //----------------------------------------------------
        // connections
        //----------------------------------------------------

        for (const auto& [name, attr] : orderedAttributes)
        {
            for (const auto& c : attr->getConnectionPaths())
            {
               write_indent_and_comment(os, indent + 1,
                node->getStatus() == ast::AstElement::AST_RESTORED
                ? node->getStatus() : attr->getStatus());

                os << "." << name << " ~ " << c.path_node;

                if (!c.node_attribute.empty())
                    os << "." << c.node_attribute;

                os << "\n";
            }

            for (const auto& c : attr->getRestoredConnectionPaths())
            {
                write_indent_and_comment(os,indent+1,ast::AstElement::AST_RESTORED);
                os << "." << name << " ~ " << c.path_node;
                if (!c.node_attribute.empty()) os << "." << c.node_attribute;
                os << "\n";
            }
        }

        //----------------------------------------------------
        // proxy in
        //----------------------------------------------------

        for (const auto& [name, attr] : orderedAttributes)
        {
            if (!attr->isInProxyExport() || is_xml_route(name))
                continue;

           write_indent_and_comment(os, indent + 1,
                node->getStatus() == ast::AstElement::AST_RESTORED
                ? node->getStatus() : attr->getStatus());
            os << "." << name << " < " << attr->getInProxyExport() << "\n";
        }

        //----------------------------------------------------
        // proxy out
        //----------------------------------------------------

        for (const auto& [name, attr] : orderedAttributes)
        {
            if (!attr->isOutProxyExport() || is_xml_route(name))
                continue;

           write_indent_and_comment(os, indent + 1,
                node->getStatus() == ast::AstElement::AST_RESTORED
                ? node->getStatus() : attr->getStatus());
            os << "." << name << " > " << attr->getOutProxyExport() << "\n";
        }

        //----------------------------------------------------
        // multiplex in
        //----------------------------------------------------

        for (const auto& [name, attr] : orderedAttributes)
        {
            if (!attr->isInMultiplexExport() || is_xml_route(name))
                continue;

           write_indent_and_comment(os, indent + 1,
                node->getStatus() == ast::AstElement::AST_RESTORED
                ? node->getStatus() : attr->getStatus());
            os << "." << name << " { " << attr->getInMultiplexExport() << "\n";
        }

        //----------------------------------------------------
        // multiplex out
        //----------------------------------------------------

        for (const auto& [name, attr] : orderedAttributes)
        {
            if (!attr->isOutMultiplexExport() || is_xml_route(name))
                continue;

           write_indent_and_comment(os, indent + 1,
                node->getStatus() == ast::AstElement::AST_RESTORED
                ? node->getStatus() : attr->getStatus());
            os << "." << name << " } " << attr->getOutMultiplexExport() << "\n";
        }

        //----------------------------------------------------
        // children
        //----------------------------------------------------

        // TS publishes SOFA Data routes AFTER the opaque @xml[] section.
        // The AST stores the same exports on their original SOFA Data fields
        // for the XML writer. Suppress only these mirrored XML markers on a
        // temporary clone, never on the shared format-independent AST.
        std::unordered_set<std::string> routeInputs, routeOutputs;
        std::unordered_set<std::string> routeInputMux, routeOutputMux;
        for (const auto& [name, route] : orderedAttributes) {
            if (!is_xml_route(name)) continue;
            if (route->isInProxyExport()) routeInputs.insert(route->getInProxyExport());
            if (route->isOutProxyExport()) routeOutputs.insert(route->getOutProxyExport());
            if (route->isInMultiplexExport()) routeInputMux.insert(route->getInMultiplexExport());
            if (route->isOutMultiplexExport()) routeOutputMux.insert(route->getOutMultiplexExport());
        }

        for (const auto& section : node->getSections()) {
            if (section->getParser() != "xml" ||
                (routeInputs.empty() && routeOutputs.empty() &&
                 routeInputMux.empty() && routeOutputMux.empty())) {
                write_element(os, section.get(), indent + 1);
                continue;
            }

            auto xmlView = std::dynamic_pointer_cast<ast::AstSectionElement>(section->clone());
            const auto suppressMirroredMarkers = [&](const auto& self, ast::AstElement* element) -> void {
                if (auto* params = dynamic_cast<ast::AstParamContainer*>(element)) {
                    std::vector<ast::AstAttribute::SPtr> empty;
                    for (const auto& [_, attr] : params->getAttributes()) {
                        bool stripped = false;
                        if (attr->isInProxyExport() &&
                            routeInputs.count(attr->getInProxyExport())) {
                            attr->setInProxyExport("");
                            stripped = true;
                        }
                        if (attr->isOutProxyExport() &&
                            routeOutputs.count(attr->getOutProxyExport())) {
                            attr->setOutProxyExport("");
                            stripped = true;
                        }
                        if (attr->isInMultiplexExport() &&
                            routeInputMux.count(attr->getInMultiplexExport())) {
                            attr->setInMultiplexExport("");
                            stripped = true;
                        }
                        if (attr->isOutMultiplexExport() &&
                            routeOutputMux.count(attr->getOutMultiplexExport())) {
                            attr->setOutMultiplexExport("");
                            stripped = true;
                        }
                        if (stripped && !attr->hasValue() && !attr->hasConnection() &&
                            !attr->isInProxyExport() && !attr->isOutProxyExport() &&
                            !attr->isInMultiplexExport() && !attr->isOutMultiplexExport())
                            empty.push_back(attr);
                    }
                    for (auto& attr : empty) {
                        attr->setExcluded(true);
                        params->addAttribute(attr);
                    }
                }
                if (auto* nested = dynamic_cast<ast::AstNodeElement*>(element))
                    for (const auto& sub : nested->getSections())
                        self(self, sub.get());
                if (auto* nested = dynamic_cast<ast::AstSectionElement*>(element))
                    for (const auto& sub : nested->getChilds())
                        self(self, sub.get());
            };
            suppressMirroredMarkers(suppressMirroredMarkers, xmlView.get());
            write_element(os, xmlView.get(), indent + 1);
        }

        // Routes into @xml[] deliberately follow that opaque section.  This
        // keeps the public SofaRoot interface visually separate from XML and
        // lets the same AST attribute name round-trip as ./Node/Object.data.
        for (const auto& [name, attr] : orderedAttributes) {
            if (!is_xml_route(name) || !attr->isInProxyExport()) continue;
            write_indent_and_comment(os, indent + 1, attr->getStatus());
            os << "." << name << " < " << attr->getInProxyExport() << "\n";
        }
        for (const auto& [name, attr] : orderedAttributes) {
            if (!is_xml_route(name) || !attr->isOutProxyExport()) continue;
            write_indent_and_comment(os, indent + 1, attr->getStatus());
            os << "." << name << " > " << attr->getOutProxyExport() << "\n";
        }
        for (const auto& [name, attr] : orderedAttributes) {
            if (!is_xml_route(name) || !attr->isInMultiplexExport()) continue;
            write_indent_and_comment(os, indent + 1, attr->getStatus());
            os << "." << name << " { " << attr->getInMultiplexExport() << "\n";
        }
        for (const auto& [name, attr] : orderedAttributes) {
            if (!is_xml_route(name) || !attr->isOutMultiplexExport()) continue;
            write_indent_and_comment(os, indent + 1, attr->getStatus());
            os << "." << name << " } " << attr->getOutMultiplexExport() << "\n";
        }

        // Keep groups visually separated without adding a blank line after
        // every leaf node.
        if (!node->getSections().empty()) os << "\n";
    }

    bool write_section(std::ostream& os, const ast::AstSectionElement * section,unsigned indent) {
        if (section->getParser().size() && section->getParser() != "assist") {
            auto p = GrammarParserRegistry::getParser(section->getParser());
            if (p) return p->write_dsl(os,section,indent);
            std::cerr << "[Assist DSL] No parser for section '" << section->getParser() << "'" << std::endl;
            return false;
        } else {
            bool have_content = false;
            bool previous_comment = false;
            unsigned trailing_newlines = 0;
            for (const auto& child : section->getChilds()) {
                const bool is_newline = child->is<ast::AstNewLineElement>() != nullptr;
                const bool is_comment = child->is<ast::AstCommentElement>() != nullptr;
                // Consecutive comments form one block. Separate all other
                // content blocks, accounting for separators already emitted
                // by a nested node or explicitly retained in the AST.
                if (is_newline && trailing_newlines >= (have_content ? 2u : 1u)) continue;
                if (!is_newline && have_content &&
                    !(previous_comment && is_comment) && trailing_newlines < 2) {
                    os << '\n';
                    ++trailing_newlines;
                }
                std::ostringstream element;
                if (is_newline) element << '\n';
                else write_element(element, child.get(), indent);
                const auto text = element.str();
                os << text;
                for (char c : text) {
                    if (c == '\n') ++trailing_newlines;
                    else if (c != ' ' && c != '\t' && c != '\r') trailing_newlines = 0;
                }
                if (!is_newline) {
                    have_content = true;
                    previous_comment = is_comment;
                }
            }
        }

        return true;
    }

    void write_element(std::ostream& os, const ast::AstElement * child,unsigned indent) {
        // if (child->getStatus()) return;

        if (auto node = child->is<ast::AstNodeElement>()) {
            write_indent_and_comment(os,indent,node->getStatus());
            writeNode(os, node,indent);
            return;
        }

        if (auto section = child->is<ast::AstSectionElement>()) {
            if (section->getStatus() == ast::AstElement::AST_RESTORED) {
                // A section missing from the current model must be disabled
                // atomically. Commenting only "@xml [" and "]" left live XML
                // tags between those lines, silently corrupting incremental
                // TS files. Preserve all the original text as inactive source.
                std::ostringstream contents;
                if (!section->getParser().empty())
                    contents << "@" << section->getParser() << " ";
                contents << "[\n";
                write_section(contents, section, indent + 1);
                contents << "]\n";
                detail::writeDisabledSourceBlock(os, contents.str(), indent);
            } else {
                write_indent_and_comment(os, indent, section->getStatus());
                if (!section->getParser().empty())
                    os << "@" << section->getParser() << " ";
                os << "[\n";
                write_section(os, section, indent + 1);
                write_indent_and_comment(os, indent, section->getStatus());
                os << "]\n";
            }
            return;
        }

        if (child->is<ast::AstNewLineElement>()) {
            write_indent(os,indent);
            os << std::endl;
            return;
        }

        if (auto node = child->is<ast::AstCommentElement>()) {
            const auto& comment = node->getComment();
            // XML comments can contain whole disabled component subtrees.
            // Prefix EVERY line on conversion to TS; otherwise only the first
            // line is commented and the remaining XML becomes live TS input.
            std::istringstream lines(comment);
            std::string line;
            bool wroteLine = false;
            while (std::getline(lines, line)) {
                write_indent(os, indent);
                // Preserve comments already using a native TS marker.
                if (line.rfind("//", 0) != 0 && line.rfind("#", 0) != 0)
                    os << "//";
                os << line << '\n';
                wroteLine = true;
            }
            if (!wroteLine) {
                write_indent(os, indent);
                os << "//\n";
            }
            return;
        }

        std::cerr << "[Assist DSL] Element type " << typeid(*child) << " not handeled in Assist DSL" << std::endl;
    }

    bool write_dsl(std::ostream& os, const ast::AstElement* ast,unsigned indent) override {
        auto section = ast->as<ast::AstSectionElement>();
        if (!section) return false;

        return write_section(os,section,indent+1);
    }


    bool read_dsl(ast::AstElement * elmt) override {
        auto section = elmt->as<ast::AstSectionElement>();
        if (!section) return false;
        if (!section->hasSourceText()) {
            std::cerr << "[DSL Plugin] No source text provided" << std::endl;
            return false;
        }

        // Comments placed between a node header and one of its attributes used
        // to terminate the node in the Tree-sitter grammar.  Do not broaden the
        // grammar to consume arbitrary comments here: that makes a comment
        // between two nodes attach to the previous node and corrupts the tree.
        //
        // Instead, mask only comment/blank trivia whose next significant line
        // is an attribute continuation. The mask has exactly the same byte
        // length as the source, so all Tree-sitter byte offsets still refer to
        // the original text used below by parseRoot().
        const std::string & source = section->getSourceText();
        m_masked_source = detail::maskAssistSofaAttributePaths(
            detail::maskAssistAttributeTrivia(source));

        TSParser *parser = ts_parser_new();
        ts_parser_set_language(parser,tree_sitter_grammar_assist());
        TSTree *tree = ts_parser_parse_string(parser,nullptr,m_masked_source.c_str(),m_masked_source.size());
        TSNode root = ts_tree_root_node(tree);

        if (ts_node_has_error(root)) {
            printErrors(root, source.c_str());
            ts_tree_delete(tree);
            ts_parser_delete(parser);
            return false;
        }
//        std::cout << ts_node_string(root) << std::endl;;

        m_parse_error = false;
        bool res = parseRoot(source.c_str(),root,section) && !m_parse_error;

        ts_tree_delete(tree);
        ts_parser_delete(parser);

        return res;
    }

private:
    bool m_parse_error = false;
    std::string m_masked_source;

    //----------------------------------------------------------
    // Input / Output
    //----------------------------------------------------------

    std::vector<std::string> parseReference(const char * source, TSNode node) {
        std::vector<std::string> r;

        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode child = ts_node_named_child(node,i);
            r.push_back(text(source,child));
        }

        return r;
    }

    //----------------------------------------------------------
    // DSL
    //----------------------------------------------------------
    bool parseRoot(const char * source,TSNode node,ast::AstSectionElement * ast_root) {
        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode child = ts_node_named_child(node,i);
            auto type = ts_node_type(child);
            if(strcmp(type,"assist_entry")==0) { parseEntry(source,child,ast_root); }
            else std::cerr << "[AssistParser] Cannot parse " << type << ", expected assist_entry " << std::endl;
        }

        return !m_parse_error;
    }

    void parseEntry(const char * source,TSNode node,ast::AstSectionElement * ast) {
        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode child = ts_node_named_child(node,i);
            auto type = ts_node_type(child);

            if(strcmp(type,"node")==0) { parseNode(source,child,ast); }
            else if(strcmp(type,"data")==0) { parseNode(source,child,ast); }
            else if(strcmp(type,"connection")==0) { parseConnection(source,child,ast); }
            else if(strcmp(type,"comment")==0) { parseComment(source,child,ast); }
            else if(strcmp(type,"newline")==0) { parseNewline(source,child,ast); }
            else std::cerr << "[AssistParser] Canntot parse entry " << type << ", expected [node|data|bloc|connection]" << std::endl;
        }
    }

    static std::string trim(std::string value)
    {
        const auto begin = value.find_first_not_of(" \t\r\n");

        if (begin == std::string::npos)
            return {};

        const auto end = value.find_last_not_of(" \t\r\n");

        return value.substr(begin, end - begin + 1);
    }

    void parseAttributeSet(const char * source,ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(source,field(node, "attribute"));

        std::string value;

        if (auto n = field(node, "line_value"); !ts_node_is_null(n)) {
            value = text(source,n);
            value = trim(value);
        } else if (auto n = field(node, "string_value"); !ts_node_is_null(n)) {
            value = text(source,n);

            // Supprime les guillemets
            if (value.size() >= 2 && value.front() == '"' && value.back() == '"') {
                value = value.substr(1, value.size() - 2);
            }
        } else if (auto n = field(node, "raw_value"); !ts_node_is_null(n)) {
            value = text(source,n);
        }

        auto attr = ast::AstAttribute::create(attribute);
        attr->setValue(value);

        elmt->addAttribute(attr);
    }

    void parseAttributeConnection(const char * source,ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(source,field(node, "attribute"));

        auto path_dsl = field(node, "path");
        auto path_node = text(source,field(path_dsl, "path_node"));

        auto attr = ast::AstAttribute::create(attribute);

        auto path_attr_node = field(path_dsl, "path_attribute");
        if (ts_node_is_null(path_attr_node)) attr->addConnectionPath({path_node,""});
        else attr->addConnectionPath({path_node,text(source,path_attr_node)});

        elmt->addAttribute(attr);
    }

    void parseAttributeProxyIn(const char * source,ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(source,field(node, "attribute"));
        auto identifier = text(source,field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setInProxyExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseAttributeProxyOut(const char * source,ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(source,field(node, "attribute"));
        auto identifier = text(source,field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setOutProxyExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseAttributePlexIn(const char * source,ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(source,field(node, "attribute"));
        auto identifier = text(source,field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setInMultiplexExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseAttributePlexOut(const char * source,ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(source,field(node, "attribute"));
        auto identifier = text(source,field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setOutMultiplexExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseTextField(const char * source,ast::AstNodeElement* elmt, TSNode node) {
        auto parser_node = field(node, "parser");
        auto raw_content = text(source,field(node, "raw_content"));

        auto section = ast::AstSectionElement::create();
        section->setSourceText(raw_content);

        if (!ts_node_is_null(parser_node)) {
            std::string parser;
            parser = text(source,parser_node);
            section->setParser(parser);

            auto p = GrammarParserRegistry::getParser(parser);
            if (!p) {
                std::cerr << "[DSL] No parser found for parser '" << parser << "'" << std::endl;
                m_parse_error = true;
                return;
            }

            if (p->read_dsl(section.get())) {
                elmt->addSection(section);
            } else {
                m_parse_error = true;
            }
        } else {
            DSL_assist p;
            if (p.read_dsl(section.get())) {
                elmt->addSection(section);
            } else {
                m_parse_error = true;
            }
        }
    }

    void parseNodeArguments(const char * source,ast::AstNodeElement* ast_node, TSNode node) {
        auto type = ts_node_type(node);

        if (strcmp(type, "attribute_set") == 0) parseAttributeSet(source,ast_node, node);
        else if (strcmp(type, "attribute_connection") == 0) parseAttributeConnection(source,ast_node, node);
        else if (strcmp(type, "attribute_proxy_in") == 0) parseAttributeProxyIn(source,ast_node, node);
        else if (strcmp(type, "attribute_proxy_out") == 0) parseAttributeProxyOut(source,ast_node, node);
        else if (strcmp(type, "attribute_plex_in") == 0) parseAttributePlexIn(source,ast_node, node);
        else if (strcmp(type, "attribute_plex_out") == 0) parseAttributePlexOut(source,ast_node, node);
        else if (strcmp(type, "text_field") == 0) parseTextField(source,ast_node, node);
        else std::cerr << "[DSL] Cannot parse field " << type << std::endl;
    }

    void parseNode(const char * source,TSNode node,ast::AstSectionElement * section) {
        auto node_type = field(node,"type");

        auto class_name = field(node_type,"class");
        std::string className = text(source,class_name);

        std::string templateName;        
        if (!ts_node_is_null(field(node_type,"template"))) templateName = text(source,field(node_type,"template"));

        std::string namespaceName;
        uint32_t count_type = ts_node_child_count(node_type);
        for (uint32_t i = 0; i < count_type; i++) {
            TSNode child = ts_node_child(node_type, i);
            auto type = ts_node_type(child);
            if (strcmp(type,"namespace")==0) {
                if (! namespaceName.empty()) namespaceName += "::";
                namespaceName += text(source,child);
            }
        }

        auto ast_node = ast::AstNodeElement::create(className);
        if (templateName.size()) {
            auto attr_template = ast::AstAttribute::create("template");
            attr_template->setValue(templateName);
            ast_node->addAttribute(attr_template);
        }

        if (namespaceName.size()) {
            auto attr_namespace = ast::AstAttribute::create("namespace");
            attr_namespace->setValue(namespaceName);
            ast_node->addAttribute(attr_namespace);
        }

        auto attr_name = ast::AstAttribute::create("name");
        attr_name->setValue(text(source,field(node,"identifier")));
        ast_node->addAttribute(attr_name);

        uint32_t count = ts_node_child_count(node);
        for (uint32_t i = 0; i < count; i++) {
            TSNode child = ts_node_child(node, i);
            auto type = ts_node_type(child);
            if (strcmp(type,"attribute_modifier")==0) {
                parseNodeArguments(source,ast_node.get(),ts_node_child(child, 0));
            }
        }

        section->addChild(ast_node);

        // The grammar masks comments between a node declaration and its
        // attributes. Retain those comments in the AST so an incremental save
        // does not silently erase source that was needed to parse the node.
        const std::size_t end = ts_node_end_byte(node);
        for (std::size_t begin = ts_node_start_byte(node); begin < end;) {
            const std::size_t line_end = std::min(m_masked_source.find('\n', begin), end);
            std::size_t marker = begin;
            while (marker < line_end && (source[marker] == ' ' || source[marker] == '\t')) ++marker;
            if (marker < line_end && m_masked_source[marker] == ' ' &&
                (source[marker] == '#' || (source[marker] == '/' && marker + 1 < line_end && source[marker + 1] == '/'))) {
                std::size_t comment_end = line_end;
                if (comment_end > marker && source[comment_end - 1] == '\r') --comment_end;
                section->addChild(ast::AstCommentElement::create(std::string(source + marker, comment_end - marker)));
            }
            begin = line_end < end ? line_end + 1 : end;
        }
    }

    void parseComment(const char * source,TSNode node,ast::AstSectionElement * section) {
        auto comment = ast::AstCommentElement::create(text(source,node));
        section->addChild(comment);
    }

    void parseNewline(const char * source,TSNode node,ast::AstSectionElement * section) {
        // Comment serialization already terminates the line. Only retain
        // independent blank lines, not the comment token's own terminator.
        const auto end = ts_node_start_byte(node);
        auto start = end;
        while (start && source[start - 1] != '\n') --start;
        while (start < end && (source[start] == ' ' || source[start] == '\t')) ++start;
        if (start < end && (source[start] == '#' ||
            (source[start] == '/' && start + 1 < end && source[start + 1] == '/')))
        {
            // Some generated grammars group consecutive line endings in one token.
            unsigned endings = 0;
            for (auto i = end; i < ts_node_end_byte(node); ++i)
                if (source[i] == '\n') ++endings;
            if (endings <= 1) return;
        }
        auto newline = ast::AstNewLineElement::create();
        section->addChild(newline);
    }

    void parseConnection(const char * ,TSNode /*node*/,ast::AstSectionElement * /*section*/) {
       std::cerr << "PARSE CONNECTION is not yet implemented" << std::endl;
    }

};




}
