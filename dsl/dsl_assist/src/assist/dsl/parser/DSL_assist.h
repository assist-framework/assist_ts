#pragma once

#include <assist/core/model/links/Signals.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <string>
#include <cstring>
#include <tree_sitter/api.h>
#include <assist/core/ObjectFactory.h>
#include <assist/dsl/BaseParser.h>
#include <assist/dsl/GrammarParserRegistry.h>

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

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->hasValue()) continue;
            if (attr->getName() == "name") continue;

            write_indent_and_comment(os, indent + 1,node->getStatus());

            os << "." << name << " = "
               << formatAttributeValue(attr->getValue())
               << "\n";
        }

        //----------------------------------------------------
        // connections
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            for (const auto& c : attr->getConnectionPaths())
            {
               write_indent_and_comment(os,indent+1,node->getStatus());

                os << "." << name << " ~ " << c.path_node;

                if (!c.node_attribute.empty())
                    os << "." << c.node_attribute;

                os << "\n";
            }
        }

        //----------------------------------------------------
        // proxy in
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->isInProxyExport())
                continue;

           write_indent_and_comment(os,indent+1,node->getStatus());
            os << "." << name << " < " << attr->getInProxyExport() << "\n";
        }

        //----------------------------------------------------
        // proxy out
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->isOutProxyExport())
                continue;

           write_indent_and_comment(os,indent+1,node->getStatus());
            os << "." << name << " > " << attr->getOutProxyExport() << "\n";
        }

        //----------------------------------------------------
        // multiplex in
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->isInMultiplexExport())
                continue;

           write_indent_and_comment(os,indent+1,node->getStatus());
            os << "." << name << " { " << attr->getInMultiplexExport() << "\n";
        }

        //----------------------------------------------------
        // multiplex out
        //----------------------------------------------------

        for (const auto& [name, attr] : node->getAttributes())
        {
            if (!attr->isOutMultiplexExport())
                continue;

           write_indent_and_comment(os,indent+1,node->getStatus());
            os << "." << name << " } " << attr->getOutMultiplexExport() << "\n";
        }

        //----------------------------------------------------
        // children
        //----------------------------------------------------

        for (const auto& section : node->getSections()) {
            write_element(os,section.get(),indent+1);
        }

        os << "\n";
    }

    bool write_section(std::ostream& os, const ast::AstSectionElement * section,unsigned indent) {
        if (section->getParser().size() && section->getParser() != "assist") {
            auto p = GrammarParserRegistry::getParser(section->getParser());
            if (p) return p->write_dsl(os,section,indent);
            else std::cerr << "[Assist DSL] No parser for section '" << section->getParser() << "'" << std::endl;
        } else {
            for (const auto& child : section->getChilds()) {
                write_element(os,child.get(),indent);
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
           write_indent_and_comment(os,indent,section->getStatus());
            if (section->getParser().size()) os << "@" << section->getParser() << " ";
            os << "[" << std::endl;
            write_section(os,section,indent+1);
           write_indent_and_comment(os,indent,section->getStatus());
            os << "]" << std::endl;
            return;
        }

        if (auto node = child->is<ast::AstNewLineElement>()) {
            write_indent(os,indent);
            os << std::endl;
            return;
        }

        if (auto node = child->is<ast::AstCommentElement>()) {
            write_indent(os,indent);
            os << "//" << node->getComment() << std::endl;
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

        TSParser *parser = ts_parser_new();
        ts_parser_set_language(parser,tree_sitter_grammar_assist());
        TSTree *tree = ts_parser_parse_string(parser,nullptr,section->getSourceText().c_str(),section->getSourceText().size());
        TSNode root = ts_tree_root_node(tree);

        if (ts_node_has_error(root)) {
            printErrors(root, section->getSourceText().c_str());
            // return false;
        }
//        std::cout << ts_node_string(root) << std::endl;;

        m_source = section->getSourceText().c_str();
        bool res = parseRoot(root,section);

        ts_tree_delete(tree);
        ts_parser_delete(parser);

        return res;
    }

private:
    const char * m_source;
    inline std::string text(TSNode node) { return BaseDSLParser::text(m_source,node); }

    //----------------------------------------------------------
    // Input / Output
    //----------------------------------------------------------

    std::vector<std::string> parseReference(TSNode node) {
        std::vector<std::string> r;

        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode child = ts_node_named_child(node,i);
            r.push_back(text(child));
        }

        return r;
    }

    //----------------------------------------------------------
    // DSL
    //----------------------------------------------------------
    bool parseRoot(TSNode node,ast::AstSectionElement * ast_root) {
        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode child = ts_node_named_child(node,i);
            auto type = ts_node_type(child);
            if(strcmp(type,"assist_entry")==0) { parseEntry(child,ast_root); }
            else std::cerr << "[AssistParser] Cannot parse " << type << ", expected assist_entry " << std::endl;
        }

        return true;
    }

    void parseEntry(TSNode node,ast::AstSectionElement * ast) {
        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode child = ts_node_named_child(node,i);
            auto type = ts_node_type(child);

            if(strcmp(type,"node")==0) { parseNode(child,ast); }
            else if(strcmp(type,"data")==0) { parseNode(child,ast); }
            else if(strcmp(type,"connection")==0) { parseConnection(child,ast); }
            else if(strcmp(type,"comment")==0) { parseComment(child,ast); }
            else if(strcmp(type,"newline")==0) { parseNewline(child,ast); }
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

    void parseAttributeSet(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));

        std::string value;

        if (auto n = field(node, "line_value"); !ts_node_is_null(n)) {
            value = text(n);
            value = trim(value);
        } else if (auto n = field(node, "string_value"); !ts_node_is_null(n)) {
            value = text(n);

            // Supprime les guillemets
            if (value.size() >= 2 && value.front() == '"' && value.back() == '"') {
                value = value.substr(1, value.size() - 2);
            }
        } else if (auto n = field(node, "raw_value"); !ts_node_is_null(n)) {
            value = text(n);
        }

        auto attr = ast::AstAttribute::create(attribute);
        attr->setValue(value);

        elmt->addAttribute(attr);
    }

    void parseAttributeConnection(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));

        auto path_dsl = field(node, "path");
        auto path_node = text(field(path_dsl, "path_node"));

        auto attr = ast::AstAttribute::create(attribute);

        auto path_attr_node = field(path_dsl, "path_attribute");
        if (ts_node_is_null(path_attr_node)) attr->addConnectionPath({path_node,""});
        else attr->addConnectionPath({path_node,text(path_attr_node)});

        elmt->addAttribute(attr);
    }

    void parseAttributeProxyIn(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));
        auto identifier = text(field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setInProxyExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseAttributeProxyOut(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));
        auto identifier = text(field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setOutProxyExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseAttributePlexIn(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));
        auto identifier = text(field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setInMultiplexExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseAttributePlexOut(ast::AstNodeElement* elmt, TSNode node) {
        auto attribute = text(field(node, "attribute"));
        auto identifier = text(field(node, "identifier"));

        auto attr = ast::AstAttribute::create(attribute);
        attr->setOutMultiplexExport(identifier);

        elmt->addAttribute(attr);
    }

    void parseTextField(ast::AstNodeElement* elmt, TSNode node) {
        auto parser_node = field(node, "parser");
        auto raw_content = text(field(node, "raw_content"));

        auto section = ast::AstSectionElement::create();
        section->setSourceText(raw_content);

        if (!ts_node_is_null(parser_node)) {
            std::string parser;
            parser = text(parser_node);

            auto p = GrammarParserRegistry::getParser(parser);
            if (!p) {
                std::cerr << "[DSL] No parser found for parser '" << parser << "'" << std::endl;
                return;
            }

            if (p->read_dsl(section.get())) {
                elmt->addSection(section);
            }
        } else {
            DSL_assist p;
            if (p.read_dsl(section.get())) {
                elmt->addSection(section);
            }
        }
    }

    void parseNodeArguments(ast::AstNodeElement* ast_node, TSNode node) {
        auto type = ts_node_type(node);

        if (strcmp(type, "attribute_set") == 0) parseAttributeSet(ast_node, node);
        else if (strcmp(type, "attribute_connection") == 0) parseAttributeConnection(ast_node, node);
        else if (strcmp(type, "attribute_proxy_in") == 0) parseAttributeProxyIn(ast_node, node);
        else if (strcmp(type, "attribute_proxy_out") == 0) parseAttributeProxyOut(ast_node, node);
        else if (strcmp(type, "attribute_plex_in") == 0) parseAttributePlexIn(ast_node, node);
        else if (strcmp(type, "attribute_plex_out") == 0) parseAttributePlexOut(ast_node, node);
        else if (strcmp(type, "text_field") == 0) parseTextField(ast_node, node);
        else std::cerr << "[DSL] Cannot parse field " << type << std::endl;
    }

    void parseNode(TSNode node,ast::AstSectionElement * section) {
        auto node_type = field(node,"type");

        auto class_name = field(node_type,"class");
        std::string className = text(class_name);

        std::string templateName;        
        if (!ts_node_is_null(field(node_type,"template"))) templateName = text(field(node_type,"template"));

        std::string namespaceName;
        uint32_t count_type = ts_node_child_count(node_type);
        for (uint32_t i = 0; i < count_type; i++) {
            TSNode child = ts_node_child(node_type, i);
            auto type = ts_node_type(child);
            if (strcmp(type,"namespace")==0) {
                if (! namespaceName.empty()) namespaceName += "::";
                namespaceName += text(child);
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
        attr_name->setValue(text(field(node,"identifier")));
        ast_node->addAttribute(attr_name);

        uint32_t count = ts_node_child_count(node);
        for (uint32_t i = 0; i < count; i++) {
            TSNode child = ts_node_child(node, i);
            auto type = ts_node_type(child);
            if (strcmp(type,"attribute_modifier")==0) {
                parseNodeArguments(ast_node.get(),ts_node_child(child, 0));
            }
        }

        section->addChild(ast_node);
    }

    void parseComment(TSNode node,ast::AstSectionElement * section) {
        auto comment = ast::AstCommentElement::create(text(node));
        section->addChild(comment);
    }

    void parseNewline(TSNode ,ast::AstSectionElement * section) {
        auto newline = ast::AstNewLineElement::create();
        section->addChild(newline);
    }

    void parseConnection(TSNode /*node*/,ast::AstSectionElement * /*section*/) {
       std::cerr << "PARSE CONNECTION is not yet implemented" << std::endl;
    }

};




}

