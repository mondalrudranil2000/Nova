#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Data_types.h"
#include "Interpreter.h"
int main(int argc,char* argv[]){
	 if(argc < 2){
	  	printf("Correct format : Nova <filename>.nv");
	  	return 1;
	 }
	 struct Nova_Dict_Object* var_table = init_dict("var_table");
	 int err = Interpret(var_table,argv[1]);// argv[1] is filename
	 if(err == 1){
	 	return 1;
	 }
	print(get_from_dict(var_table,"A"));
	print(get_from_dict(var_table,"B"));
	print(get_from_dict(var_table,"C"));
	return 0;
}