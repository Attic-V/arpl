#ifndef arpl_DATA_TYPE_H
#define arpl_DATA_TYPE_H

#include <stdbool.h>
#include <stddef.h>

#include "token.h"

typedef struct DataType DataType;

typedef struct {
	char _unused;
} DataTypeBoolean;

typedef struct {
	DataType *returnType;
	DataType *parameters;
} DataTypeFunction;

typedef struct {
	DataType *to;
} DataTypePointer;

typedef struct DataTypeMember DataTypeMember;

typedef struct {
	struct token_token identifier;
	DataTypeMember *members;
} DataTypeStruct;

struct DataTypeMember {
	struct token_token identifier;
	DataType *dataType;
	DataTypeMember *next;
	DataTypeMember *previous;
	size_t index;
};

typedef struct {
	char _unused;
} DataTypeU16;

typedef struct {
	char _unused;
} DataTypeU32;

typedef struct {
	char _unused;
} DataTypeU64;

typedef struct {
	char _unused;
} DataTypeU8;

typedef enum {
	DataType_Boolean,
	DataType_Function,
	DataType_Pointer,
	DataType_Struct,
	DataType_U16,
	DataType_U32,
	DataType_U64,
	DataType_U8,

	DataTypeType_Count,
} DataTypeType;

struct DataType {
	DataTypeType type;
	union {
		DataTypeBoolean *boolean;
		DataTypeFunction *function;
		DataTypePointer *pointer;
		DataTypeStruct *struct_;
		DataTypeU16 *u16;
		DataTypeU32 *u32;
		DataTypeU64 *u64;
		DataTypeU8 *u8;
	} as;
	DataType *next;
	DataType *previous;
};

DataType *dataType_initBoolean (void);
DataType *dataType_initFunction (DataType *returnType, DataType *parameters);
DataType *dataType_initPointer (DataType *to);
DataType *dataType_initStruct (struct token_token identifier, DataTypeMember *members);
DataType *dataType_initU16 (void);
DataType *dataType_initU32 (void);
DataType *dataType_initU64 (void);
DataType *dataType_initU8 (void);

DataTypeMember *dataType_initMember (struct token_token identifier, DataType *dataType, size_t index);

DataType *dataType_smallestInt (size_t value);

bool dataType_isBoolean (DataType *t);
bool dataType_isFunction (DataType *t);
bool dataType_isPointer (DataType *t);
bool dataType_isStruct (DataType *t);
bool dataType_isU16 (DataType *t);
bool dataType_isU32 (DataType *t);
bool dataType_isU64 (DataType *t);
bool dataType_isU8 (DataType *t);
bool dataType_isInt (DataType *t);

bool dataType_castable (DataType *from, DataType *to);
bool dataType_equal (DataType *a, DataType *b);
size_t dataType_getSize (DataType *type);
DataType *dataType_larger (DataType *a, DataType *b);

#endif
