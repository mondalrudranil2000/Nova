#ifndef Data_types_H
#define Data_types_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef enum {Nova_Int=10,Nova_Double=20,Nova_Dict=30} Nova_type;
struct Nova_Object{
	char* Name;
	Nova_type Type;
};
struct Nova_Int_Object{
	struct Nova_Object obj;
	int value;
};
struct Nova_Double_Object{
	struct Nova_Object obj;
	double value;
};
struct Variable_Node{
	char* key;
	struct Nova_Object* value;
	struct Variable_Node* next;
};
struct Nova_Dict_Object{
	struct Nova_Object obj;
	struct Variable_Node** Nodes;
	int size;
	int total_size;
};

void type(struct Nova_Object*);
void print(struct Nova_Object*);
unsigned long hash_function(const char*);
struct Nova_Dict_Object* init_dict(char*);
void resize_dict(struct Nova_Dict_Object*);
void set_in_dict(struct Nova_Dict_Object* , char* , struct Nova_Object*);
struct Nova_Object* get_from_dict(struct Nova_Dict_Object* , char* );

struct Nova_Object* addition(struct Nova_Object*,struct Nova_Object*);
struct Nova_Object* multiplication(struct Nova_Object*,struct Nova_Object*);
struct Nova_Object* subtraction(struct Nova_Object*,struct Nova_Object*);
struct Nova_Object* division(struct Nova_Object*,struct Nova_Object*);
#endif