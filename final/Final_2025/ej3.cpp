// simulator.cpp

#include <iostream>
#include <vector>

using namespace std;

// Un 'Pin' modela el concepto de un valor, de entrada o salida de un componente
struct Pin {
    bool value = false;
};

// Interfaz genérica para cualquier componente del circuito.
// Modelaremos componentes que tienen un solo Pin de salida
class IComponent {
public:
    virtual ~IComponent() = default;
    virtual void tick() = 0;            // pide que el componente avance un período de simulación, dejando
                                        // en el Pin de salida un valor acorde a la(s) entrada(s) y del comportamiento
                                        // interno del componente
    virtual const Pin * getOutputPin() const = 0;   // da acceso a lectura del Pin de salida del componente.
};

// Componente generador de una onda cuadrada lógica
class SquareWaveSource : public IComponent{
public:
    // el valor del Pin de salida sera cíclico, highDuration en true, lowDuration en false, ciclicamente
    SquareWaveSource(int highDuration, int lowDuration) : high(highDuration), low(lowDuration),out(), time(-1)
	{
		out.value = true;
	} 

    const Pin * getOutputPin() const override{
	    return &out;
    }

    void tick() override{
	    time ++;
	    if(out.value){
		    if(time >= high){
			    time = 0;
			    out.value = false;
			    return;
		    }
		    return;
	    }

	    if(time >= low){
		    time = 0;
		    out.value = true;
		    return;
	    }
	    return;
}

    
private:
    const int high; const int low; //Tiempo que dura en high o low. No debería cambiar.
	Pin out; //si esta prendido o apagado
	int time; //Leva el tiempo en el que está en high o low
};

// Componente NOT, coloca el valor del Pin salida como una negación de la entrada
class NotGate : public IComponent {
public:
    NotGate(const IComponent* in_){
	    in = in_; //apunta al componente, no crea una copia ni nada
	}

    const Pin * getOutputPin() const override{
	    return &out;
    }

    void tick() override{
	    out.value = ! (in->getOutputPin()->value);
	    return;
    }


private:
	const IComponent* in;
	Pin out;
};

// Componente AND, coloca el valor del Pin salida como el AND lógico de las entradas
class AndGate : public IComponent {
public:
    AndGate(const IComponent* in1_, const IComponent* in2_) : in1(in1_), in2(in2_){} //el pin se inicializa por defecto

    const Pin * getOutputPin() const override{
	    return &out;
    }

    void tick() override{
	    bool i1 = in1->getOutputPin()->value;
	    bool i2 = in2->getOutputPin()->value;

	    out.value = i1 && i2;
    }

private:
    const IComponent* in1; const IComponent* in2;
    Pin out;
};

// Componente NAND, coloca el valor del Pin salida como el NAND lógico de las entradas
class NAndGate : public IComponent {
public:
    NAndGate(const IComponent* in1_, const IComponent* in2_) : in1(in1_), in2(in2_) {}

    const Pin * getOutputPin() const override{
	    return &out;
    }

    void tick() override{
	    bool i1 = in1->getOutputPin()->value;
	    bool i2 = in2->getOutputPin()->value;

	    out.value = !(i1 && i2);
    }


private:
    const IComponent* in1;
    const IComponent* in2;
    Pin out;
};

// Componente OR, coloca el valor del Pin salida como el OR lógico de las entradas
class OrGate : public IComponent {
public:
    OrGate(const IComponent* in1_, const IComponent* in2_): in1(in1_), in2(in2_) {}

    const Pin * getOutputPin() const override{
	    return &out;
    }

    void tick() override{
	    bool i1 = in1->getOutputPin()->value;
	    bool i2 = in2->getOutputPin()->value;

	    out.value = i1 || i2;
    }

private:
    const IComponent* in1;
    const IComponent* in2;
    Pin out;
};

// Componente XOR, coloca el valor del Pin salida como el XOR lógico de las entradas
class XOrGate : public IComponent {
public:
    XOrGate(const IComponent* in1_, const IComponent* in2_): in1(in1_), in2(in2_) {}

    const Pin * getOutputPin() const override{
	    return &out;
    }

    void tick() override{
	    bool i1 = in1->getOutputPin()->value;
	    bool i2 = in2->getOutputPin()->value;

	    out.value = i1 != i2;
    }

private:
    const IComponent* in1;
    const IComponent* in2;
    Pin out;
};

// Componente que permite registrar todos los componentes a simular y un método de avance 
// de 1 ciclo en todos los componentes.
class Simulator  {
    public:
        // registracion de componentes
        void addComponent(IComponent* comp) {
            components.push_back(comp);
        }

        // permite que la simulación avance 1 ciclo
        void tickAll() {
            for (auto comp : components) {
                comp->tick();
            }
        }   

    private:
        vector<IComponent *> components;

};

int main() {

    Simulator sim;

    // Fuentes: srcA más rápida, srcB más lenta
    SquareWaveSource srcA(2, 2); // HIGH 2 ticks, LOW 2
    SquareWaveSource srcB(4, 4); // HIGH 4 ticks, LOW 4
    // Gates:
    AndGate  gAnd(&srcA, &srcB);
    NAndGate gNAnd(&srcA, &srcB);
    NotGate  gNot(&srcA);
    XOrGate  gXor(&gNot, &gNAnd);

    // registración en el simulador
    sim.addComponent(&srcA);
    sim.addComponent(&srcB);
    sim.addComponent(&gAnd);
    sim.addComponent(&gNAnd);
    sim.addComponent(&gNot);
    sim.addComponent(&gXor);

    const int steps = 32;

    for (int t = 0; t < steps; ++t) {
        // Se avanza la simulación
        sim.tickAll();

        // se monitorean las salidas de todos los componentes
        cout << "Tick " << t << ": "
             << "srcA=" << srcA.getOutputPin()->value << " "
             << "srcB=" << srcB.getOutputPin()->value << " | "
             << "gAnd(srcA, srcB)=" << gAnd.getOutputPin()->value << " "
             << "gNand(srcA, srcB)=" << gNAnd.getOutputPin()->value << " "
             << "gNot(srcA)=" << gNot.getOutputPin()->value << " "
             << "gXor(&gNot, &gNAnd)=" << gXor.getOutputPin()->value
             << endl;
    }

    return 0;
}
