#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

enum reg_t {
    A = 0, B = 1, C = 2, D = 3, RLAST = 4
};

enum opcode_t {
    MOVI = 0, ADD = 8, SUB = 9, MUL = 10, DIV = 11, IN = 48, OUT = 49, OPLAST
};

union operand_t {
    struct { enum reg_t rd, rs; } ops;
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

enum reg_t read_reg(char rop) {
    switch(rop) {
        case 'A': return A;
        case 'B': return B;
        case 'C': return C;
        case 'D': return D;
        default: return RLAST;
    }
    return RLAST;
}

int parse_line(char* str, struct instr_t* instr) {
    char op[10];
    int imm;
    char rs, rd, rop;
    if (sscanf(str, "%s %d\n", op, &imm) == 2 && strcmp(op, "MOVI") == 0) {
        instr->opcode = MOVI;
        instr->opnd.imm = imm;
        if (imm > 256) return 0;
        return 1;
    }

    if (sscanf(str, "%s %c, %c\n", op, &rd, &rs) == 3) {
        if (strcmp(op, "ADD") == 0) instr->opcode = ADD;
        else if (strcmp(op, "SUB") == 0) instr->opcode = SUB;
        else if (strcmp(op, "DIV") == 0) instr->opcode = DIV;
        else if (strcmp(op, "MUL") == 0) instr->opcode = MUL;
        else return 0;

        instr->opnd.ops.rd = read_reg(rd);
        instr->opnd.ops.rs = read_reg(rs);
        if (instr->opnd.ops.rd == RLAST || instr->opnd.ops.rs == RLAST) return 0;
        return 1;
    }

    if (sscanf(str, "%s %c\n", op, &rop) == 2) {
        if (strcmp(op, "IN") == 0) instr->opcode = IN;
        else if (strcmp(op, "OUT") == 0) instr->opcode = OUT;
        else return 0;

        instr->opnd.rop = read_reg(rop);
        if (instr->opnd.rop == RLAST) return 0;
        return 1;
    }

    return 0;
}

int coder(struct instr_t instr) {
    switch (instr.opcode) {
        case MOVI: return instr.opnd.imm;
        case IN:
        case OUT: return (int)instr.opcode * 4 + (int)instr.opnd.rop;
        case ADD:
        case SUB:
        case MUL:
        case DIV: return (int)instr.opcode * 16 + (int)instr.opnd.ops.rd * 4 + (int)instr.opnd.ops.rs;
    }
    return -1;
}

int main() {
    struct instr_t instr;

    char str[128];
    char flag = 1;
    int n_instr = 0, bufsz = 10;

    int *buf = malloc(bufsz * sizeof(int));
    while (fgets(str, 128, stdin)) {
        if (flag == 0) continue;
        flag = parse_line(str, &instr);
        if (n_instr == bufsz) {
            bufsz*= 2;
            int * tmp = realloc(buf, bufsz * sizeof(int));
            if (tmp == NULL) {fprintf(stderr, "cannot find memory\n"); return 1;}
            buf = tmp;
        }

        if (flag == 0) {
            buf[n_instr] = -1;
        }
        else {
            buf[n_instr] = coder(instr);
        }
        n_instr++;
    }

    for (int i = 0; i < n_instr; ++i) {
        if (buf[i] != -1) printf("0x%x ", buf[i]);
        else printf("ERROR");
    }

    free(buf);
    return 0;
}
