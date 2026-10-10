#pragma once

#include <assist/core/model/nodes/BlockNode.h>
#include <assist/ast/AstParser.h>
#include <tree_sitter/api.h>
#include <string>

namespace assist::dsl {

/*!
 * \brief The BaseFilter class provides an interface to create proximity filter components
 */
class BaseDSLParser {
public:
    virtual ~BaseDSLParser() = default;


    virtual bool write_dsl(std::ostream& ss,const ast::AstElement * elmt, unsigned indent) = 0;

    virtual bool read_dsl(ast::AstElement * root) = 0;

    inline  std::string text(const char * source, TSNode node) {
        if(ts_node_is_null(node)) return "";
        uint32_t a = ts_node_start_byte(node);
        uint32_t b = ts_node_end_byte(node);
        return std::string(source+a,b-a);
    }

    inline std::string text(const std::string & source, TSNode node) { return text(source.c_str(),node); }

    inline TSNode field(TSNode node,const char *name) { return ts_node_child_by_field_name(node,name,strlen(name)); }

    inline void write_indent(std::ostream& os, int indent) {
        for (int i = 0; i < indent; ++i)
            os << "    ";
    }

    inline void printErrors(TSNode node, const char* source)
    {
        if (strcmp(ts_node_type(node), "ERROR") == 0)
        {
            TSPoint start = ts_node_start_point(node);
            TSPoint end   = ts_node_end_point(node);

            uint32_t begin = ts_node_start_byte(node);
            uint32_t finish = ts_node_end_byte(node);

            std::cerr
                << "[DSL] ERROR at "
                << start.row + 1 << ":" << start.column + 1
                << " -> "
                << end.row + 1 << ":" << end.column + 1
                << "text = \""
                << std::string(source + begin, finish - begin)
                << "\"\n\n";
        }

        uint32_t n = ts_node_child_count(node);
        for (uint32_t i = 0; i < n; ++i)
            printErrors(ts_node_child(node, i), source);
    }

};

}

