#include <iostream>
#include <set>

using namespace std;

struct TreeNode
{
    TreeNode* left;
    TreeNode* right;

    TreeNode(TreeNode* left = nullptr, TreeNode* right = nullptr) : left(left), right(right) {}
};

bool fue_visitado(TreeNode* sospechoso, set<TreeNode*> nodos){
	//Nodoso tiene la lista de los nodos que se fueron recorriendo en ese camino
	//Si sospechoso ya esta en nodo, quiere decir que pasé dos veces por el mismo.

	if(sospechoso == nullptr) return false;
	if(nodos.contains(sospechoso)) return true;	

	nodos.insert(sospechoso);

	return fue_visitado(sospechoso->right, nodos) || fue_visitado(sospechoso->left, nodos);
}
	

	

bool es_impostor(TreeNode* sospechoso){
	//
	if(sospechoso == nullptr) return false;
	set<TreeNode*> nodos;
	nodos.insert(sospechoso);

	return fue_visitado(sospechoso->right, nodos) || fue_visitado(sospechoso->left, nodos);
}



int main()
{
    /* �rbol verdadero
     *        x
     *       / \
     *     x     x
     *    / \   / \
     *   x   x  x  x
     */
    TreeNode* tree =
        new TreeNode(new TreeNode(new TreeNode, new TreeNode),
            new TreeNode(new TreeNode, new TreeNode));
    /* "�rbol" impostor
     *      ----->x
     *     /     / \
     *    /    x     x
     *   /    / \   / \
     *  |    x   x  x  x
     *  |__/
     */
    TreeNode* impostor =
        new TreeNode(new TreeNode(new TreeNode, new TreeNode),
            new TreeNode(new TreeNode, new TreeNode));
    impostor->left->left = impostor;

    cout << " El arbol tree " << (es_impostor(tree) ? "" : "NO ") << "es impostor" << endl;
    cout << " El arbol impostor " << (es_impostor(impostor) ? "" : "NO ") << "es impostor" << endl;

    return 0;
}
