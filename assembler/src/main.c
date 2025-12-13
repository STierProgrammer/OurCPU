#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stddef.h>
#include <errno.h>
#include <ctype.h>
#include <stdint.h>

#include "darray.h"
#include "lexer.h"
#include "utils.h"

static bool write_entire_file(const char* path, const uint8_t* bytes, size_t size) {
    FILE *f = fopen(path, "wb");
    if(!f) {
        fprintf(stderr, "ERROR Could not open `%s`: %s\n", path, strerror(errno));
        return false;
    }

    while(size > 0) {
        size_t n = fwrite(bytes, 1, size, f);
        if(ferror(f)) {
            fprintf(stderr, "ERROR Could not write into file `%s`: %s\n", path, strerror(errno));
            fclose(f);
            return false;
        }
        bytes += n;
        size -= n;
    }
    fclose(f);
    return true;
}

static char *read_entire_file(const char *path)
{
    FILE *f = fopen(path, "rb");
    if (!f)
    {
        log_err(strerror(errno));
        exit(EXIT_FAILURE);
    }

    fseek(f, 0, SEEK_END);
    long fsize = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *src = malloc(fsize + 1);
    fread(src, fsize, 1, f);
    src[fsize] = 0;
    fclose(f);

    return src;
}

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Error: You must provide at least 2 arguments.\n");
        fprintf(stderr, "Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    const char *path = argv[1];
    char *src = read_entire_file(path);

    lexer_t lexer = new_lexer(src);

    byte_buffer_t buffer = {0};

    token_t token = {0};
    while ((token = tokenize(&lexer)).type != Eof)
    {
        switch (token.type)
        {
        case Identifier:
        {
            string_view_t str = token.as.identifier;
            int instruction = -1;
            for (size_t i = 0; i < InstsCount; i++)
            {
                if (str.len == strlen(insts[i]) && memcmp(str.start, insts[i], str.len) == 0)
                {
                    instruction = i;
                    break;
                }
            }

            if (instruction < 0)
            {
                fprintf(stderr, "Unexpected identifier: %.*s\n", (int)str.len, str.start);
                exit(1);
            }

            uint16_t inst = 0;
            switch (instruction)
            {
            case Movi:
            {
                token = tokenize(&lexer);
                expect(token.type, Identifier, "Movi expects a register as the first operand");

                int reg = identifier_to_register(token.as.identifier);
                expect_cond(reg >= 0, "Unexpected identifier for a register");

                token = tokenize(&lexer);
                expect(token.type, Int, "Movi expects an integer as the second operand");

                int val = token.as.integer;

                inst = (Movi << 12) | (reg << 8) | (val << 0);

                break;
            }
            case Copyz: {
                token = tokenize(&lexer);
                expect(token.type, Identifier, "Expects a register as the first operand")

                int reg = identifier_to_register(token.as.identifier);
                expect_cond(reg >= 0, "Unexpected identifier for a register");

                token = tokenize(&lexer);
                expect(token.type, Identifier, "Expects a register as the second operand")

                int reg1 = identifier_to_register(token.as.identifier);
                expect_cond(reg1 >= 0, "Unexpected identifier for a register");


                token = tokenize(&lexer);
                expect(token.type, Identifier, "Expects a register as the third operand")

                int reg2 = identifier_to_register(token.as.identifier);
                expect_cond(reg2 >= 0, "Unexpected identifier for a register");

                inst = (instruction << 12) | (reg << 8) | (reg1 << 4) | (reg2 << 0);
                break;
            }
            case Load:
            case Store:
            case Add:
            case Sub:
            case Mul:
            case Div:
            case Shr:
            case Shl:
            case Xor:
            case And:
            case Or:
            case Copy:
            case Not:
            {
                token = tokenize(&lexer);
                expect(token.type, Identifier, "Expects a register as the first operand")

                    int reg = identifier_to_register(token.as.identifier);
                expect_cond(reg >= 0, "Unexpected identifier for a register");

                token = tokenize(&lexer);
                expect(token.type, Identifier, "Expects a register as the second operand")

                    int reg1 = identifier_to_register(token.as.identifier);
                expect_cond(reg1 >= 0, "Unexpected identifier for a register");

                inst = (instruction << 12) | (reg << 8) | (reg1 << 4);

                break;
            }

            default:
                break;
            }

            da_reserve(&buffer, 2);
            memcpy(buffer.items + buffer.len, &inst, sizeof(inst));
            buffer.len += sizeof(inst);

            break;
        }

        default:
            printf("Unexpected token: %d\n", token.type);
            exit(EXIT_FAILURE);
            break;
        }
    }

    const char *outfile = "../emulator/output.bin";

    if (!write_entire_file(outfile, buffer.items, buffer.len)) return 1;
    
    printf("Successfully written %zu bytes to %s\n", buffer.len, outfile);

    free(src);

    return 0;
}
