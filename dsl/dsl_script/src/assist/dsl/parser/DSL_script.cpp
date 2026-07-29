#include <assist/dsl/parser/DSL_script.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

int dsl_script = GrammarParserRegistry::registerGrammarParser<DSL_script>("script");

}
