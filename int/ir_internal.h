#ifndef IR_INTERNAL_H
#define IR_INTERNAL_H

struct vtable {
	void (*destroy)(ir_Instruction self);
};

struct ir_instruction {
	struct vtable *vtable;
};

struct ir_generator {
	parser_Parser parser;
	int nextTemp;
	ir_Instruction *instructions;
	int irCount;
	int irCurrent;
};

#endif
