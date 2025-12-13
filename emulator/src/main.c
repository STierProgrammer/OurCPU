#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>

typedef struct emulator_t
{
    uint8_t registers[16];
    uint8_t memory[256];
} emulator_t;

#define log_err(...) fprintf(stderr, "[%s: %d]: %s\n", __FILE__, __LINE__, __VA_ARGS__)

static char *read_entire_file(const char *path, size_t *size)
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
    *size = fsize;

    char *src = malloc(fsize + 1);
    fread(src, fsize, 1, f);
    src[fsize] = 0;
    fclose(f);

    return src;
}

static void print_emulator_state(emulator_t *emulator)
{
    for (size_t i = 0; i < 16; i++)
    {
        printf("r%ld: %d\n", i, emulator->registers[i]);
    }
}

int main(void)
{

    emulator_t emulator = {0};

    size_t size = 0;
    char *src = read_entire_file("./output.bin", &size);

    memcpy(emulator.memory, src, size);

    free(src);

    uint8_t ip = 0;
    for (;;)
    {
        uint16_t instruction = *(uint16_t *)(emulator.memory + ip);
        switch ((instruction >> 12) & 0xF)
        {
        case 0x0:
        {
            int register_idx = (instruction >> 8) & 0xF;
            uint8_t value = instruction & 0xFF;
            if (register_idx == 0 && value == 69)
            {
                goto END;
            }
            emulator.registers[register_idx] = value;
            break;
        }

        case 0x1:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.memory[reg1_idx] = emulator.registers[reg2_idx];
            break;
        }

        case 0x2:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg2_idx] = emulator.memory[reg1_idx];
            break;
        }

        case 0x3:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] += emulator.registers[reg2_idx];
            break;
        }

        case 0x4:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] -= emulator.registers[reg2_idx];
            break;
        }

        case 0x5:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] *= emulator.registers[reg2_idx];
            break;
        }

        case 0x6:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] /= emulator.registers[reg2_idx];
            break;
        }

        case 0x7:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] >>= emulator.registers[reg2_idx];
            break;
        }

        case 0x8:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] <<= emulator.registers[reg2_idx];
            break;
        }

        case 0x9:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] ^= emulator.registers[reg2_idx];
            break;
        }

        case 0xA:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] &= emulator.registers[reg2_idx];
            break;
        }

        case 0xB:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] |= emulator.registers[reg2_idx];
            break;
        }

        case 0xC:
        {
            int reg_idx = (instruction >> 8) & 0xF;
            emulator.registers[reg_idx] = ~emulator.registers[reg_idx];
            break;
        }

        case 0xD:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            emulator.registers[reg1_idx] = emulator.registers[reg2_idx];
            break;
        }

        case 0xE:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            int reg3_idx = (instruction >> 0) & 0xF;
            
            if (emulator.registers[reg1_idx] == 0)
            {
                emulator.registers[reg2_idx] = emulator.registers[reg3_idx];
            }

            break;
        }

        default:
        {
            break;
        }
        }

        ip += 2;
    }

END:
    print_emulator_state(&emulator);
}