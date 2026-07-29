#include <assist/dsl/parser/DSL_section.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

int sectionParser = GrammarParserRegistry::registerGrammarParser<DSL_section>("section");
int registeryParser = ast::AstParserRegistry::registerParser<DSL_section>();

}
