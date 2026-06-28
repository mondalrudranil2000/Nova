#include "Interpreter.h"
#include <ctype.h>  
#include <stdbool.h>  
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct TokenList init_t_list(char** tokens) {
    struct TokenList list;
    list.tokens = tokens;
    list.index = 0;
    return list; 
}

char* pop(struct TokenList* list) {
    char* token = list->tokens[list->index];
    if (token != NULL) {
        list->index++;
    }
    return token;
}

char* peek(struct TokenList* list) {
    return list->tokens[list->index];
}

struct Nova_Object* eval(struct expression* exp) {
    if (exp == NULL) return NULL;
    
    switch(exp->Type) {
        case AT: {
            struct atom* atomic = (struct atom*)exp;
            return atomic->value;
        }
        case OP: {
            struct operation* Oper = (struct operation*)exp;
            struct Nova_Object* L = eval(Oper->Lhs);
            struct Nova_Object* R = eval(Oper->Rhs);
            switch(Oper->op) {
                case Add: return addition(L, R);
                case Mul: return multiplication(L, R);
                case Sub: return subtraction(L, R);
                case Div: return division(L, R);
            }
            break;
        }
    }
    return NULL;
}

char* var_check(char* token) {
    if (token == NULL || token[0] == '\0') return "End";
    
    bool is_numeric = true;
    int start_idx = (token[0] == '-' || token[0] == '+') ? 1 : 0;
    if (token[start_idx] == '\0') return "Var";
    
    for (int i = start_idx; token[i] != '\0'; i++) {
        if (!isdigit((unsigned char)token[i]) && token[i] != '.') {
            is_numeric = false;
            break;
        }
    }
    
    if (!is_numeric) {
        if (strchr(token, '.') != NULL) return "Func";
        return "Var";
    }
    if (strchr(token, '.') != NULL) return "Double";
    return "Int";
}

struct expression* parse(struct Nova_Dict_Object* dict, struct TokenList* list, int bind) {
    char* token = pop(list);
    if (token == NULL) return NULL;
    
    struct atom* atomic = malloc(sizeof(struct atom));
    atomic->ex.Type = AT;
    
    if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
        struct Nova_Int_Object* num = malloc(sizeof(struct Nova_Int_Object));
        num->obj.Name = NULL;
        num->obj.Type = Nova_Int;
        num->value = atoi(token);
        atomic->value = (struct Nova_Object*)num;
    } else {
        struct Nova_Object* var = get_from_dict(dict, token);
        atomic->value = var;
    }
    
    struct expression* left = (struct expression*)atomic;
    
    while (peek(list) != NULL) {
        char* next_op = peek(list);
        int next_bind = 0;
        enum Op_type op_enum;
        
        if (strcmp(next_op, "+") == 0) { next_bind = 2; op_enum = Add; }
        else if (strcmp(next_op, "-") == 0) { next_bind = 2; op_enum = Sub; }
        else if (strcmp(next_op, "*") == 0) { next_bind = 4; op_enum = Mul; }
        else if (strcmp(next_op, "/") == 0) { next_bind = 4; op_enum = Div; }
        else break; 
        
        if (next_bind <= bind) break;
        
        pop(list); 
        
        struct expression* right = parse(dict, list, next_bind);
        
        struct operation* oper = malloc(sizeof(struct operation));
        oper->ex.Type = OP;
        oper->op = op_enum;
        oper->Lhs = left;
        oper->Rhs = right;
        
        left = (struct expression*)oper;
    }    
    return left;
}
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

char** tokenize(char* str) {
    int tokens_capacity = 4;
    int tokens_count = 0;
    char** tokens = malloc(tokens_capacity * sizeof(char*));
    
    int i = 0;
    int len = strlen(str);
    
    while (i < len) {
        if (str[i] == ' ' || str[i] == '\t') {
            i++;
            continue;
        }
        
        int start = i;
        while (i < len && str[i] != ' ' && str[i] != '\t') {
            i++;
        }
        int token_len = i - start;
        
        char* token = malloc((token_len + 1) * sizeof(char));
        strncpy(token, &str[start], token_len);
        token[token_len] = '\0';
        
        if (tokens_count >= tokens_capacity) {
            tokens_capacity *= 2;
            tokens = realloc(tokens, tokens_capacity * sizeof(char*));
        }
        tokens[tokens_count++] = token;
    }
    
    tokens = realloc(tokens, (tokens_count + 1) * sizeof(char*));
    tokens[tokens_count] = NULL;
    return tokens;
}

void free_buffer(char** lines) {
    if (lines == NULL) return;
    for (int i = 0; lines[i] != NULL; i++) {
        free(lines[i]);
    }
    free(lines);
}


//debugging function
void print_exp(struct expression* exp){
	switch(exp->Type){
		case AT:{
			struct atom* at = (struct atom*)exp;
			print(at->value);
			break;
		}
		case OP:{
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

int Interpret(struct Nova_Dict_Object* lookup_table, char* program) {
    char** lines = Open_file(program);
    if (lines == NULL) {
        return 1;
    }
    for (int i = 0; lines[i] != NULL; i++) {
        char** tokens = tokenize(lines[i]);
        
        if (tokens != NULL && tokens[0] != NULL && tokens[1] != NULL) {
            
            if (strcmp(tokens[1], "=") == 0) { 
                struct TokenList list = init_t_list(tokens + 2);
                struct expression* exp = parse(lookup_table, &list, 0); 
                //print_exp(exp);
                //printf("\n");
                struct Nova_Object* obj = eval(exp);
                //print(obj);
                if (obj != NULL) {
                    
                    set_in_dict(lookup_table, tokens[0], obj); 
                }
            }
        }
         if (tokens != NULL) {
            for (int j = 0; tokens[j] != NULL; j++) free(tokens[j]);
            free(tokens);
        }
    }
    free_buffer(lines);
    return 0;
}
		