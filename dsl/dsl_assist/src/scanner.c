#include <tree_sitter/parser.h>
#include <stdio.h>

enum TokenType {
    RAW_CONTENT,
    TEMPLATE,
};

void *tree_sitter_grammar_assist_external_scanner_create(void) { return NULL; }

void tree_sitter_grammar_assist_external_scanner_destroy(void *payload) { (void)payload;}

unsigned tree_sitter_grammar_assist_external_scanner_serialize(void *payload,char *buffer) { (void)payload; (void)buffer; return 0; }

void tree_sitter_grammar_assist_external_scanner_deserialize(void *payload,const char *buffer,unsigned length) { (void)payload; (void)buffer; (void)length;}

bool parse_bracket(TSLexer *lexer,const bool *valid_symbols) {
    if (!valid_symbols[RAW_CONTENT]) return false;

    unsigned depth = 1;
    lexer->advance(lexer, true); //consume first [

    while (!lexer->eof(lexer)) {
        char c = lexer->lookahead;

        if (c == '[') depth++;
        else if (c == ']') {
            depth--;

            if (depth == 0) {
                lexer->mark_end(lexer);
                lexer->result_symbol = RAW_CONTENT;
                return true;
            }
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
