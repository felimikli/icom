#include <iostream>
#include <string>
#include <random>
#include <ctime>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include <stdexcept>

using namespace std;

vector<int> get_cifras(int num, int ncif){
	vector<int> cifras;
	int n = num;

	for(int i = 0; i < ncif; i++){
		int cifra = num % 10;
		cifras.push_back(cifra);
		num /= 10;
	}

	if(num > 0){
		cout << "Error " << n << " más de " << ncif << " cifras\n";
		throw n;
	}

	return cifras;
}

int get_b(vector<int> cifras){
	//YA me llega el vector ordenado de menor a mayor
	
	int sz = cifras.size();
	int b = 0;
	int pot = 1; //El más chico comienza siendo el menos significativo

	for(int i = 0 ; i  < sz; i ++){
		b+= (cifras[i] * pot);
		pot *=10;
	}	

	return b;
}

int get_a(vector<int> cifras){
	int sz = cifras.size();
	int a = 0;
	int pot = 1;

	for(int i = sz-1; i >= 0; i--){
		a+= (cifras[i] * pot);
		pot *=10;
	}	

	return a;
}	





unsigned int punto_fijo(unsigned int num, unsigned int ncif){

	//Consigo las cifras
	vector<int> cifras = get_cifras(num, ncif);

	//consigo a, b y c
	sort(cifras.rbegin(), cifras.rend());
	int a = get_a(cifras);
	int b = get_b(cifras);

	int c = a-b;

	cout << "a " << a << endl;
	cout << "b " << b << endl;
	cout << "c " << c << endl;

	cout << endl << endl;

	if(c == num) return num;



	return punto_fijo(c,ncif);
}
	
int main(void){

    unsigned int n=9995;
    unsigned int ncifras=4;
    unsigned int pfijo = 6174;

    //Siempre queda en 6174 con 4 cifras, si las 4 cifras no son todas iguales
    if(pfijo==punto_fijo(n,ncifras))
        cout << "OK" << endl;
    else
        cout << "ERROR" << endl;

    return 0;
}
