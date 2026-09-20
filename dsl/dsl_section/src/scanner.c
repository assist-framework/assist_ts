#include <tree_sitter/parser.h>
#include <stdio.h>
#include <stdbool.h>
#include <ctype.h>

enum TokenType {
    CONTENT,
};

void *tree_sitter_grammar_section_external_scanner_create(void) { return NULL; }

void tree_sitter_grammar_section_external_scanner_destroy(void *payload) { (void)payload;}

unsigned tree_sitter_grammar_section_external_scanner_serialize(void *payload,char *buffer) { (void)payload; (void)buffer; return 0; }

void tree_sitter_grammar_section_external_scanner_deserialize(void *payload,const char *buffer,unsigned length) { (void)payload; (void)buffer; (void)length;}

static void advance(TSLexer *lexer, bool skip)
{
    lexer->advance(lexer, skip);
}


__attribute__((unused)) static bool is_section_start(TSLexer *lexer)
{
    // doit être au début de ligne
    if (lexer->get_column(lexer) != 0)
        return false;

    if (lexer->lookahead != '@')
        return false;

    advance(lexer, true);

    // @ suivi d'un identifiant
    if (!isalpha(lexer->lookahead) &&
        lexer->lookahead != '_')
    {
        return false;
    }

    while (isalnum(lexer->lookahead) ||
           lexer->lookahead == '_')
    {
        advance(lexer, true);
    }

    // il faut un :
    return lexer->lookahead == ':';
}


bool tree_sitter_grammar_section_external_scanner_scan(
    void *payload,
    TSLexer *lexer,
    const bool *valid_symbols)
{ (void)payload;
    if (!valid_symbols[CONTENT])
        return false;


    bool consumed = false;


    while (!lexer->eof(lexer))
    {
        bool line_start = lexer->get_column(lexer) == 0;


        /*
         * Si on est au début d'une ligne et qu'on voit @,
         * on regarde si c'est une nouvelle section.
         */
        if (line_start && lexer->lookahead == '@')
        {
            // On ne peut pas avancer puis revenir.
            // Donc on considère simplement @ comme fin potentielle.
            break;
        }


        lexer->advance(lexer, false);
        consumed = true;
    }


    if (!consumed)
        return false;


    lexer->result_symbol = CONTENT;
    return true;
}
