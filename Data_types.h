#ifndef Data_types_H
#define Data_types_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef enum 
{Nova_Int=10,Nova_Double=20,Nova_Dict=30,Nova_Void=5,Nova_Builtin=50} 
Nova_type;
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
typedef struct Nova_Object* (*Nova_CFunction)(struct Nova_Object** args,int argc);
struct Nova_Builtin_Object{
	struct Nova_Object obj;
	Nova_CFunction cfunc;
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

typedef struct Nova_Object* (*Nova_CFunction)(struct Nova_Object **args,int argc);
struct Nova_Buitin_Object{
	struct Nova_Object obj;
	Nova_CFunction* cfunc;
};

void type(struct Nova_Object*);
void print(struct Nova_Object*);
unsigned long hash_function(const char*);
struct Nova_Dict_Object* init_dict(char*);
void resize_dict(struct Nova_Dict_Object*);
void set_in_dict(struct Nova_Dict_Object* , char* , struct Nova_Object*);
struct Nova_Object* get_from_dict(struct Nova_Dict_Object* , char* );

#endif
	