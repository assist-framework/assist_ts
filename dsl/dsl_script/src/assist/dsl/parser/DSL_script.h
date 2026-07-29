#pragma once

#include <assist/core/model/links/Signals.h>
#include <assist/core/model/nodes/BaseNode.h>
#include <assist/dsl/AssistASTRegistry.h>
#include <assist/dsl/BaseParser.h>
#include <string>
#include <cstring>

extern "C" const TSLanguage *tree_sitter_grammar_script();

namespace assist::dsl {

class DSL_script : public BaseDSLParser {
public:

    virtual ~DSL_script() {}

    bool write_dsl(std::ostream& ,const ast::AstElement * ,unsigned ) override {
        return false;
    }

    bool read_dsl(ast::AstElement * elmt) override {
        auto section = elmt->as<ast::AstSectionElement>();
        if (!section) return false;
        if (!section->hasSourceText()) {
            std::cerr << "[DSL script] No source text provided" << std::endl;
            return false;
        }

        TSParser *parser = ts_parser_new();
        ts_parser_set_language(parser,tree_sitter_grammar_script());
        TSTree *tree = ts_parser_parse_string(parser,nullptr,section->getSourceText().c_str(),section->getSourceText().size());
        TSNode root = ts_tree_root_node(tree);

        if (ts_node_has_error(root)) {
            printErrors(root, section->getSourceText().c_str());
            return false;
        }

        bool res = parseDSL(section->getSourceText().c_str(),root);

        ts_tree_delete(tree);
        ts_parser_delete(parser);

        return res;
    }

private:
    //----------------------------------------------------------
    // Input / Output
    //----------------------------------------------------------

    std::vector<std::string> parseReference(const char * source,TSNode node) {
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
    bool parseDSL(const char * source,TSNode node) {
        uint32_t n = ts_node_named_child_count(node);

        for(uint32_t i=0;i<n;i++) {
            TSNode statement = ts_node_named_child(node,i);
            TSNode child = ts_node_named_child(statement,0);

            if(strcmp(ts_node_type(child),"assignment")==0) {
                auto expr = parseExpressionStatement(source,child);
                if (expr) Program::getProgram().expressions.push_back(std::move(expr));
            }
        }

        return true;
    }

    ValuePtr parseValue(const char * source,TSNode node) {
        const char *type = ts_node_type(node);
        if(strcmp(type,"identifier")==0) return IdValue::make(text(source,node));
        else if(strcmp(type,"string")==0) return StringValue::make(text(source,node));
        else if(strcmp(type,"number")==0)  return NumberValue::make(text(source,node));
        else if(strcmp(type,"boolean")==0)  return BoolValue::make(text(source,node));
        else if(strcmp(type,"reference")==0) return RefValue::make(text(source,field(node,"identifier")),
                                                                   text(source,field(node,"attribue")));
        else if(strcmp(type,"list")==0) {
            auto list = ListValue::make();

            uint32_t n = ts_node_named_child_count(node);
            for(uint32_t i=0;i<n;i++) {
                TSNode list_e = ts_node_named_child(node,i);
                list->addElement(parseValue(source,list_e));
            }

            return list;
        }

        std::cerr << "[DSL] Cannot parse argument" << std::endl;
        return NULL;
    }

    ExpressionPtr parseExpressionStatement(const char * source,TSNode node) {
        TSNode valueNode = field(node,"value");

        if(strcmp(ts_node_type(valueNode),"literal_value")==0) {
            valueNode = ts_node_named_child(valueNode,0);
        }

        auto expr = parseExpression(source,valueNode);

        TSNode variable = field(node,"variable");
        if(! ts_node_is_null(variable)) {
            expr->variable = text(source,variable);
        }

        return expr;
    }

    ExpressionPtr parseExpression(const char * source,TSNode node) {
        if(strcmp(ts_node_type(node),"literal_value")==0)
            node = ts_node_named_child(node,0);

        if(strcmp(ts_node_type(node),"call")==0)
            return parseCallExpression(source,node);

        if(strcmp(ts_node_type(node),"type_identifier")==0)
            return parseTypeExpression(source,node);

        auto e = ValueExpression::make();
        e->value = parseValue(source,node);
        return e;
    }

    ExpressionPtr parseTypeExpression(const char * source,TSNode node) {
        auto e = TypeExpression::make();
        e->type.classname = text(source,field(node,"classname"));
        e->type.templatename = text(source,field(node,"templatename"));
        return e;
    }

    ExpressionPtr parseCallExpression(const char * source,TSNode node) {
        auto e = CallExpression::make();

        TSNode function = field(node,"function");

        if(ts_node_is_null(function)) {
            std::cout << "[DSL] ERROR no function field" << std::endl;
            return e;
        }

        e->function = text(source,function);

        TSNode args = ts_node_child_by_field_name(node,"arguments",strlen("arguments"));

        if(!ts_node_is_null(args)) {
            uint32_t n = ts_node_named_child_count(args);

            for(uint32_t i=0;i<n;i++) {
                addArgument(source,e.get(),ts_node_named_child(args,i));
            }
        }

        return e;
    }

    void addArgument(const char * source,CallExpression * e, TSNode node) {
        TSNode child = ts_node_named_child(node,0);

        const char *type = ts_node_type(child);

        if(strcmp(type,"named_argument")==0) {
            e->add_named_argument(text(source,field(child,"name")),
                                  parseExpression(source,field(child,"value")));
        } else if(strcmp(type,"regular_argmunent")==0) {
            e->add_regular_argument(text(source,child));
        }
    }
};




}

