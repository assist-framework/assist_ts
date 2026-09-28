#include <assist/dsl/parser/DSL_assist.h>
#include <assist/dsl/GrammarParserRegistry.h>

namespace assist::dsl {

namespace { [[maybe_unused]] constexpr int kAssistDslCommentParserRevision = 2; }

int dsl_assist = GrammarParserRegistry::registerGrammarParser<DSL_assist>("assist");

}
