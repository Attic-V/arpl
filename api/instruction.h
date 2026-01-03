#ifndef INSTRUCTION_H
#define INSTRUCTION_H

enum instruction_type {
	instruction_End,
	instruction_Immediate,
	instruction_Ret,
	instruction_Sum,
	instruction_Difference,
	instruction_Negation,
	instruction_Product,
};

struct instruction_instruction {
	enum instruction_type type;
	union {
		struct { int t0; int value; } immediate;
		struct { int t0; } ret;
		struct { int t0; int t1; int t2; } sum;
		struct { int t0; int t1; int t2; } difference;
		struct { int t0; int t1; } negation;
		struct { int t0; int t1; int t2; } product;
	} as;
};

char *instruction_type (enum instruction_type type);
void instruction_display (struct instruction_instruction instruction);

#endif
