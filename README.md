# arpl - a random programming language
compiler for a small toy language that I built

> [!WARNING]
> This block quote is the only part of this readme guaranteed to be up to date.

## build
```
make
```

## features

### semantics
* scoping
* type checking
* type coercion

### datatypes
* u64
* bool
* pointer
* user defined structs

## examples

### functions
```arpl
fn add (a i32, b i32) i32
{
    return a + b;
}

fn main () i32
{
    return add(2, 3);
}
```

### structs
```arpl
struct SomeStruct {
    a u8
    b i32
    c bool
}
```
