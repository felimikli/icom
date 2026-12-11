#include <iostream>
#include <fstream>
#include <vector>
#include <cassert>
#include <map>
#define PRUEBA printf("LLEGUE a linea %d\n", __LINE__);

using namespace std;
const double LONG_VARILLA = 6.0;

class Varilla
{
public:
    Varilla(size_t id_ = 0)
        : id(id_),
          libre(LONG_VARILLA),
	  longitud(LONG_VARILLA)
    {}

    size_t getId() const
    {
        return id;
    }

    const vector<double> &getPiezas() const
    {
        return piezas;
    }

    double getLibre() const
    {
        return libre;
    }

    //  agrega una pieza de longitud lon a la varilla
    // hint: la longitud libre disponible disminuye
    void agregarPieza(double lon)
    {
	    if(lon > libre){
		    cout << "Errror, pieza mas grande que varilla\n";
		    cout << "Longitud " << lon << " Varilla " << libre <<endl;
		    throw lon;
	    }

	    piezas.push_back(lon);
	    libre -= lon;
    
	    return;
    }

    // limpia una varilla, debe quedar con el nuevo identificador y sin piezas
    void clear(size_t id_)
    {
	    piezas.resize(0);
	    libre = longitud;
	    id = id_;
    }

private:
	size_t id;             // identificador de la varilla
	vector<double> piezas; // vector de longitudes de piezas que se ubicaron en la varilla
	double libre;          // longitud disponible en la varilla
	double longitud; 	//longitud inicial de la varilla

};

ostream &operator<<(ostream &os, const Varilla &v)
{
    os << v.getId() << ": [ ";
    for (auto p : v.getPiezas())
        os << p << " ";
    os << " ]  < " << v.getLibre() << ">";
    return os;
}

class CalculadorCortes
{
public:
    CalculadorCortes(const string &fname)
    {
        cargarPiezas(fname);
        calcularVarillas();
    }

    // TODO: retorna la cantidad de varillas necesarias
    size_t getNumVarillas() const
    {

		return varillas.size();
    }

    void reporte(ostream &os)
    {
        os << "Cantidad : " << getNumVarillas() << endl;
        for (Varilla &v : varillas)
            os << v << endl;
    }

private:
    // carga las piezas desde el archivo de definición de piezas en el mapa piezas
    void cargarPiezas(const string &fname)
    {
	    ifstream archivo(fname);

	    string descarte;
	    archivo >> descarte; //descarto el header
	    archivo >> descarte; //descarto el header
	    archivo >> descarte; //descarto el header

	    double lon; int cant;

	  //  archivo >> lon >> cant;
	   // cout << lon <<  "   " <<cant << endl;
	    while (archivo >> lon >> cant){
		    piezas[lon] = cant;
	    //cout << lon <<  "   " <<cant << endl;

	  }

	    return;
    }

    // TODO: distribuye las piezas en varillas
    // las varillas con sus piezas son guardadas en el vector varillas.
    void calcularVarillas()
    {
	    //Esta ordenado de mayor a menor
	    //Busco pieza mas grande que entre en la varilla

	    map<double,size_t,greater<double>> copia(piezas); //Como voy a modificar el mapa, no lo quiero romper

	    //determino cantidad de piezas a ordenar
	    int cant;
	    for (auto it = copia.begin(); it != copia.end(); it ++)
		    cant += it->second;
	   	

	    int id = 0;
	    while (cant > 0){

		    Varilla varilla(id ++);

		    for (auto it = copia.begin(); it != copia.end(); it ++){
			    if(it->first > varilla.getLibre()) continue;

			    varilla.agregarPieza(it->first);
			    it->second -= 1;
			    cant --;
		    }
		    varillas.push_back(varilla);
	    }


    }

    // mapa de piezas necesarias, ordenadas de mayor a menor longitud
    //   clave: longitud de la pieza
    //   valor: cantidad de esa longitud
    map<double, size_t, greater<double>> piezas;

    // vector de varillas
    vector<Varilla> varillas;
};

int main()
{
    CalculadorCortes cc("piezas.txt");
    cc.reporte(cout);

    return 0;
}
