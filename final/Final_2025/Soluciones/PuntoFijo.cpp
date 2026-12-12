#include <iostream>
#include <vector>
#include <cassert>
#include <algorithm>

using namespace std;

vector<unsigned char> get_cifras(unsigned int n, unsigned int ncifras)
{
    assert(ncifras>1);
    vector<unsigned char> cif;
    while(ncifras--)
    {
        cif.push_back(n%10);
        n/=10;
    }
    return cif;
}
unsigned int set_number(vector<unsigned char>v)
{
    unsigned int num=0;
    unsigned int pot=1;
    for(size_t i=0;i<v.size();++i,pot*=10)
    {
        num += v[i]*pot;
    }
    return num;
}

void print_cifras(vector<unsigned char>cifras)
{
    for(int c : cifras)
        cout << c;
    cout << endl;
}

unsigned int punto_fijo(unsigned int num, unsigned int ncif)
{
    vector<unsigned char> cifras;
    unsigned int viejo_num=0;

    while(viejo_num!=num)
    {   viejo_num=num;
        cifras = get_cifras(num,ncif);
//        print_cifras(cifras);
        sort(cifras.begin(),cifras.end());
        int mayor = set_number(cifras);
        sort(cifras.rbegin(),cifras.rend());
        int menor = set_number(cifras);
        num = mayor - menor;
//        cout << mayor << " - " << menor << " = " << num << endl;
    }

    return num;
}

int main()
{
    unsigned int n=1211;
    unsigned int ncifras=4;
    unsigned int pfijo = 6174;

    if(pfijo==punto_fijo(n,ncifras))
        cout << "Felicitaciones. El resultado es correcto." << endl;
    else
        cout << "El resultado es Incorrecto. Revise su codigo." << endl;

}