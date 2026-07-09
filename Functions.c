#include "Functions.h"
#include "Data_types.h"
// Arithmetic
struct Nova_Object* addition(struct Nova_Object* L,struct Nova_Object* R){
	switch(L->Type){
		case Nova_Int :{
			struct Nova_Int_Object* temp1 = (struct Nova_Int_Object*) L;
			switch(R->Type){
				case Nova_Int :{
					struct Nova_Int_Object* temp2 = (struct Nova_Int_Object*) R;
					struct Nova_Int_Object* ans = malloc(sizeof(struct Nova_Int_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Int;
					ans->value = temp1->value+temp2->value;
					return (struct Nova_Object*)ans;
				}
				case Nova_Double :{
					struct Nova_Double_Object* temp2 = (struct Nova_Double_Object*) R;
					struct Nova_Int_Object* ans = malloc(sizeof(struct Nova_Int_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Int;
					ans->value = temp1->value+temp2->value;
					return (struct Nova_Object*)ans;
				}
				default : return NULL;
			}
		}
		case Nova_Double :{
			struct Nova_Double_Object* temp1 = (struct Nova_Double_Object*) L;
			switch(R->Type){
				case Nova_Int :{
					struct Nova_Int_Object* temp2 = (struct Nova_Int_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value+temp2->value;
					return (struct Nova_Object*)ans;
				}
				case Nova_Double :{
					struct Nova_Double_Object* temp2 = (struct Nova_Double_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value+temp2->value;
					return (struct Nova_Object*)ans;
				}
				default : return NULL;
			}
		}
		default : return NULL;
	}
}
struct Nova_Object* multiplication(struct Nova_Object* L,struct Nova_Object* R){
	switch(L->Type){
		case Nova_Int :{
			struct Nova_Int_Object* temp1 = (struct Nova_Int_Object*) L;
			switch(R->Type){
				case Nova_Int :{
					struct Nova_Int_Object* temp2 = (struct Nova_Int_Object*) R;
					struct Nova_Int_Object* ans = malloc(sizeof(struct Nova_Int_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Int;
					ans->value = temp1->value*temp2->value;
					return (struct Nova_Object*)ans;
				}
				case Nova_Double :{
					struct Nova_Double_Object* temp2 = (struct Nova_Double_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value*temp2->value;
					return (struct Nova_Object*)ans;
				}
				default : return NULL;
			}
		}
		case Nova_Double :{
			struct Nova_Double_Object* temp1 = (struct Nova_Double_Object*) L;
			switch(R->Type){
				case Nova_Int :{
					struct Nova_Int_Object* temp2 = (struct Nova_Int_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value*temp2->value;
					return (struct Nova_Object*)ans;
				}
				case Nova_Double :{
					struct Nova_Double_Object* temp2 = (struct Nova_Double_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value*temp2->value;
					return (struct Nova_Object*)ans;
				}
				default : return NULL;
			}
		}
		default : return NULL;
	}
}
struct Nova_Object* subtraction(struct Nova_Object* L,struct Nova_Object* R){
	switch(L->Type){
		case Nova_Int :{
			struct Nova_Int_Object* temp1 = (struct Nova_Int_Object*) L;
			switch(R->Type){
				case Nova_Int :{
					struct Nova_Int_Object* temp2 = (struct Nova_Int_Object*) R;
					struct Nova_Int_Object* ans = malloc(sizeof(struct Nova_Int_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Int;
					ans->value = temp1->value-temp2->value;
					return (struct Nova_Object*)ans;
				}
				case Nova_Double :{
					struct Nova_Double_Object* temp2 = (struct Nova_Double_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value-temp2->value;
					return (struct Nova_Object*)ans;
				}
				default : return NULL;
			}
		}
		case Nova_Double :{
			struct Nova_Double_Object* temp1 = (struct Nova_Double_Object*) L;
			switch(R->Type){
				case Nova_Int :{
					struct Nova_Int_Object* temp2 = (struct Nova_Int_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value-temp2->value;
					return (struct Nova_Object*)ans;
				}
				case Nova_Double :{
					struct Nova_Double_Object* temp2 = (struct Nova_Double_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value-temp2->value;
					return (struct Nova_Object*)ans;
				}
				default : return NULL;
			}
		}
		default : return NULL;
	}
}
struct Nova_Object* division(struct Nova_Object* L,struct Nova_Object* R){
	switch(L->Type){
		case Nova_Int :{
			struct Nova_Int_Object* temp1 = (struct Nova_Int_Object*) L;
			switch(R->Type){
				case Nova_Int :{
					struct Nova_Int_Object* temp2 = (struct Nova_Int_Object*) R;
					struct Nova_Int_Object* ans = malloc(sizeof(struct Nova_Int_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Int;
					ans->value = temp1->value/temp2->value;
					return (struct Nova_Object*)ans;
				}
				case Nova_Double :{
					struct Nova_Double_Object* temp2 = (struct Nova_Double_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value/temp2->value;
					return (struct Nova_Object*)ans;
				}
				default : return NULL;
			}
		}
		case Nova_Double :{
			struct Nova_Double_Object* temp1 = (struct Nova_Double_Object*) L;
			switch(R->Type){
				case Nova_Int :{
					struct Nova_Int_Object* temp2 = (struct Nova_Int_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value/temp2->value;
					return (struct Nova_Object*)ans;
				}
				case Nova_Double :{
					struct Nova_Double_Object* temp2 = (struct Nova_Double_Object*) R;
					struct Nova_Double_Object* ans = malloc(sizeof(struct Nova_Double_Object));
					ans->obj.Name=NULL;
					ans->obj.Type = Nova_Double;
					ans->value = temp1->value/temp2->value;
					return (struct Nova_Object*)ans;
				}
				default : return NULL;
			}
		}
		default : return NULL;
	}
}

// Native callable functions
struct Nova_Object* native_print(struct Nova_Object** args, int argc){
	struct Nova_Object* obj = malloc(sizeof(struct Nova_Object));
	obj->Type=Nova_Void; obj->Name=NULL;
	if(argc >0){
		print(args[0]);
		return obj;
	}
	printf("Atleast one Argument needed");
	return obj;
}
struct Nova_Object* native_abs(struct Nova_Object** args, int argc){
	if(argc<1) printf("Atleast one Argument needed");
	switch(args[0]->Type){
		case Nova_Int:{
			struct Nova_Int_Object* int_obj = (struct Nova_Int_Object*)args[0];
			struct Nova_Int_Object* res = malloc(sizeof(struct Nova_Int_Object));
			res->obj.Name = NULL;
			res->obj.Type = Nova_Int;
			res->value = (int_obj->value < 0)? -int_obj->value : int_obj->value;
			return (struct Nova_Object*)res;break;
		}
		case Nova_Double:{
			struct Nova_Double_Object* int_obj = (struct Nova_Double_Object*)args[0];
			struct Nova_Double_Object* res = malloc(sizeof(struct Nova_Double_Object));
			res->obj.Name = NULL;
			res->obj.Type = Nova_Double;
			res->value = (int_obj->value < 0)? -int_obj->value : int_obj->value;
			return (struct Nova_Object*)res;break;
		} 
	printf("Function only works on numeric values (Int and Double)");
	return NULL;
}
void assign_builtin_funcs(struct Nova_Dict_Object* dict){
	struct Nova_Builtin_Object* func = malloc(sizeof(struct Nova_Builtin_Object));
	func->obj.Type = Nova_Builtin;
	
	func->obj.Name = "print";
	func->cfunc = native_print;
	set_in_dict(dict,"print",(struct Nova_Object*)func);
	
	func->obj.Name = "abs";
	func->cfunc = native_abs;
	set_in_dict(dict,"abs",(struct Nova_Object*)func);
	
}