#include <iostream>
#include <cmath>

using namespace std;

int contarCuadrados(double r);
double dist(double x, double y){
	return sqrt((x*x + y*y));
}

int fill(int** mat, double r,  int x, int y);

int ej(double r, double l){
	double x = r/l;
	return contarCuadrados(x);
}


int main(void){

	double l = 0.1;
	double r = 5;

	cout << "Catidad de cuadrados con r = " << r << " l = " << l <<endl << ej(r,l) << endl;

	return 0;
}


int contarCuadrados(double r){

	//Lo hago en el cuadrante 1, y multiplico por 4, por simetria 
	int n = r+1;
	int** mat = new int*[n];

	for(int i = 0; i < n; i++){
		 mat[i] = new int[n];
		for(int j = 0; j < n; j++){
			mat[i][j] = 0;
		}
	}

	int res =  4*fill(mat,r,0,0);



	for(int i = 0; i < n; i++){
		delete [] mat[i];
	}

	delete [] mat;

	return res;
}

int fill(int** mat, double r, int x, int y){
	if( x > r) return 0;
	if( y > r) return 0;
	if(mat[x][y] == 1) return 0;

	mat[x][y] = 1;
	if(dist(x+ 1,y+1) > r) return 0;

	return ( 1 + fill(mat,r,x+1,y) + fill(mat,r,x,y+1));
}

