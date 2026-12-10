#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum reg_t {
    A = 0, B = 1, C = 2, D = 3, RLAST = 4
};

const char reg_names[4] = {'A', 'B', 'C', 'D'};

enum opcode_t {
    MOVI = 0, ADD, SUB, MUL, DIV, IN, OUT
};

union operand_t {
    struct { enum reg_t rd, rs; }ops;
    enum reg_t rop;
    int imm;
};

struct instr_t {
    enum opcode_t opcode;
    union operand_t opnd;
};

struct reg_state_t {
    unsigned data;
    unsigned init;
};

enum reg_t int_to_reg(int x) {
    if (x == 0) return A;
    if (x == 1) return B;
    if (x == 2) return C;
    if (x == 3) return D;
    return RLAST;
}

int decoder(struct instr_t* instr, int x) {
    unsigned char cmd = x & 0xFF;
    if (cmd != x) return 0;

    if (cmd >> 7 == 0) {
        instr->opcode = MOVI;
        instr->opnd.imm = cmd;
        return 1;
    }

    if ((cmd >> 6) & 1 == 1) {
        if (cmd >> 2 == 48) instr->opcode = IN;
        else if (cmd >> 2 == 49) instr->opcode = OUT;
        else return 0;
        instr->opnd.rop = int_to_reg(cmd & 3);
        if (instr->opnd.rop == RLAST) return 0;
        return 1;
    }

    switch (cmd >> 4) {
        case 8: instr->opcode = ADD; break;
        case 9: instr->opcode = SUB; break;
        case 10: instr->opcode = MUL; break;
        case 11: instr->opcode = DIV; break;
        default: return 0;
    }

    instr->opnd.ops.rd = int_to_reg((cmd >> 2) & 3);
    instr->opnd.ops.rs = int_to_reg(cmd & 3);

    if (instr->opnd.ops.rd != RLAST && instr->opnd.ops.rs != RLAST) return 1;

    return 0;
}

void print_instr(struct instr_t instr) {
    switch (instr.opcode) {
    case MOVI: printf("MOVI %d\n", instr.opnd.imm); return;
    case IN: printf("IN %c\n", reg_names[instr.opnd.rop]); return;
    case OUT: printf("OUT %c\n", reg_names[instr.opnd.rop]); return;
    case ADD: printf("ADD %c, %c\n", reg_names[instr.opnd.ops.rd], reg_names[instr.opnd.ops.rs]); return;
    case SUB: printf("SUB %c, %c\n", reg_names[instr.opnd.ops.rd], reg_names[instr.opnd.ops.rs]); return;
    case MUL: printf("MUL %c, %c\n", reg_names[instr.opnd.ops.rd], reg_names[instr.opnd.ops.rs]); return;
    case DIV: printf("DIV %c, %c\n", reg_names[instr.opnd.ops.rd], reg_names[instr.opnd.ops.rs]); return;
    default: printf("ERROR"); return;
    }
}

int main() {
    int x, flag = 1;
    struct instr_t instr;
    while (scanf("%x", &x) == 1) {
        if (flag == 0) continue;
        flag = decoder(&instr, x);
        if (flag != 0) print_instr(instr);
        else printf("ERROR");
    }

    return 0;
}