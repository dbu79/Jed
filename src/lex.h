#ifndef LEXER_H
#define LEXER_H

#include <stdlib.h>
#include "gapbuffer.h"

typedef enum {
    TOKEN_IDENTIFIER,
    TOKEN_KEYWORD,
    TOKEN_TYPE,
    TOKEN_STRING,
    TOKEN_NUMBER,
    TOKEN_COMMENT,
    TOKEN_OPERATOR,
    TOKEN_FUNCTION
} TokenType;

typedef struct {
    size_t start;
    size_t length;
    TokenType type;
} Token;

typedef struct {
    Token* tokens;
    size_t count;
    size_t capacity;
} TokenArray;

#define da_append(xs, x)\
    do {\
        if (xs->count >= xs->capacity) {\
            if (xs->capacity == 0) xs->capacity = 256;\
            else xs->capacity *= 2;\
            xs->tokens = realloc(xs->tokens, xs->capacity*sizeof(*xs->tokens));\
        }\
        xs->tokens[xs->count++] = x;\
    } while(0)

void lex(GapBuffer* gb, TokenArray* token_array);
void free_lex(TokenArray* token_array);
int get_token_color(TokenType type);

#endif // !LEXER_H
