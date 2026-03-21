#include "arpl/data.h"
#include "arpl/data_type.h"
#include "arpl/linked_list.h"
#include "arpl/memory.h"
#include "arpl/x86_gen.h"

static DataType *dataType_init (DataTypeType type);

static DataTypeBoolean *dataTypeBoolean_init (void);
static DataTypeFunction *dataTypeFunction_init (DataType *returnType, DataType *parameters);
static DataTypePointer *dataTypePointer_init (DataType *to);
static DataTypeU64 *dataTypeU64_init (void);

static DataType *dataType_init (DataTypeType type)
{
	DataType *t = mem_alloc(sizeof(*t));
	t->type = type;
	dll_init(t);
	return t;
}

DataType *dataType_initBoolean (void)
{
	DataType *t = dataType_init(DataType_Boolean);
	t->as.boolean = dataTypeBoolean_init();
	return t;
}

static DataTypeBoolean *dataTypeBoolean_init (void)
{
	DataTypeBoolean *t = mem_alloc(sizeof(*t));
	return t;
}

DataType *dataType_initFunction (DataType *returnType, DataType *parameters)
{
	DataType *t = dataType_init(DataType_Function);
	t->as.function = dataTypeFunction_init(returnType, parameters);
	return t;
}

static DataTypeFunction *dataTypeFunction_init (DataType *returnType, DataType *parameters)
{
	DataTypeFunction *t = mem_alloc(sizeof(*t));
	t->returnType = returnType;
	t->parameters = parameters;
	return t;
}

DataType *dataType_initPointer (DataType *to)
{
	DataType *t = dataType_init(DataType_Pointer);
	t->as.pointer = dataTypePointer_init(to);
	return t;
}

static DataTypePointer *dataTypePointer_init (DataType *to)
{
	DataTypePointer *t = mem_alloc(sizeof(*t));
	t->to = to;
	return t;
}

DataType *dataType_initU64 (void)
{
	DataType *t = dataType_init(DataType_U64);
	t->as.u64 = dataTypeU64_init();
	return t;
}

static DataTypeU64 *dataTypeU64_init (void)
{
	DataTypeU64 *t = mem_alloc(sizeof(*t));
	return t;
}

bool dataType_isBoolean (DataType *t)
{
	return t->type == DataType_Boolean;
}

bool dataType_isFunction (DataType *t)
{
	return t->type == DataType_Function;
}

bool dataType_isPointer (DataType *t)
{
	return t->type == DataType_Pointer;
}

bool dataType_isU64 (DataType *t)
{
	return t->type == DataType_U64;
}

bool dataType_isInt (DataType *t)
{
	return dataType_isU64(t);
}

bool dataType_castable (DataType *from, DataType *to)
{
	return CastTable[from->type][to->type] != NULL;
}

bool dataType_equal (DataType *a, DataType *b)
{
	if (a->type != b->type) {
		return false;
	}
	switch (a->type) {
		case DataType_Boolean: return true;
		case DataType_Pointer: return dataType_equal(a->as.pointer->to, b->as.pointer->to);
		case DataType_U64: return true;
		default: return false;
	}
}

size_t dataType_getSize (DataType *t)
{
	switch (t->type) {
		case DataType_Boolean: return BYTE;
		case DataType_Pointer: return QWORD;
		case DataType_U64: return QWORD;
		default: return 0;
	}
}

DataType *dataType_smallestInt (size_t value)
{
	size_t numBits = 0;
	for (size_t n = value; n != 0; n >>= 1, numBits++);
	if (numBits <= 8 * QWORD) return dataType_initU64();
	return NULL;
}

DataType *dataType_larger (DataType *a, DataType *b)
{
	return dataType_getSize(a) > dataType_getSize(b) ? a : b;
}
