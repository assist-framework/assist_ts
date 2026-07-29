#include <assist/ast/AstParser.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

static std::unordered_map<std::string,std::function<std::shared_ptr<BaseDSLParser>()>> s_parser;

void GrammarParserRegistry::register_internal(const std::string & name,std::function<std::shared_ptr<BaseDSLParser>()> f) {
    s_parser[name] = f;
}

std::shared_ptr<BaseDSLParser> GrammarParserRegistry::getParser(const std::string & n) {
    auto it = s_parser.find(n);
    if (it == s_parser.cend()) return NULL;
    return it->second();
}



}
