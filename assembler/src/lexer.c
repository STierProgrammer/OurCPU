#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "lexer.h"
#include "utils.h"

lexer_t new_lexer(const char *source)
{
    lexer_t lexer = {
        .source = source,
        .pos = 0,
    };
    return lexer;
}

token_t peek(lexer_t *lexer)
{
    size_t curr_pos = lexer->pos;
    token_t token = tokenize(lexer);
    
    lexer->pos = curr_pos;
    
    return token;
}

token_t tokenize(lexer_t *lexer)
{
    token_t token = {0};

    while (isspace(lexer->source[lexer->pos]))
    {
        lexer->pos++;
    }

    if (lexer->source[lexer->pos] == '\0')
    {
        return (token_t){
            .type = Eof,
        };
    }

    switch (lexer->source[lexer->pos])
    {
    case ';':
    {
        while (lexer->source[lexer->pos] != '\n' && lexer->source[lexer->pos])
        {
            lexer->pos++;
        }

        return tokenize(lexer);
    }
    case ':':
    {
        token = (token_t){
            .type = Colon,
        };

        lexer->pos++;
        
        return token;
    }
    case '0':
    case '1':
    case '2':
    case '3':
    case '4':
    case '5':
    case '6':
    case '7':
    case '8':
    case '9':
    {
        int base = 10;
        if (lexer->source[lexer->pos] == '0')
        {
            switch (lexer->source[lexer->pos + 1])
            {
            case 'b':
            case 'B':
                base = 2;
                lexer->pos += 2;
                break;
            case 'x':
            case 'X':
                base = 16;
                lexer->pos += 2;
                break;
            case 'o':
            case 'O':
                base = 8;
                lexer->pos += 2;
                break;
            }
        }

        int value = 0;
        while (lexer->source[lexer->pos])
        {
            int d = 100;
            char ch = lexer->source[lexer->pos];

            if (ch >= '0' && ch <= '9')
                d = ch - '0';
            else if ((ch >= 'a' && ch <= 'f') || (ch >= 'A' && ch <= 'F'))
                d = tolower(ch) - 'a' + 10;

            if (d >= base)
                break;
            value *= base;
            value += d;
            lexer->pos++;
        }

        token = (token_t){
            .type = Int,
            .as.integer = value,
        };

        return token;
    }
    default:
        if (isalpha(lexer->source[lexer->pos]) || lexer->source[lexer->pos] == '_')
        {
            size_t start = lexer->pos++;
            while (isalnum(lexer->source[lexer->pos]) || lexer->source[lexer->pos] == '_')
            {
                lexer->pos++;
            }

            string_view_t str = {
                .len = lexer->pos - start,
                .start = &lexer->source[start]};

            token = (token_t){
                .type = Identifier,
                    .as.identifier = str};

            return token;
        }
        else
        {
            token = (token_t){
                .type = Unparsable,
                .as.unparsable = lexer->source[lexer->pos],
            };

            return token;
        }
    }

    return token;
}
