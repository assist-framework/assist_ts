#include <tree_sitter/parser.h>
#include <stdio.h>

enum TokenType {
    RAW_CONTENT,
    TEMPLATE,
};

void *tree_sitter_grammar_assist_external_scanner_create(void) { return NULL; }

void tree_sitter_grammar_assist_external_scanner_destroy(void *payload) { (void)payload; }

unsigned tree_sitter_grammar_assist_external_scanner_serialize(void *payload,char *buffer) { (void)payload; (void)buffer; return 0; }

void tree_sitter_grammar_assist_external_scanner_deserialize(void *payload,const char *buffer,unsigned length) { (void)payload; (void)buffer; (void)length; }

bool parse_bracket(TSLexer *lexer,const bool *valid_symbols) {
    if (!valid_symbols[RAW_CONTENT]) return false;

    unsigned depth = 1;
    bool line_comment = false;
    bool xml_comment = false;
    char quote = 0;
    bool escaped = false;

    lexer->advance(lexer, true); // consume the opening '['

    while (!lexer->eof(lexer)) {
        const char c = lexer->lookahead;

        if (xml_comment) {
            if (c == '-') {
                lexer->advance(lexer, false);
                if (lexer->lookahead == '-') {
                    lexer->advance(lexer, false);
                    if (lexer->lookahead == '>') {
                        xml_comment = false;
                        lexer->advance(lexer, false);
                    }
                }
                continue;
            }
            lexer->advance(lexer, false);
            continue;
        }

        if (line_comment) {
            if (c == '\n' || c == '\r') line_comment = false;
            lexer->advance(lexer, false);
            continue;
        }

        if (quote != 0) {
            if (escaped) {
                escaped = false;
            } else if (c == '\\') {
                escaped = true;
            } else if (c == quote) {
                quote = 0;
            }
            lexer->advance(lexer, false);
            continue;
        }

        if (c == '"' || c == '\'') {
            quote = c;
            lexer->advance(lexer, false);
            continue;
        }

        if (c == '#') {
            line_comment = true;
            lexer->advance(lexer, false);
            continue;
        }

        if (c == '<') {
            // XML comments are opaque raw content. In particular, quotes and
            // brackets in their prose must not change the @xml[...] nesting.
            lexer->advance(lexer, false);
            if (lexer->lookahead == '!') {
                lexer->advance(lexer, false);
                if (lexer->lookahead == '-') {
                    lexer->advance(lexer, false);
                    if (lexer->lookahead == '-') {
                        xml_comment = true;
                        lexer->advance(lexer, false);
                    }
                }
            }
            continue;
        }

        if (c == '/') {
            // TSLexer has no separate peek operation. Consuming one slash is
            // safe because RAW_CONTENT spans the whole block. If a second slash
            // follows, brackets on the rest of the line must be ignored.
            lexer->advance(lexer, false);
            if (lexer->lookahead == '/') {
                line_comment = true;
                lexer->advance(lexer, false);
            }
            continue;
        }

        if (c == '[') {
            ++depth;
            lexer->advance(lexer, false);
            continue;
        }

        if (c == ']') {
            --depth;
            if (depth == 0) {
                lexer->mark_end(lexer);
                lexer->result_symbol = RAW_CONTENT;
                return true;
            }
            lexer->advance(lexer, false);
            continue;
        }

        lexer->advance(lexer, false);
    }

    return false;
}

bool parse_template(TSLexer *lexer,const bool *valid_symbols) {
    if (!valid_symbols[TEMPLATE]) return false;

    unsigned depth = 1;
    lexer->advance(lexer, true); //consume first <

    while (!lexer->eof(lexer)) {
        char c = lexer->lookahead;

        if (c == '<') depth++;
        else if (c == '>') {
            depth--;

            if (depth == 0) {
                lexer->mark_end(lexer);
                lexer->result_symbol = TEMPLATE;
                return true;
            }
        }

        lexer->advance(lexer, false);
    }

    return false;
}

bool tree_sitter_grammar_assist_external_scanner_scan(void *payload,TSLexer *lexer,const bool *valid_symbols) { (void)payload;

    while (!lexer->eof(lexer)) {
        char c = lexer->lookahead;

        if (c == '[') return parse_bracket(lexer, valid_symbols);
        if (c == '<') return parse_template(lexer, valid_symbols);
        if (c == ' ' || c == '\t' || c == '\n' || c == '\r') lexer->advance(lexer, true);
        else return false;
    }

    return false;
}
