#include <iostream>
#include <string>
#include <random>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace std;


////////////
//Inciso a//
////////////

vector<const int *> indexa(const vector<int> &v){
	int sz = v.size();

	//Capaz no sea el método más eficiete lo que voy a hacer.
	//Hago un vector con los punteros, y lo ordeno.
	
	vector<const int*> ordenado;

	for(int i = 0; i < sz; i++)
		ordenado.push_back(&v[i]);

	//Ordeno el vector, bubble sort
	
	for(int i = 0; i < (sz - 1); i++){

		for(int j = 0; j < (sz - 1 -i); j++){
			if( *ordenado[j +1] < *ordenado[j]){
				//HAgo el cambio
				const int* aux = ordenado[j+1];
				ordenado[j+1]  = ordenado[j];
				ordenado[j] = aux;
			}
		}
	}

	return ordenado;
}

////////////
//Inciso b//
////////////


template<class T> 
vector<const T*> indexa_temp(const vector<T> &v){
	//Casi que tengo que copiar el código anterior
	//LA clase T, debería tener incluida la operación <
	int sz = v.size();

	
	vector<const T*> ordenado;

	for(int i = 0; i < sz; i++)
		ordenado.push_back(&v[i]);

	//Ordeno el vector, bubble sort
	
	for(int i = 0; i < (sz - 1); i++){

		for(int j = 0; j < (sz - 1 -i); j++){
			if( *ordenado[j +1] < *ordenado[j]){
				//HAgo el cambio
				const T* aux = ordenado[j+1];
				ordenado[j+1]  = ordenado[j];
				ordenado[j] = aux;
			}
		}
	}

	return ordenado;
}
	

int main(void){
	srand(time(0));


	/////////////////
	///EJERCICIO a//
	/////////////////
	
	vector<int> v;

	for(int i = 0; i < 10; i++)
		v.push_back(rand() % 50);

	cout << "Imprimo vector desordenado\n\n";

	for(int elem : v)
		cout  << elem << endl;


	vector<const int *> ordenado;

	ordenado = indexa(v);

	cout << "\n Imprime vector de punteros ordenado\n\n";

	for(const int* elem : ordenado)
		cout << *elem << endl;

	////////////
	//Inciso b//
	////////////
	
	cout <<"\n\nInciso b\n\n";

	vector<string> vs;

	vs.push_back("amen ");
	vs.push_back("om");
	vs.push_back("final de ");
	vs.push_back("Ex");
	vs.push_back("ic");

	cout << "Imprimo vector desordenado\n\n";

	for(string elem : vs)
		cout  << elem;

	vector<const string*> sordenado = indexa_temp(vs);
	cout << "\n\n Imprime vector de punteros ordenado\n\n";

	for(const string* elem : sordenado)
		cout << *elem;
	cout << endl;



	return 0;
}
