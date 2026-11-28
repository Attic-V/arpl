#ifndef data_type_h
#define data_type_h

#include <stdbool.h>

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
	Token identifier;
	DataTypeMember *members;
} DataTypeStruct;

struct DataTypeMember {
	Token identifier;
	DataType *dataType;
	DataTypeMember *next;
	DataTypeMember *previous;
	size_t index;
};

typedef struct {
	char _unused;
} DataTypeU64;

typedef enum {
	DataType_Boolean,
	DataType_Function,
	DataType_Pointer,
	DataType_Struct,
	DataType_U64,

	DataTypeType_Count,
} DataTypeType;

struct DataType {
	DataTypeType type;
	union {
		DataTypeBoolean *boolean;
		DataTypeFunction *function;
		DataTypePointer *pointer;
		DataTypeStruct *struct_;
		DataTypeU64 *u64;
	} as;
	DataType *next;
	DataType *previous;
};

DataType *dataType_initBoolean (void);
DataType *dataType_initFunction (DataType *returnType, DataType *parameters);
DataType *dataType_initPointer (DataType *to);
DataType *dataType_initStruct (Token identifier, DataTypeMember *members);
DataType *dataType_initU64 (void);

DataTypeMember *dataType_initMember (Token identifier, DataType *dataType, size_t index);

bool dataType_isBoolean (DataType *t);
bool dataType_isFunction (DataType *t);
bool dataType_isPointer (DataType *t);
bool dataType_isStruct (DataType *t);
bool dataType_isU64 (DataType *t);

bool dataType_isInt (DataType *t);
bool dataType_isIntSigned (DataType *t);
bool dataType_isIntUnsigned (DataType *t);

bool dataType_equal (DataType *a, DataType *b);
size_t dataType_getSize (DataType *type);
DataType *dataType_larger (DataType *a, DataType *b);

#endif
