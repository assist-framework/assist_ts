#include <assist/dsl/parser/DSL_assist.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

int dsl_assist = GrammarParserRegistry::registerGrammarParser<DSL_assist>("assist");

}
