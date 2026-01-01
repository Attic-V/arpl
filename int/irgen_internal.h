#ifndef IRGEN_INTERNAL_H
#define IRGEN_INTERNAL_H

struct irgen_generator {
	parser_Parser parser;
	int nextId;
	ir_Instruction head;
	ir_Instruction tail;
};

#endif
