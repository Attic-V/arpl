#ifndef GENERATOR_INTERNAL_H
#define GENERATOR_INTERNAL_H

struct generator_generator {
	parser_Parser parser;
	struct instruction_instruction *instructions;
	size_t count;
	size_t capacity;
	size_t current;
	int nextTemp;
};

#endif
