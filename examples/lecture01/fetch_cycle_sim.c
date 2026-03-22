#include <stdio.h>
#include <stdbool.h>

/*
 * Очень упрощённая модель "процессора":
 * - есть аккумулятор (acc);
 * - есть счётчик команд (pc);
 * - есть "память" в виде массива инструкций;
 * - инструкции: NOP, ADD_IMM, PRINT, HALT.
 */

typedef enum {
    INS_NOP = 0,
    INS_ADD_IMM = 1,
    INS_PRINT = 2,
    INS_HALT = 3
} InstructionType;

typedef struct {
    InstructionType type;
    int operand;
} Instruction;

int main(void) {
    /* "Память" с программой:
     * acc = 0;
     * acc = acc + 5;
     * acc = acc + 7;
     * print acc;
     * halt;
     */
    Instruction memory[] = {
        {INS_NOP,      0},
        {INS_ADD_IMM,  5},
        {INS_ADD_IMM,  7},
        {INS_PRINT,    0},
        {INS_HALT,     0}
    };

    const int program_size = (int)(sizeof(memory) / sizeof(memory[0]));

    int acc = 0;        /* аккумулятор */
    int pc = 0;         /* счётчик команд (program counter) */
    bool running = true;

    printf("Starting simple fetch-decode-execute simulation...\n");

    while (running && pc >= 0 && pc < program_size) {
        /* Выборка (fetch) */
        Instruction instr = memory[pc];

        /* Декодирование и исполнение (decode + execute) */
        switch (instr.type) {
            case INS_NOP:
                printf("PC=%d: NOP\n", pc);
                pc++;
                break;
            case INS_ADD_IMM:
                printf("PC=%d: ADD_IMM %d (acc was %d)\n", pc, instr.operand, acc);
                acc += instr.operand;
                pc++;
                break;
            case INS_PRINT:
                printf("PC=%d: PRINT acc -> %d\n", pc, acc);
                pc++;
                break;
            case INS_HALT:
                printf("PC=%d: HALT\n", pc);
                running = false;
                break;
            default:
                printf("PC=%d: unknown instruction type %d, stopping.\n", pc, (int)instr.type);
                running = false;
                break;
        }
    }

    printf("Simulation finished. Final acc = %d\n", acc);

    return 0;
}

