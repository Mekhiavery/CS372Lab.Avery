#include <iostream>
#include <list>
#include "../Tree.hpp"

using namespace std;

template <typename T>
list<T>& getFringe(const Tree<T>& tree, list<T>& fringe)
{
    if (tree.isEmpty())
    {
        return fringe;
    }

    Tree<T> leftTree = tree.left();
    Tree<T> rightTree = tree.right();

    if (leftTree.isEmpty() && rightTree.isEmpty())
    {
        fringe.push_back(tree.root());
        return fringe;
    }

    if (!leftTree.isEmpty())
    {
        getFringe(leftTree, fringe);
    }

    if (!rightTree.isEmpty())
    {
        getFringe(rightTree, fringe);
    }

    return fringe;
}

template <typename T>
bool hasSameFringe(const Tree<T>& tree1, const Tree<T>& tree2)
{
    list<T> fringe1;
    list<T> fringe2;

    getFringe(tree1, fringe1);
    getFringe(tree2, fringe2);

    return fringe1 == fringe2;
}

int main()
{
    Tree<int> tree1 =
        Tree<int>(
            Tree<int>(Tree<int>(), 2, Tree<int>()),
            5,
            Tree<int>(Tree<int>(), 8, Tree<int>())
        );

    Tree<int> tree2 =
        Tree<int>(
            Tree<int>(),
            2,
            Tree<int>(
                Tree<int>(),
                5,
                Tree<int>(Tree<int>(), 8, Tree<int>())
            )
        );

    list<int> fringe1;
    list<int> fringe2;

    getFringe(tree1, fringe1);
    getFringe(tree2, fringe2);

    cout << "Tree 1 fringe: ";
    for (int value : fringe1)
    {
        cout << value << " ";
    }

    cout << endl;

    cout << "Tree 2 fringe: ";
    for (int value : fringe2)
    {
        cout << value << " ";
    }

    cout << endl;

    if (hasSameFringe(tree1, tree2))
    {
        cout << "The trees have the same fringe." << endl;
    }
    else
    {
        cout << "The trees do not have the same fringe." << endl;
    }

    return 0;
}