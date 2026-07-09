#include "Data_types.h"
void type(struct Nova_Object* obj){
	if(obj==NULL){
		printf("NULL\n");
		return;
	}
	switch(obj->Type){
		case (Nova_Int):{
			printf("Int\n");
			break;
		}
		case (Nova_Double) : {
			printf("Double\n");
			break;
		}
		case (Nova_Builtin) : {
			printf("BuiltIn function\n");
			break;
		}
		default :
			printf("Unknown data type");
	}
}
void print(struct Nova_Object* generic){
	if(generic==NULL){
		printf("NULL\n");
		return;
	}
	switch(generic->Type){
		case (Nova_Int):{
			struct Nova_Int_Object* int_obj = (struct Nova_Int_Object*) generic;
			printf("%i\n",int_obj->value);
			break;
		}
		case (Nova_Double):{
			struct Nova_Double_Object* double_obj = (struct Nova_Double_Object*) generic;
			printf("%f\n",double_obj->value);
			break;
		}
		case (Nova_Builtin):{
			printf("%s /n",generic->Name);
		}
		default : {
			printf("Invalid type");
		}
	}
}

//Characteristic functions
unsigned long hash_function(const char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = (unsigned char)*str++)) {
        hash = ((hash << 5) + hash) + c; 
    }
    return hash;
}
struct Nova_Dict_Object* init_dict(char* str){
	struct Nova_Dict_Object *temp = malloc(sizeof(struct Nova_Dict_Object));
	struct Nova_Object tempo = {str,Nova_Dict};
	temp->obj = tempo; 
	temp->Nodes = calloc(16,sizeof(struct Variable_Node*));
	temp->size = 0;
	temp->total_size = 16;
	return temp;
}
void resize_dict(struct Nova_Dict_Object* dict){
	int new_limit = dict->total_size * 2;
	struct Variable_Node** new_list = calloc(new_limit, sizeof(struct Variable_Node*));
	for(int i=0;i<dict->total_size;++i){
		struct Variable_Node* current = dict->Nodes[i];
		while(current != NULL){
			struct Variable_Node* next_node = current->next;
			unsigned long index = hash_function(current->key) % new_limit;
			current->next = new_list[index]; 
			new_list[index] = current;
			current = next_node;
		}
	}
	free(dict->Nodes);
	dict->Nodes = new_list;
	dict->total_size = new_limit;
}
void set_in_dict(struct Nova_Dict_Object* dict, char* key, struct Nova_Object *value){
	dict->size += 1;
	unsigned long index = hash_function(key) % dict->total_size;
	struct Variable_Node* current = dict->Nodes[index];
	while(current != NULL){
		if(strcmp(current->key,key)==0){
			current->value = value;    // update existing value
			return;
		}
		current = current->next;
	}
	struct Variable_Node* new_node = malloc(sizeof(struct Variable_Node));
	new_node->key = strdup(key);
	new_node->value = value;
	new_node->next = dict->Nodes[index];
	dict->Nodes[index] = new_node;
	if(((float)dict->size/dict->total_size)>=0.75){ resize_dict(dict);}
	return;
}	
struct Nova_Object* get_from_dict(struct Nova_Dict_Object* dict, char* key){
	unsigned long index = hash_function(key) % dict->total_size; // hash indexing;
	struct Variable_Node* current = dict->Nodes[index];
	while(current != NULL){
		if(strcmp(current->key,key)==0){ // search
			return current->value;
		}
		current = current->next; // index collision
	}
	return NULL;
}
