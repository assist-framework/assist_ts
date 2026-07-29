#pragma once

#include <assist/core/model/nodes/BlockNode.h>
#include <assist/dsl/BaseParser.h>

namespace assist::dsl {

/*!
 * \brief The BaseFilter class provides an interface to create proximity filter components
 */
class GrammarParserRegistry {
public:

    template<class T>
    static int registerGrammarParser(const std::string & name) {
        register_internal(name,[](){ return std::shared_ptr<BaseDSLParser>(new T()); });
        return 0;
    }

    static std::shared_ptr<BaseDSLParser> getParser(const std::string & n);

private:
    static void register_internal(const std::string & name,std::function<std::shared_ptr<BaseDSLParser>()> f);

};

}
