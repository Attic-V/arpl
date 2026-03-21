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

typedef struct {
	char _unused;
} DataTypeULong;

typedef enum {
	DataType_Boolean,
	DataType_Function,
	DataType_Pointer,
	DataType_ULong,

	DataTypeType_Count,
} DataTypeType;

struct DataType {
	DataTypeType type;
	union {
		DataTypeBoolean *boolean;
		DataTypeFunction *function;
		DataTypePointer *pointer;
		DataTypeULong *ulong;
	} as;
	DataType *next;
	DataType *previous;
};

DataType *dataType_initBoolean (void);
DataType *dataType_initFunction (DataType *returnType, DataType *parameters);
DataType *dataType_initPointer (DataType *to);
DataType *dataType_initULong (void);

DataType *dataType_smallestInt (size_t value);

bool dataType_isBoolean (DataType *t);
bool dataType_isFunction (DataType *t);
bool dataType_isPointer (DataType *t);
bool dataType_isULong (DataType *t);
bool dataType_isInt (DataType *t);

bool dataType_equal (DataType *a, DataType *b);
size_t dataType_getSize (DataType *type);
DataType *dataType_larger (DataType *a, DataType *b);

#endif
