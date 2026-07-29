#include <assist/dsl/parser/DSL_plugins.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

int dsl_plugins = GrammarParserRegistry::registerGrammarParser<DSL_plugins>("plugins");

}
