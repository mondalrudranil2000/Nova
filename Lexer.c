#include "Lexer.h"
#include "Data_types.h"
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

struct Nova_Object* eval(struct expression* exp,struct Nova_Dict_Object* dict) {
    if (exp == NULL) return NULL;
    
    switch(exp->Type) {
        case AT: {
            struct atom* atomic = (struct atom*)exp;
            return atomic->value;
        }
        case OP: {
            struct operation* Oper = (struct operation*)exp;
            struct Nova_Object* L = eval(Oper->Lhs,dict);
            struct Nova_Object* R = eval(Oper->Rhs,dict);
            switch(Oper->op) {
                case Add: return addition(L, R);
                case Mul: return multiplication(L, R);
                case Sub: return subtraction(L, R);
                case Div: return division(L, R);
            }
            break;
        }
        case CALL: {
        	struct call* Call = (struct call*) exp;
        	struct Nova_Object* foundfunc= get_from_dict(dict,Call->Name);
        	if(foundfunc==NULL){
        		printf("%s not defined",Call->Name);
        		return NULL;
        	}
        	if(foundfunc->Type!=Nova_Builtin){
        		printf("%s is not a function",Call->Name);
        		return NULL;
        	}
        	struct Nova_Builtin_Object* native = (struct Nova_Builtin_Object*)foundfunc;
        	struct Nova_Object** eval_args = malloc(10 * sizeof(struct Nova_Object*));
        	for(int i=0;i<Call->argc;i++){
        		eval_args[i] = eval(Call->Args[i],dict);
        	}
        	struct Nova_Object* result = native->cfunc(eval_args,Call->argc);
        	free(eval_args);
        	return result;
        	break;
        }
        default:{ return NULL;}
    }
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
    
    if (strchr(token, '.') != NULL) return "Double";
    return "Int";
}

struct expression* parse(struct Nova_Dict_Object* dict, struct TokenList* list, int bind) {
    char* token = pop(list);
    if (token == NULL) return NULL;
    
    struct expression* left;
    
   if(peek(list)!=NULL && strcmp(peek(list),"(")==0){
    	struct call* Call = malloc(sizeof(struct call));
    	Call->ex.Type = CALL;
    	Call->Name = strdup(token);
    	Call->Args = malloc(10*sizeof(struct expression*));
    	Call->argc = 0;
    	pop(list); //pop '('
    	while(peek(list)!=NULL && strcmp(peek(list),")")!=0){
    		if(strcmp(peek(list),",")==0){pop(list);continue;} // skip to the next argument
    		struct expression* expr = parse(dict,list,0);
    		if(expr != NULL){
    			Call->Args[Call->argc++] = expr;
    		}
    		else{
    			pop(list); // skip invalid expressions
    		}
    	}
    	pop(list); // pop ')'
    	
    	left = (struct expression*)Call;
    } 
    else if (isdigit(token[0]) || (token[0] == '-' && isdigit(token[1]))) {
        struct atom* atomic = malloc(sizeof(struct atom));
        atomic->ex.Type = AT;
        if(strchr(token,'.')==NULL) {struct Nova_Int_Object* num = malloc(sizeof(struct Nova_Int_Object));
     	   num->obj.Name = NULL;
      	  num->obj.Type = Nova_Int;
       	 num->value = atoi(token);
       	 atomic->value = (struct Nova_Object*)num;}
       else {
       		struct Nova_Double_Object* d_num = malloc(sizeof(struct Nova_Double_Object));
       		d_num->obj.Type = Nova_Double;
       		d_num->obj.Name = NULL;
       		char* endptr;
       		double dvalue = strtod(token,&endptr);
       		if(*endptr=='\0') d_num->value = dvalue;
  			 else d_num->value = 0.0f;
       		atomic->value = (struct Nova_Object*)d_num;}
        left = (struct expression*)atomic;
    } else {
        struct atom* atomic = malloc(sizeof(struct atom));
        atomic->ex.Type = AT;
        struct Nova_Object* var = get_from_dict(dict, token);
        atomic->value = var;
        left = (struct expression*)atomic;
    }
    
    while (peek(list) != NULL) {
        char* next_op = peek(list);
        int next_bind = 0;
        enum Op_type op_enum;
        
        if(strcmp(next_op,",")==0 || strcmp(next_op,")")==0) break;
        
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
        
        char* token;
        
        int start = i;
        char ch = str[i];
        if(is_not_operator(ch)==0){ // for names and constants
      	  while (i < len && str[i] != ' ' && str[i] != '\t' && is_not_operator(str[i])==0) {
       	     i++;
        	}
       	 int token_len = i - start;
     	   token = malloc((token_len + 1) * sizeof(char));
      	  strncpy(token, &str[start], token_len);
       	 token[token_len] = '\0';
        }
        else if(is_not_operator(str[i+1])==0 && isdigit(str[i+1]) && str[i+1]!=' ' && str[i+1]!='\t'){//for -ve numbers
      	  i++;
        	while (i < len && str[i] != ' ' && str[i] != '\t' && is_not_operator(str[i])==0) {
       	     i++;
        	}
       	 int token_len = i - start;
     	   token = malloc((token_len + 1) * sizeof(char));
     	   token[0]=str[start];
      	  strncpy(token+1, &str[start+1], token_len-1);
       	 token[token_len] = '\0';
        }
        else if(is_not_operator(str[i+1])==1 && str[i+1]!=' ' && str[i+1]!='\t'){ // for double operators '++' ,'**'
        	token = malloc(3 * sizeof(char));
        	strncpy(token, &str[i] ,2);
        	i+=2;
        	token[2]='\0';
        }
        else{ // for single operators
        	token = malloc(2*sizeof(char));
        	strncpy(token, &str[i], 1);
        	token[1]='\0';
        	i++;
        }	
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


