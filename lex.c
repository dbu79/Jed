#include "lex.h"
#include <ctype.h>

static const char* keywords[] = {
    "auto",    "break",  "case",     "const",    "continue",
    "default", "do",     "else",     "enum",     "extern",
    "for",     "goto",   "if",       "register", "return",
    "signed",  "sizeof", "static",   "struct",   "switch",
    "typedef", "union",  "unsigned", "volatile", "while",
};

void lex(GapBuffer* gb, TokenArray* tokens){
    size_t i = 0;
    while (i < gb->text_size){
        char c = get_char(gb, i);

        if (isalpha(c) || c == '_'){
            size_t start = i;
            while (i < gb->text_size && (isalnum(get_char(gb, i)) || get_char(gb, i) == '_')){
                i++;
                Token t = { start, i - start, TOKEN_DEFAULT };
                da_append(tokens, t);
            }
        } else {
            i++;
        }
    }
}
