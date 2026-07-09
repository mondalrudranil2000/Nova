#include "Interpreter.h"
#include "Functions.h"
#include "Lexer.h"
#include <ctype.h>  
#include <stdbool.h>  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char** Open_file(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s \n", filename);
        return NULL;
    }
    
    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    char* buffer = malloc(filesize + 1); 
    if (buffer == NULL) {
        fclose(file);
        return NULL;
    }
    
    size_t read_bytes = fread(buffer, 1, filesize, file);
    buffer[read_bytes] = '\0';
    fclose(file);
    
    int lines_cap = 4;
    int lines_count = 0;
    char** lines = malloc(lines_cap * sizeof(char*));
    
    int i = 0;
    int len = strlen(buffer);
    
    while (i < len) {
        int start = i;
        while (i < len && buffer[i] != '\n' && buffer[i] != '\r') {
            i++;
        }
        int line_size = i - start;
        
        if (line_size > 0) {
            char* line = malloc((line_size + 1) * sizeof(char));
            strncpy(line, &buffer[start], line_size);
            line[line_size] = '\0';
            
            if (lines_count >= lines_cap) {
                lines_cap *= 2;
                lines = realloc(lines, lines_cap * sizeof(char*));
            }
            lines[lines_count++] = line;
        }
        
        while (i < len && (buffer[i] == '\n' || buffer[i] == '\r')) {
            i++;
        }
    }
    
    lines = realloc(lines, (lines_count + 1) * sizeof(char*));
    lines[lines_count] = NULL;
    free(buffer);
    return lines;
}

//helper
int is_not_operator(char ch) {
    // Define all operators you want to catch
    const char *operators = "+-*/%=<>!&|^~?,()";

    //  Check if the character exists inside the operator string
    if (strchr(operators, ch) != NULL) {
        return 1; // Invalid (It is an operator)
    }

    // Passed both checks
    return 0; 
}

//debugging function
void print_exp(struct expression* exp){
	switch(exp->Type){
		case CALL:{
			printf("Function : ");
			struct call* Call = (struct call*)exp;
			printf("%s (",Call->Name);
			for(int i=0;i<Call->argc;i++){
				print_exp(Call->Args[i]);
				printf(", ");
			}
			printf(" )");
			break;
		}	
		case AT:{
			struct atom* at = (struct atom*)exp;
			printf("Atom : ");
			print(at->value);
			break;
		}
		case OP:{
			printf("Operation : ");
			struct operation* oper = (struct operation*)exp;
			printf("(");
			switch(oper->op){
				case Add:{printf("+");break;}
				case Sub:{printf("-");break;}
				case Mul:{printf("*");break;}
				case Div:{printf("/");break;}
				default : printf("Invalid");
			}
			printf("(");
			print_exp(oper->Lhs);
			print_exp(oper->Rhs);
			printf("))");
			break;
		}
		default:printf("Invalid");
	}
}
void print_strings(char** strs){
	for(int i=0;strs[i]!=NULL;i++){
		printf(" %s ,",strs[i]);
	}
	printf("\n");
}


int Interpret(struct Nova_Dict_Object* lookup_table, char* program) {
    char** lines = Open_file(program);
    if (lines == NULL) {
        return 1;
    }
    for (int i = 0; lines[i] != NULL; i++) {
        char** tokens = tokenize(lines[i]);
        //print_strings(tokens);
        if (tokens != NULL && tokens[0] != NULL && tokens[1] != NULL) {
            
            if (strcmp(tokens[1], "=") == 0) {  // Assignment line
                struct TokenList list = init_t_list(tokens+2);
                struct expression* exp = parse(lookup_table, &list, 0); 
                //print_exp(exp);
                struct Nova_Object* obj = eval(exp,lookup_table);
                if (obj != NULL) {                  
                    set_in_dict(lookup_table, tokens[0], obj); 
                }
            }
            else{  //standalone lines
            	struct TokenList list = init_t_list(tokens);
                struct expression* exp = parse(lookup_table, &list, 0); 
                //print_exp(exp);
                struct Nova_Object* obj = eval(exp,lookup_table);           
            }
        }
         if (tokens != NULL) {
            free_buffer(tokens);
        }
    }
    free_buffer(lines);
    return 0;
}
				