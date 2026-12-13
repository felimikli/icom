#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <sstream>

using namespace std;

struct Receta {
	map<string, int> ingredientes; // nombre del ingrediente y cantidad necesaria
};

struct Heladera {
	map<string, int> ingredientes; // nombre del ingrediente y cantidad disponible
};

struct Alacena {
	map<string, int> ingredientes; // nombre del ingrediente y cantidad disponible
};

struct Recetario {
	map<string, Receta> recetas; // nombre de la receta y la receta
};

bool deberiaIr(const Recetario &recetario, const string &nombre_receta, const Heladera &heladera, const Alacena &alacena)
{

	Receta receta;
	if(!recetario.recetas.contains(nombre_receta)){
		cout << "Receta " << nombre_receta << " no valida\n";
		return false;
	}
	
	receta = recetario.recetas.at(nombre_receta);
	map<string, int> heladera_ingredientes = heladera.ingredientes;
	map<string, int> alacena_ingredientes = alacena.ingredientes;

	//para lo que viene asumo que un ingrediente está en la heladera o alacena, no en las dos.
	
	for(auto elem : receta.ingredientes){
		string ingrediente = elem.first;
		int cant = elem.second;

		if(heladera_ingredientes.contains(ingrediente)){
			if(heladera_ingredientes[ingrediente] >= cant) continue;
			cout << "Receta no valida\n" <<
			"NEcesito " << cant << " " << ingrediente << " tengo " << heladera_ingredientes[ingrediente] << endl;
			return true;
		}
		if(alacena_ingredientes.contains(ingrediente)){
			if(alacena_ingredientes[ingrediente] >= cant) continue;
			cout << "Receta no valida\n" << 
			"NEcesito " << cant << " " << ingrediente << " tengo " << alacena_ingredientes[ingrediente] << endl;
			return true;
		}

		cout << "No tengo Ingrediente " << ingrediente<< endl;
		return true;
	}

	return false;
}

bool zafoDeIr(const Recetario &recetario, const Heladera &heladera, const Alacena &alacena)
{
	for(auto elem : recetario.recetas){
		string nombre_receta = elem.first;
		if(! deberiaIr(recetario, nombre_receta, heladera, alacena)) return true;
	}
	return false;
}

void cargarIngredientes(map<string, int> &ingredientes, istream &is)
{
	int cant; string ingrediente;
	while(is >> ingrediente >> cant){
		if(ingredientes.contains(ingrediente)){
			ingredientes[ingrediente] += cant;
			continue;
		}
		ingredientes[ingrediente] = cant;
	}
	return;
}

void cargarIngredientes(map<string, int> &ingredientes, const string &archivo)
{
	ifstream is(archivo);
	cargarIngredientes(ingredientes, is);
	return;
}

void cargarRecetario(Recetario &recetario, const string &archivo) {
	ifstream file(archivo);
	if (!file.is_open()) {
		cerr << "No se pudo abrir el archivo " << archivo << endl;
		return;
	}

	string line;
	while (getline(file, line)) {
		if (line.empty()) continue;
		if (line.find("RECETA:") == 0) {
			string nombre_receta = line.substr(8);
			Receta receta;
			cargarIngredientes(receta.ingredientes, file);
			recetario.recetas[nombre_receta] = receta;
		}
	}

	file.close();
}

int main() {
	Heladera heladera;
	Alacena alacena;
	Recetario recetario;

	cargarIngredientes(heladera.ingredientes, "heladera.txt");
	cargarIngredientes(alacena.ingredientes, "alacena.txt");
	cargarRecetario(recetario, "recetario.txt");

	string nombre_receta = "pizza";

	if (deberiaIr(recetario, nombre_receta, heladera, alacena)) {
		cout << "(OK) Deberías ir al supermercado para hacer la receta " << nombre_receta << endl;
	} else {
		cout << "(NOT OK) No necesitas ir al supermercado para hacer la receta " << nombre_receta << endl;
	}

	if (zafoDeIr(recetario, heladera, alacena)) {
		cout << "(OK) Hay al menos una receta para la cual no necesitas ir al supermercado." << endl;
	} else {
		cout << "(NOT OK) Para todas las recetas falta algún ingrediente." << endl;
	}

	return 0;
}
