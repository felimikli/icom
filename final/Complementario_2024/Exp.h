#include <cassert>
#include <cmath>
#include <iostream>

using namespace std;

// representa la base de una jerarquia de expresiones
class Exp {
public:
    virtual ~Exp() {}

    // imprime la expresion en formato algebraico
    virtual void print() = 0;

    // evalua la expresion especializada con var = X
    virtual double evaluate(double X) = 0;

    // calcula y retorna la expresi�n derivada
    virtual Exp* derivate() = 0;

    // clona la expresion
    virtual Exp* clone() = 0;

};

// representa expresiones constantes
class ConstExp : public Exp {    // constant
public:
    ConstExp(double value_)
        : value(value_) { }

    void print() { cout << ' ' << value << ' '; }
    double evaluate(double X) { return value; }
    Exp* derivate() { return new ConstExp(0); }
    Exp* clone() { return new ConstExp(value); }

private:
    double value;
};

// representa expresiones binarias (+, -, *, /)
class BinaryExp : public Exp {    // PLUS, MINUS, MULT, DIV
public:
    BinaryExp(Exp* e1_, Exp* e2_)
        : e1(e1_), e2(e2_) { }
    ~BinaryExp() {
        delete e1;
        delete e2;
    }

protected:
    Exp* e1;
    Exp* e2;
};

// representa expresiones unarias (sin, cos, tan)
class UnaryExp : public Exp {    // SIN, COS, TAN
public:
    UnaryExp(Exp* e1_)
        : e1(e1_) { }
    ~UnaryExp() {
        delete e1;
    }

protected:
    Exp* e1;
};

// representa expresiones variables ( X )
class VariableExp : public Exp {    // VARIABLE
public:
    void print() { cout << " X "; };
    double evaluate(double X) { return X; }
    Exp* derivate() { return new ConstExp(1); }
    Exp* clone() { return new VariableExp(); }
};

class PlusExp : public BinaryExp {
public:
    PlusExp(Exp* e1, Exp* e2) : BinaryExp(e1, e2) {}
    void print() {
        cout << '(';
        e1->print();
        cout << ')';
        cout << " + ";
        cout << '(';
        e2->print();
        cout << ')';
    };
    double evaluate(double X) { return e1->evaluate(X) + e2->evaluate(X); }
    Exp* derivate() { return new PlusExp(e1->derivate(), e2->derivate()); }
    Exp* clone() { return new PlusExp(e1->clone(), e2->clone()); }
};

class MinusExp : public BinaryExp {
public:
    MinusExp(Exp* e1, Exp* e2) : BinaryExp(e1, e2) {}
    void print() {
        cout << '(';
        e1->print();
        cout << ')';
        cout << " - ";
        cout << '(';
        e2->print();
        cout << ')';
    };
    double evaluate(double X) { return e1->evaluate(X) - e2->evaluate(X); }
    Exp* derivate() { return new MinusExp(e1->derivate(), e2->derivate()); }
    Exp* clone() { return new MinusExp(e1->clone(), e2->clone()); }
};

class MultExp : public BinaryExp {
public:
    MultExp(Exp* e1, Exp* e2) : BinaryExp(e1, e2) {}
    void print() {
        cout << '(';
        e1->print();
        cout << ')';
        cout << " * ";
        cout << '(';
        e2->print();
        cout << ')';
    };
    double evaluate(double X) { return e1->evaluate(X) * e2->evaluate(X); }
    Exp* derivate() { 
        return new PlusExp(
                    new MultExp(e1->clone(), e2->derivate()), 
                    new MultExp(e1->derivate(), e2->clone())
                    );
    }
    Exp* clone() { return new MultExp(e1->clone(), e2->clone()); }
};

class DivExp : public BinaryExp {
public:
    DivExp(Exp* e1, Exp* e2) : BinaryExp(e1, e2) {}
    void print() {
        cout << '(';
        e1->print();
        cout << ')';
        cout << " / ";
        cout << '(';
        e2->print();
        cout << ')';
    };
    double evaluate(double X) { return e1->evaluate(X) / e2->evaluate(X); }
    Exp* derivate() { 
        Exp *num = new MinusExp(
            new MultExp(e1->derivate(), e2->clone()),
            new MultExp(e1->clone(), e2->derivate())
        );
        Exp *den = new MultExp(e2->clone(), e2->clone());
        return new DivExp(num, den);
    }
    Exp* clone() { return new DivExp(e1->clone(), e2->clone()); }
};

class SinExp : public UnaryExp {
public:
    SinExp(Exp* e1) : UnaryExp(e1) {}
    void print() {
        cout << " sin ( ";
        e1->print();
        cout << ')';
    };
    double evaluate(double X) { return sin(e1->evaluate(X)); }
    Exp* derivate();
    Exp* clone() { return new SinExp(e1->clone()); }
};

class CosExp : public UnaryExp {
public:
    CosExp(Exp* e1) : UnaryExp(e1) {}
    void print() {
        cout << " cos ( ";
        e1->print();
        cout << ')';
    };
    double evaluate(double X) { return cos(e1->evaluate(X)); }
    Exp* derivate() { 
        return new MultExp(
                    new ConstExp(-1), 
                    new MultExp(e1->derivate(), new SinExp(e1->clone()))); }
    Exp* clone() { return new CosExp(e1->clone()); }
};

Exp* SinExp::derivate()
{ 
    return new MultExp(e1->derivate(), new CosExp(e1->clone()));
}

