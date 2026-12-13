#include <cassert>
#include <cmath>
#include <iostream>
#include <deque>

#include "Exp.h"
using namespace std;

enum ExpType { CONST, VAR, PLUS, MINUS, MULT, DIV, SIN, COS};

struct RPNExp {
	ExpType type;
	double constVal;
	RPNExp* next;
	RPNExp(ExpType t, double v = 0, RPNExp* n = nullptr)
		: type(t), constVal(v), next(n)
	{}
	~RPNExp() {
		if (next)
			delete next;
	}
};

Exp* fun_aux(const RPNExp* rpne, deque<Exp*> cola){
	if(rpne == nullptr){
		if(cola.size() != 1){
			throw "Error expresión invalida";
		}
		Exp* e1 = cola.back();
		cola.pop_back();
		return e1;
	}
	switch(rpne->type){
		case CONST: //Pusheo a la cola una expresión constante.
			{
			ConstExp *aux = new ConstExp(rpne->constVal);
			cola.push_back(aux);
			return fun_aux(rpne->next, cola);
			}
		case VAR:
			{
			VariableExp *aux = new VariableExp;
			cola.push_back(aux);
			return fun_aux(rpne->next, cola);
			}
		
		//Expresiones binarias
		case PLUS:
			{
			Exp* e1; Exp* e2;

			e1 = cola.back(); cola.pop_back(); //Si no puede sacar esto tira exception
			e2 = cola.back(); cola.pop_back();
			PlusExp* aux = new PlusExp(e2,e1);
			cola.push_back(aux);
			return fun_aux(rpne->next, cola);
			}
		case MINUS:
			{
			Exp* e1; Exp* e2;
			e1 = cola.back(); cola.pop_back(); //Si no puede sacar esto tira exception
			e2 = cola.back(); cola.pop_back();

			MinusExp* aux = new MinusExp(e2,e1);
			cola.push_back(aux);
			return fun_aux(rpne->next, cola);
			}
		case MULT:
			{
			Exp* e1; Exp* e2;
			e1 = cola.back(); cola.pop_back(); //Si no puede sacar esto tira exception
			e2 = cola.back(); cola.pop_back();

			MultExp* aux = new MultExp(e2,e1);
			cola.push_back(aux);
			return fun_aux(rpne->next, cola);
			}	

		case DIV: 
			{
			Exp* e1; Exp* e2;
			e1 = cola.back(); cola.pop_back(); //Si no puede sacar esto tira exception
			e2 = cola.back(); cola.pop_back();

			DivExp* aux = new DivExp(e2,e1);
			cola.push_back(aux);
			return fun_aux(rpne->next, cola);
			}	

		//Expresiones que reciben un solo parametro
		case SIN:
			{
			Exp* e1; 
			e1 = cola.back(); cola.pop_back(); //Si no puede sacar esto tira exception

			SinExp* aux = new SinExp(e1);
			cola.push_back(aux);
			return fun_aux(rpne->next, cola);
			}	
		case COS:
			{
			Exp* e1; 
			e1 = cola.back(); cola.pop_back(); //Si no puede sacar esto tira exception

			CosExp* aux = new CosExp(e1);
			cola.push_back(aux);
			return fun_aux(rpne->next, cola);
			}	
		//No debería llegar nunca acá
		throw "Expresión invalida";
	}
	return nullptr;
}


Exp* RPNExp_To_Exp(const RPNExp* rpne)
{
	//HAy que hacer una pila.
	//Voy sumando expresiones, cuando encuentro una binaria, tomo 2 del tope, y lo transformo.
	
	if(rpne == nullptr) return nullptr;

	deque<Exp*> pila;

	return fun_aux(rpne, pila);

}

int main()
{
	// creando a mano la expresion (3 + 5 * x) / sin(3 + x)
	RPNExp* rpn = new RPNExp(CONST, 3,
			new RPNExp(CONST, 5,
				new RPNExp(VAR, 0,
					new RPNExp(MULT, 0,
						new RPNExp(PLUS, 0,
							new RPNExp(CONST, 3,
								new RPNExp(VAR, 0,
									new RPNExp(PLUS, 0,
										new RPNExp(SIN, 0,
											new RPNExp(DIV))))))))));

	Exp* e = RPNExp_To_Exp(rpn);

	e->print();

	delete e;
	delete rpn;

	return 0;
}
