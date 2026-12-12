#include <vector>
#include <iostream>
#include <algorithm>

using namespace std;

bool cmp(const int* p1, const int* p2)
{
	return *p1 < *p2;
}
vector<const int*> indexa(const vector<int> &v)
{
	vector<const int*> res;
	for (const auto& a : v)
		res.push_back(&a);

	sort(res.begin(), res.end(), cmp);

	return res;
}

template <class T>
bool cmp(const T *p1, const T *p2)
{
	return *p1 < *p2;
}

template <class T>
vector<T *> indexa(const vector<T> &v)
{
	vector<T *> res;
	for (const auto& a : v)
		res.push_back((T *) &a);

	sort(res.begin(), res.end(), cmp<T>);

	return res;
}



int main() {
	vector<int> v = { 2,1,4,3,8,0 };

	vector<const int*> idx = indexa(v);

	for (auto x : idx) {
		cout << *x << endl;
	}

	vector<string> vs = { "ZOO", "ABC", "ICOM", "FINAL" , "PARCIAL" };

	vector<string*> idxs = indexa(vs);

	for (auto x : idxs) {
		cout << *x << endl;
	}

}
