#include <stdio.h>
#include <stdint.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

enum
{
    R0,
    R1,
    R2,
    R3,
    R4,
    R5,
    R6,
    R7,
    R8,
    R9,
    R10,
    R11,
    R12,
    R13,
    R14,
    IP,
    RegsCount
};

enum
{
    Movi,
    Load,
    Store,
    Add,
    Sub,
    Mul,
    Div,
    Shr,
    Shl,
    Xor,
    And,
    Or,
    Not,
    Copy,
    Copyz,
    InstsCount
};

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


static const char *insts[] = {
    [Movi] = "movi",
    [Load] = "load",
    [Store] = "store",
    [Add] = "add",
    [Sub] = "sub",
    [Mul] = "mul",
    [Div] = "div",
    [Shr] = "shr",
    [Shl] = "shl",
    [Xor] = "xor",
    [And] = "and",
    [Or] = "or",
    [Not] = "not",
    [Copy] = "copy",
    [Copyz] = "copyz"};

static const char *regs[] = {
    [R0] = "r0",
    [R1] = "r1",
    [R2] = "r2",
    [R3] = "r3",
    [R4] = "r4",
    [R5] = "r5",
    [R6] = "r6",
    [R7] = "r7",
    [R8] = "r8",
    [R9] = "r9",
    [R10] = "r10",
    [R11] = "r11",
    [R12] = "r12",
    [R13] = "r13",
    [R14] = "r14",
    [IP] = "ip",
};

void disasm(uint16_t instruction, char *buffer, size_t size)
{
    int i = (instruction >> 12) & 0xF;
    switch (i)
    {
    case 0x0:
    {
        int reg = (instruction >> 8) & 0xF;
        int val = (instruction >> 0) & 0xFF;
        snprintf(buffer, size, "%s %s %d", insts[i], regs[reg], val);
        break;
    }
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x5:
    case 0x6:
    case 0x7:
    case 0x8:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    {
        int reg = (instruction >> 8) & 0xF;
        int reg1 = (instruction >> 4) & 0xF;
        snprintf(buffer, size, "%s %s %s", insts[i], regs[reg], regs[reg1]);
        break;
    }
    case 0xE:
    {
        int reg = (instruction >> 8) & 0xF;
        int reg1 = (instruction >> 4) & 0xF;
        int reg2 = (instruction >> 0) & 0xF;
        snprintf(buffer, size, "%s %s %s %s", insts[i], regs[reg], regs[reg1], regs[reg2]);
        break;
    }

    default:
    {
        break;
    }
    }
}

uint8_t read_8(emulator_t* emulator, uint8_t addr)
{
    uint8_t read = emulator->memory[addr];
    printf("At address %x read: %x\n", addr, read);
    return read;
}

void write_8(emulator_t* emulator, uint8_t addr, uint8_t val)
{
    if (addr == 0xFF)
    {
        printf("%c", val);
        return;
    }

    printf("At address %x wrote: %x\n", addr, val);
    emulator->memory[addr] = val;
}

int main(void)
{
    bool enable_debug = false;

    emulator_t emulator = {0};

    size_t size = 0;
    char *src = read_entire_file("./output.bin", &size);

    memcpy(emulator.memory, src, size);

    free(src);

    for (;;)
    {
        uint16_t instruction = *(uint16_t *)(emulator.memory + emulator.registers[IP]);

        if (enable_debug)
        {
            char buffer[128] = {0};
            disasm(instruction, buffer, 128);

            printf("0x%02x> %s", emulator.registers[IP], buffer);
            getchar();
        }

        emulator.registers[IP] += 2;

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
            emulator.registers[reg1_idx] = read_8(&emulator, emulator.registers[reg2_idx]);
            break;
        }

        case 0x2:
        {
            int reg1_idx = (instruction >> 8) & 0xF;
            int reg2_idx = (instruction >> 4) & 0xF;
            write_8(&emulator, emulator.registers[reg2_idx], emulator.registers[reg1_idx]);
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
    }

END:
    if (enable_debug)
        print_emulator_state(&emulator);
}