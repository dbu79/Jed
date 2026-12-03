#include "lex.h"
#include "gapbuffer.h"
#include <string.h>
#include <ctype.h>

static const char* keywords[] = {
    "auto",    "break",  "case",     "const",    "continue",
    "default", "do",     "else",     "enum",     "extern",
    "for",     "goto",   "if",       "register", "return",
    "signed",  "sizeof", "static",   "struct",   "switch",
    "typedef", "union",  "unsigned", "volatile", "while",
};

static const char* types[] = {
    "int", "char", "float", "double", "void", "long", "short",
    "unsigned", "signed", "size_t"
};

static int in_list(const char* word, const char** list, size_t n){
    for (size_t i = 0; i < n; i++){
        if (strcmp(word, list[i])) return 1;
    }
    return 0;
}

static TokenType classify(GapBuffer* gb, size_t start, size_t len){
    char word[16];

    if (len >= sizeof word) return TOKEN_DEFAULT;
    for (size_t i = 0; i < len; i++){
        word[i] = get_char(gb, i + start);
    }
    word[len] = '\0';
    if (in_list(word, keywords, len)) return TOKEN_KEYWORD;
    if (in_list(word, types, len)) return TOKEN_TYPE;
    return TOKEN_DEFAULT;
}

void lex(GapBuffer* gb, TokenArray* tokens){
    size_t i = 0;
    while (i < gb->text_size){
        char c = get_char(gb, i);

        if (isalpha(c) || c == '_'){
            size_t start = i;
            while (i < gb->text_size && (isalnum(get_char(gb, i)) || get_char(gb, i) == '_')){
                i++;
                Token t = { start, i - start, classify(gb, start, i - start) };
                da_append(tokens, t);
            }  
        } else i++;
    }
}
