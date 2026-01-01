#ifndef IR_INTERNAL_H
#define IR_INTERNAL_H

struct vtable {
	void (*destroy)(ir_Instruction self);
};

struct ir_instruction {
	struct vtable *vtable;
	int id;
	ir_Instruction next;
};

#endif
