#include <cassert>
#include <cctype>
#include <string.h>
#include <iostream>

using namespace std;

#define ALPHABET_SIZE 26
// funcion auxiliar: retorna el indice que le corresponde a un caracter dado
static int getIndexForChar(int c)
{
	int ret = toupper(c) - 'A'; //  calcula el indice pasando la letra a mayuscula
	assert(ret >= 0 && ret < ALPHABET_SIZE);
	return ret;
}

// funcion auxiliar: retorna el caracter que le corresponde a un indice dado
static char getCharForIndex(int i)
{
	assert(i >= 0 && i < ALPHABET_SIZE);
	return i + 'A';
}

struct TrieNode
{
	TrieNode()
	{
		for (int i = 0; i < ALPHABET_SIZE; ++i)
			children[i] = nullptr;
	}
	~TrieNode()
	{
		for (int i = 0; i < ALPHABET_SIZE; ++i)
			delete children[i];
	}

	unsigned int numKeys()
	{
		if (this == nullptr)
			return 0;
		unsigned int ret = 0;
		if (defineKey)
			ret = 1;
		for (int i = 0; i < ALPHABET_SIZE; i++)
			ret += children[i]->numKeys();
		return ret;
	}

	// metodo que clona un nodo en uno igual, pero totalmente independiente.
	TrieNode *clone() const{
		if(this == nullptr) return nullptr;
		
		TrieNode *out = new TrieNode;
		out->defineKey = this->defineKey;

		for (int i = 0; i < ALPHABET_SIZE; ++i)
			out->children[i] = this->children[i]->clone();

		return out;
	}


	void merge(const TrieNode *t){
		//Asumo que los dos Node  son root, o que tienen la misma letra
		if(this == nullptr){
			cout << "Error entrada null\n";
			return;
		}

		if(t == nullptr){
			cout << "Error entrada t null\n";
			return;
		}

		this->defineKey = (this->defineKey || t->defineKey);

		for (int i = 0; i < ALPHABET_SIZE; ++i){
			if(t->children[i] == nullptr) continue;

			if(this->children[i] == nullptr){
				children[i] = t->children[i]->clone();
				continue;
			}
			this->children[i]->merge(t->children[i]);
		}

		return;
	}


	bool defineKey = false; // true/false si define o no una clave
	TrieNode *children[ALPHABET_SIZE];
};

// estructura de un Trie
struct Trie
{
	Trie()
	{
		root = new TrieNode;
	}
	Trie(TrieNode *r)
	{
		root = r;
	}
	~Trie()
	{
		delete root;
	}

	// agrega una clave al Trie
	void insertKey(const char key[])
	{
		TrieNode *pCursor = root;
		// va recorriendo el prefix, creando nodos si es necesario
		for (size_t level = 0; level < strlen(key); level++)
		{
			int index = getIndexForChar(key[level]);
			if (pCursor->children[index] == nullptr)
				pCursor->children[index] = new TrieNode;
			pCursor = pCursor->children[index];
		}
		// marca defineKey en el ultimo valor de pCursor si es que no estaba ya definido como clave
		if (pCursor->defineKey == false)
		{
			pCursor->defineKey = true;
			numKeys++; // aumento la cantidad de claves del trie
		}
	}

	// busca el nodo donde termina un prefix
	TrieNode *searchPrefix(const char key[]) const
	{
		size_t length = strlen(key);
		TrieNode *pCursor = root;

		// va recorriendo el prefix
		for (size_t level = 0; level < length; level++)
		{
			int index = getIndexForChar(key[level]);
			if (!pCursor->children[index]) // si no se extiende, la clave no existe
				return nullptr;
			pCursor = pCursor->children[index];
		}
		return pCursor;
	}

	bool existKey(const char key[])
	{
		TrieNode *pCursor = searchPrefix(key);
		return pCursor != nullptr && pCursor->defineKey == true;
	}
	int trieNumWordsWithPrefix(const char *prefix)
	{
		TrieNode *keyNode = searchPrefix(prefix);
		return keyNode->numKeys();
	}

	bool check()
	{
		unsigned int nk = root->numKeys();
		return nk == numKeys;
	}

	TrieNode *root;			  // contenedor real de datos
	unsigned int numKeys = 0; // numero de claves en el trie
};

Trie *trieMerge(const Trie *t1, const Trie *t2){
	TrieNode* aux;
	
	aux = t1->root->clone();

	aux->merge(t2->root);

	Trie* res = new Trie(aux);

	return res;
}


int main()
{
	Trie *t1 = new Trie;
	Trie *t2 = new Trie;

	t1->insertKey("hola");
	t1->insertKey("ahola");
	t1->insertKey("bhola");
	t1->insertKey("holaZ");
	t1->insertKey("holaX");
	t1->insertKey("holP");
	t1->insertKey("ho");

	t2->insertKey("ahola");
	t2->insertKey("ahola");
	t2->insertKey("vhola");
	t2->insertKey("polaZ");
	t2->insertKey("holaX");

	Trie *t3 = trieMerge(t1, t2);

	if (t3->existKey("vhola") && t3->existKey("holaZ") && t3->existKey("ahola"))
	{
		cout << "OK" << endl;
	}
	else
	{
		cout << "No se encontraron algunas claves en el arbol mergeado" << endl;
	}

	delete t1;
	delete t2;
	delete t3;

	return 0;
}
