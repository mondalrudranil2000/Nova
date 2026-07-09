#ifndef Interpreter_H
#define Interpreter_H
#include "Data_types.h"
enum Ex_type{ AT, OP, CALL};
enum Op_type{ Add=2,Sub=1,Mul=4,Div=3};
struct expression{
	enum Ex_type Type;
};
struct atom{
	struct expression ex;
	struct Nova_Object* value;
};
struct operation{
	struct expression ex;
	struct expression* Lhs;
	struct expression* Rhs;
	enum Op_type op;
};
struct call{
	struct expression ex;
	char* Name;
	struct expression** Args;
	int argc;
};

char** Open_file(char* file);
char** tokenize(char* str);
int Interpret(struct Nova_Dict_Object* lookup_table,char* program);
// func for debugging
void print_exp(struct expression*);
#endif