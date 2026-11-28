#include <stdlib.h>

#include "data.h"
#include "data_type.h"
#include "linked_list.h"
#include "x86_gen.h"

static DataType *dataType_init (DataTypeType type);

static DataTypeBoolean *dataTypeBoolean_init (void);
static DataTypeFunction *dataTypeFunction_init (DataType *returnType, DataType *parameters);
static DataTypePointer *dataTypePointer_init (DataType *to);
static DataTypeStruct *dataTypeStruct_init (Token identifier, DataTypeMember *members);
static DataTypeU64 *dataTypeU64_init (void);

static DataType *dataType_init (DataTypeType type)
{
	DataType *t = malloc(sizeof(*t));
	t->type = type;
	dll_init(t);
	return t;
}

DataTypeMember *dataType_initMember (Token identifier, DataType *dataType, size_t index)
{
	DataTypeMember *member = malloc(sizeof(*member));
	member->identifier = identifier;
	member->dataType = dataType;
	member->index = index;
	dll_init(member);
	return member;
}

DataType *dataType_initBoolean (void)
{
	DataType *t = dataType_init(DataType_Boolean);
	t->as.boolean = dataTypeBoolean_init();
	return t;
}

static DataTypeBoolean *dataTypeBoolean_init (void)
{
	DataTypeBoolean *t = malloc(sizeof(*t));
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
	DataTypeFunction *t = malloc(sizeof(*t));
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
	DataTypePointer *t = malloc(sizeof(*t));
	t->to = to;
	return t;
}

DataType *dataType_initStruct (Token identifier, DataTypeMember *members)
{
	DataType *t = dataType_init(DataType_Struct);
	t->as.struct_ = dataTypeStruct_init(identifier, members);
	return t;
}

static DataTypeStruct *dataTypeStruct_init (Token identifier, DataTypeMember *members)
{
	DataTypeStruct *t = malloc(sizeof(*t));
	t->identifier = identifier;
	t->members = members;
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
	DataTypeU64 *t = malloc(sizeof(*t));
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

bool dataType_isStruct (DataType *t)
{
	return t->type == DataType_Struct;
}

bool dataType_isU64 (DataType *t)
{
	return t->type == DataType_U64;
}

bool dataType_isInt (DataType *t)
{
	return dataType_isIntUnsigned(t);
}

bool dataType_isIntUnsigned (DataType *t)
{
	return dataType_isU64(t);
}

bool dataType_equal (DataType *a, DataType *b)
{
	if (a->type != b->type) {
		return false;
	}
	switch (a->type) {
		case DataType_Boolean: return true;
		case DataType_Pointer: return dataType_equal(a->as.pointer->to, b->as.pointer->to);
		case DataType_Struct: return token_equal(a->as.struct_->identifier, b->as.struct_->identifier);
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
		case DataType_Struct: {
			size_t s = 0;
			for (DataTypeMember *m = t->as.struct_->members; m != NULL; m = m->next) {
				s += dataType_getSize(m->dataType);
			}
			return s;
		}
		default: return 0;
	}
}

DataType *dataType_larger (DataType *a, DataType *b)
{
	return dataType_getSize(a) > dataType_getSize(b) ? a : b;
}
