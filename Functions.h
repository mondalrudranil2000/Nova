#ifndef FUNC_H
#define FUNC_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Nova_Object* addition(struct Nova_Object*,struct Nova_Object*);
struct Nova_Object* multiplication(struct Nova_Object*,struct Nova_Object*);
struct Nova_Object* subtraction(struct Nova_Object*,struct Nova_Object*);
struct Nova_Object* division(struct Nova_Object*,struct Nova_Object*);

struct Nova_Object* native_print(struct Nova_Object** args, int argc);
struct Nova_Object* native_abs(struct Nova_Object** args,int argc);
void assign_builtin_funcs(struct Nova_Dict_Object*);
#endif