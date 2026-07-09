#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Lexer.h"
#include "Data_types.h"
#include "Functions.h"
#include "Interpreter.h"
int main(int argc,char* argv[]){
	 if(argc < 2){
	  	printf("Correct format : Nova <filename>.nv");
	  	return 1;
	 }
	 struct Nova_Dict_Object* var_table = init_dict("var_table");// global variable table
	 
	 assign_builtin_funcs(var_table); // add the native function pointers
	 
	 int err = Interpret(var_table,argv[1]);// argv[1] is filename
	 if(err == 1){
	 	return 1;
	 }
	return 0;
}