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

// TODO
bool deberiaIr(const Recetario &recetario, const string &nombre_receta, const Heladera &heladera, const Alacena &alacena) {
    if (recetario.recetas.find(nombre_receta) == recetario.recetas.end()) {
        return true; // La receta no existe en el recetario
    }

    const Receta &receta = recetario.recetas.at(nombre_receta);
    for (const auto &par : receta.ingredientes) {
        const string &nombre_ingrediente = par.first;
        int cantidad_necesaria = par.second;

        int cantidad_disponible = 0;
        if (heladera.ingredientes.find(nombre_ingrediente) != heladera.ingredientes.end()) {
            cantidad_disponible += heladera.ingredientes.at(nombre_ingrediente);
        }
        if (alacena.ingredientes.find(nombre_ingrediente) != alacena.ingredientes.end()) {
            cantidad_disponible += alacena.ingredientes.at(nombre_ingrediente);
        }

        if (cantidad_disponible < cantidad_necesaria) {
            return true; // No hay suficiente cantidad de este ingrediente
        }
    }

    return false; // Hay suficientes ingredientes para esta receta
}

// TODO
bool zafoDeIr(const Recetario &recetario, const Heladera &heladera, const Alacena &alacena) {
    for (const auto &par : recetario.recetas) {
        if (!deberiaIr(recetario, par.first, heladera, alacena)) {
            return true; // Hay al menos una receta para la cual no se necesita ir al supermercado
        }
    }
    return false; // Para todas las recetas falta algún ingrediente
}


// TODO
void cargarIngredientes(map<string, int> &ingredientes, istream &is) {
    string line;
    while (getline(is, line) && !line.empty()) {
        istringstream iss(line);
        string nombre_ingrediente;
        int cantidad;
        iss >> nombre_ingrediente >> cantidad;
        ingredientes[nombre_ingrediente] = cantidad;
    }
}

// TODO
void cargarIngredientes(map<string, int> &ingredientes, const string &archivo) {
    ifstream file(archivo);
    if (!file.is_open()) {
        cerr << "No se pudo abrir el archivo " << archivo << endl;
        return;
    }

    cargarIngredientes(ingredientes, file);

    file.close();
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
            while (getline(file, line) && !line.empty()) {
                istringstream iss(line);
                string nombre_ingrediente;
                int cantidad;
                iss >> nombre_ingrediente >> cantidad;
                receta.ingredientes[nombre_ingrediente] = cantidad;
            }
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