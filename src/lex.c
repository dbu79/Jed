#include "lex.h"
#include "gapbuffer.h"
#include <string.h>
#include <ctype.h>

static const char* keywords[] = {
    "auto",    "break",  "case",     "const",    "continue",
    "default", "do",     "else",     "enum",     "extern",
    "for",     "goto",   "if",       "register", "return",
    "sizeof", "static",   "struct",   "switch", "typedef", 
    "union", "volatile", "while",
};

static const char* types[] = {
    "int", "char", "float", "double", "void", "long", "short",
    "unsigned", "signed", "size_t"
};

static int in_list(const char* word, const char** list, size_t n){
    for (size_t i = 0; i < n; i++){
        if (strcmp(word, list[i]) == 0) return 1;
    }
    return 0;
}

#define LEN(a) (sizeof(a)/sizeof(a)[0])

static TokenType classify(GapBuffer* gb, size_t start, size_t len){
    char word[16];

    if (len >= sizeof word) return TOKEN_IDENTIFIER;
    for (size_t i = 0; i < len; i++){
        word[i] = get_char(gb, i + start);
    }
    word[len] = '\0';
    if (in_list(word, keywords, LEN(keywords))) return TOKEN_KEYWORD;
    if (in_list(word, types, LEN(keywords))) return TOKEN_TYPE;
    return TOKEN_IDENTIFIER;
}

static int is_operator(char c){
     if (c == '+'
      || c == '-'
      || c == '*'
      || c == '/'
      || c == '>'
      || c == '<'
      || c == '='
      || c == '?'
      || c == '&'
      || c == '!'
      || c == '%'
      || c == '^'
      || c == '|'
     ) return 1; 
     
     return 0;
}

void lex(GapBuffer* gb, TokenArray* tokens){
    size_t i = 0;
    size_t n = gb->text_size;
    while (i < n){
        char c = get_char(gb, i);
        size_t start = i;
        
        // Identifier, keyword, and type
        if (isalpha((unsigned char)c) || c == '_'){
            while (i < n && (isalnum((unsigned char)get_char(gb, i)) || get_char(gb, i) == '_')) i++;
            if (i > n) i = n;
            Token t = { start, i - start, classify(gb, start, i - start) };
            da_append(tokens, t);
        } 
        
        // Comment 
        else if (c == '/' && i+1 < n && get_char(gb, i + 1) == '/'){
            while (i < n && (get_char(gb, i) != '\n')) i++;
            Token t = { start, i - start, TOKEN_COMMENT };
            da_append(tokens, t);
        }

        // String (and function)
        else if (c == '"'){
            i++;
            while (i < n && (get_char(gb, i) != '"')) i++;
            if (i < n && get_char(gb, i) == '"') i++;
            if (i > n) i = n;
            Token t = { start, i - start, TOKEN_STRING };
            da_append(tokens, t);
        }
        
        // Number
        else if (isdigit((unsigned char)c)){
            while (i < n && (isalnum((unsigned char)get_char(gb, i))) || get_char(gb, i) == '.'){
                i++;
            }
            Token t = { start, i - start, TOKEN_NUMBER };
            da_append(tokens, t);

        }

        // Operator
        else if (is_operator(c)){
            Token t = { start, i, TOKEN_OPERATOR };
            da_append(tokens, t);
        }
        else i++;
    }
}

