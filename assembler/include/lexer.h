#pragma once

#include <stddef.h>
#include "utils.h"

typedef enum token_type_t
{
    Unparsable,
    Identifier,
    Int,
    Colon,
    Eof
} token_type_t;

typedef struct token_t
{
    token_type_t type;
    union
    {
        string_view_t identifier;
        int integer;
        int unparsable;
    } as;
} token_t;

typedef struct lexer_t
{
    const char *source;
    size_t pos;
} lexer_t;

lexer_t new_lexer(const char *source);
token_t tokenize(lexer_t *lexer);
token_t peek(lexer_t *lexer);
