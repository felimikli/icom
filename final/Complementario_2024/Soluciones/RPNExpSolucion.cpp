#include <cassert>
#include <cmath>
#include <iostream>
#include <deque>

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

Exp* Consume(deque<const RPNExp*> &q)
{
    assert(!q.empty());
    const RPNExp* rpn = q.back();
    q.pop_back();
    switch (rpn->type) {
        case CONST:
            return new ConstExp(rpn->constVal);
        case VAR:
            return new VariableExp();
        case PLUS:
            return new PlusExp(Consume(q), Consume(q));
        case MINUS:
            return new MinusExp(Consume(q), Consume(q));
        case MULT:
            return new MultExp(Consume(q), Consume(q));
        case DIV: {
            Exp *div = Consume(q);
            return new DivExp(Consume(q), div);
        }
        case SIN:
            return new SinExp(Consume(q));
        case COS:
            return new CosExp(Consume(q));
    }
    assert(0);
    return nullptr;
}

Exp* RPNExp_To_Exp(const RPNExp* rpne)
{
    deque<const RPNExp*> q;
    const RPNExp* cursor = rpne;
    while (cursor) {
        q.push_back(cursor);
        cursor = cursor->next;
    }
    Exp* res = Consume(q);
    assert(q.empty());
    return res;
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
