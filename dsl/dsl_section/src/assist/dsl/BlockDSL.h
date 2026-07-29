#pragma once

#include <assist/core/model/nodes/BlockNode.h>
#include <assist/dsl/parser/DSL_section.h>

extern "C" const TSLanguage *tree_sitter_grammar_section();

namespace assist::dsl {

/*!
 * \brief The BaseFilter class provides an interface to create proximity filter components
 */
class BlockDSL : public core::BlockNode {
public:

    static const char * getDescription() {
        return "Domain Specific Language";
    }

    Params<std::string> d_dsl;

    BlockDSL()
    : d_dsl(_init("dsl","dsl text")) {}

    void init() override {
//        SectionParser parser;
//        auto sections = ast::AstSectionElement::create();
//        if (! parser.read(d_dsl.getValue(),sections.get())) {
//            std::cerr << "[BlockDSL] Cannot parse text" << std::endl;
//        }
    }

};

}
