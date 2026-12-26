#include "tree_sitter/parser.h"

enum TokenType { FILL };

void *tree_sitter_rust_format_args_external_scanner_create(void) { return NULL; }

void tree_sitter_rust_format_args_external_scanner_destroy(void *payload) {}

unsigned tree_sitter_rust_format_args_external_scanner_serialize(void *payload, char *buffer) { return 0; }

void tree_sitter_rust_format_args_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {}

// format_spec := [[fill]align]...: a character is the fill only when an alignment follows it.
bool tree_sitter_rust_format_args_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
    if (!valid_symbols[FILL] || lexer->eof(lexer)) {
        return false;
    }
    lexer->advance(lexer, false);
    lexer->mark_end(lexer);
    if (lexer->lookahead != '<' && lexer->lookahead != '^' && lexer->lookahead != '>') {
        return false;
    }
    lexer->result_symbol = FILL;
    return true;
}
