#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>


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
    *size = fsize;

    fseek(f, 0, SEEK_SET);

    char *src = malloc(fsize + 1);
    fread(src, fsize, 1, f);
    src[fsize] = 0;
    fclose(f);

    return src;
}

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

int main(int argc, char *argv[])
{
    if (argc < 2)
    {
        fprintf(stderr, "Error: You must provide at least 2 arguments.\n");
        fprintf(stderr, "Usage: %s <file_path>\n", argv[0]);
        return 1;
    }

    const char *path = argv[1];
    size_t size = 0;
    uint8_t *src = (uint8_t*)read_entire_file(path, &size);
    char buffer[128] = {0};

    for (size_t i = 0; i < size; i+=2)
    {
        disasm(((uint16_t*)src)[i/2], buffer, 128);
        printf("%s\n", buffer);
    }
}