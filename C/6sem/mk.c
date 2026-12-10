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
    unsigned char data;
    unsigned char init;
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

int main() {
    int x;
    struct instr_t instr;

    int n_instr = 0, bufsz = 10;
    int* buf = malloc(bufsz * sizeof(int));

    while (scanf("%x", &x) == 1 && x != 0xf0) {
        if (bufsz == n_instr) {
            bufsz *= 2;
            int *tmp = realloc(buf, bufsz * sizeof(int));
            if (tmp == NULL) {
                printf("cannot realloc");
                return 1;
            }
            buf = tmp;
        }

        buf[n_instr] = x;
        n_instr++;
    }

    struct reg_state_t regs[RLAST];

    for (int i = 0; i < RLAST; ++i) {
        regs[i].data = 0;
        regs[i].init = 0;
    }

    for (int i = 0; i < n_instr; ++i) {
        int hex_instr = buf[i];

        decoder(&instr, hex_instr);

        if (instr.opcode == MOVI) {
            regs[D].data = instr.opnd.imm;
            regs[D].init = 1;
        }

        if (instr.opcode == IN) {
            int val = 0;
            scanf("%d", &val);
            regs[instr.opnd.rop].data = val;
            regs[instr.opnd.rop].init = 1;
        }
        
        if (instr.opcode == OUT) {
            printf("%d\n", regs[instr.opnd.rop].data);
        }

        if (instr.opcode == ADD) {
            regs[instr.opnd.ops.rd].data += regs[instr.opnd.ops.rs].data;
        }

        if (instr.opcode == SUB) {
            regs[instr.opnd.ops.rd].data -= regs[instr.opnd.ops.rs].data;
        }

        if (instr.opcode == MUL) {
            regs[instr.opnd.ops.rd].data *= regs[instr.opnd.ops.rs].data;
        }

        if (instr.opcode == DIV) {
            regs[instr.opnd.ops.rd].data /= regs[instr.opnd.ops.rs].data;
        }
    }

    free(buf);
    return 0;
}