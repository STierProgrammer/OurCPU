#pragma once

#include <stdio.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

#define log_err(...) fprintf(stderr, "[%s: %d]: %s\n", __FILE__, __LINE__, __VA_ARGS__)
#define expect(found, expected, fmt, ...)                                                     \
    if (found != expected)                                                                    \
    {                                                                                         \
        fprintf(stderr, "Expected %d but found %d" fmt "\n", expected, found, ##__VA_ARGS__); \
        exit(EXIT_FAILURE);                                                                   \
    }
#define expect_cond(condition, fmt, ...)                                                      \
    if (!(condition))                                                                            \
    {                                                                                         \
        fprintf(stderr, "Expected %s to be true: " fmt "\n", #condition, ##__VA_ARGS__); \
        exit(EXIT_FAILURE);                                                                   \
    }

static inline bool is_null_terminator(char ch)
{
    return ch == '\0';
}

typedef struct string_view_t
{
    const char *start;
    size_t len;
} string_view_t;

typedef struct byte_buffer_t
{
    uint8_t *items;
    size_t len, cap;
} byte_buffer_t;

typedef struct label_backpatch_t
{
    string_view_t label;
    size_t pos;
} label_backpatch_t;

typedef enum instruction_t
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
} instruction_t;

typedef enum registers_t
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
} registers_t;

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

static int identifier_to_register(string_view_t str)
{
    for (size_t i = 0; i < RegsCount; i++)
    {
        if (str.len == strlen(regs[i]) && memcmp(str.start, regs[i], str.len) == 0)
        {
            return i;
        }
    }

    return -1;
}
