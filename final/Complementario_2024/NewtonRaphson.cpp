#include <iostream>

using namespace std;


class FunDeriv {
	public:
		virtual double operator()(double x) const = 0;
		virtual double derivate(double x) const = 0;
};

class Const : public FunDeriv{
	private:
		const double val;
	public:
		Const(double val_): val(val_){}

		double operator()(double x) const override{ return val;};
		double derivate(double x) const  override {return 0;};
};

class Cuad : public FunDeriv{
	private:
		const double val;
	public:
		Cuad(double val_) : val(val_) {}

		double operator()(double x) const  override {return val*x*x;}
		double derivate(double x) const override {return 2*val*x;}
};

class Suma : public FunDeriv{
	private:
		FunDeriv* f1; FunDeriv* f2;

	public:
		Suma(FunDeriv* f1_, FunDeriv* f2_) : f1(f1_), f2(f2_) {}

		double operator()(double x) const override {
			return f1->operator()(x) + f2->operator()(x);
		}

		double derivate(double x) const override{
			return f1->derivate(x) + f2->derivate(x);
		}
};




double rootFind(const FunDeriv& f, double x0, double err, int n)
{

	if(n == 0)
		throw "NotConvergeException";


	if( f(x0) < err && f(x0) > -err) return x0;

	double x1 = x0 - f(x0)/f.derivate(x0);
	return rootFind(f, x1, err, n-1);
}

int main()
{
	///////////
	//x^2 + 1//
	///////////
	
	Cuad sqr(1); Const m_uno(-1);
	Suma ej1(&sqr, &m_uno);

	double raiz = rootFind(ej1, -3, 0.000001, 1000);

	cout << "Raiz de x^2-1: " << raiz << endl;

	//
	return 0;
}
