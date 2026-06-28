#ifndef Interpreter_H
#define Interpreter_H
#include "Data_types.h"
enum Ex_type{ AT, OP};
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
struct TokenList{
	char** tokens;
	int index;
};
struct TokenList init_t_list(char** tokens);
char* pop(struct TokenList*);
char* peek(struct TokenList*);
struct Nova_Object* eval(struct expression* exp);
struct expression* parse(struct Nova_Dict_Object* dict,struct TokenList* list, int bind);
char** Open_file(char* file);
char** tokenize(char* str);
int Interpret(struct Nova_Dict_Object* lookup_table,char* program);
// func for debugging
void print_exp(struct expression*);
#endif