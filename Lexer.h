#ifndef Lex_H
#define Lex_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct TokenList{
	char** tokens;
	int index;
};
struct TokenList init_t_list(char** tokens);
char* pop(struct TokenList*);
char* peek(struct TokenList*);
struct Nova_Object* eval(struct expression* exp,struct Nova_Dict_Object* dict);
struct expression* parse(struct Nova_Dict_Object* dict,struct TokenList* list, int bind);

#endif