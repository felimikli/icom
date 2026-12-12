#include <iostream>

#include <vector>
#include <algorithm>
#include <set>

using namespace std;

struct TreeNode
{
    TreeNode* left;
    TreeNode* right;

    TreeNode(TreeNode* left = nullptr, TreeNode* right = nullptr) : left(left), right(right) {}
};

/**
 * Comprueba si un supuesto árbol es realmente un árbol o si contiene ciclos.
 */
bool es_impostor(TreeNode* sospechoso, std::set<TreeNode*> &visitados)
{
    if (sospechoso == nullptr)
        return false;

    if (visitados.find(sospechoso) != visitados.end())
        return true;
    
    visitados.insert(sospechoso);

    return es_impostor(sospechoso->left, visitados) || es_impostor(sospechoso->right, visitados);
}

bool es_impostor(TreeNode* sospechoso)
{
    std::set<TreeNode*> visitados = {};
    return es_impostor(sospechoso, visitados);
}

int main()
{
    /* Árbol verdadero
     *        x
     *       / \
     *     x     x
     *    / \   / \
     *   x   x  x  x
     */
    TreeNode* tree =
        new TreeNode(new TreeNode(new TreeNode, new TreeNode),
            new TreeNode(new TreeNode, new TreeNode));
    /* "Árbol" impostor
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
