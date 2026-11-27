
#include <iostream>
#include <string>
using namespace std;

// ---------------------- ЗАВДАННЯ 1 ----------------------
// T1 - тип елементів масиву, T2 - тип шуканого значення, size - розмір масиву

template <class T1, class T2>
int findIndex(T1* arr, T2 value, int size)
{
    for (int i = 0; i < size; i++)
        if (arr[i] == value)
            return i;
    return -1;
}

// ---------------------- ЗАВДАННЯ 2 ----------------------
template <class T>
class BinaryTree
{
private:
    struct Node
    {
        T data;
        Node* left;
        Node* right;
        Node(const T& v) : data(v), left(NULL), right(NULL) {}
    };

    Node* root;
    int count;

    bool insertNode(Node*& node, const T& value)
    {
        if (node == NULL)
        {
            node = new Node(value);
            return true;
        }
        if (value < node->data)
            return insertNode(node->left, value);
        if (node->data < value)
            return insertNode(node->right, value);
        return false;
    }

    bool searchNode(Node* node, const T& key) const
    {
        if (node == NULL)
            return false;
        if (key < node->data)
            return searchNode(node->left, key);
        if (node->data < key)
            return searchNode(node->right, key);
        return true;
    }

    void ascending(Node* node) const
    {
        if (node == NULL)
            return;
        ascending(node->left);
        cout << node->data << ' ';
        ascending(node->right);
    }

    void descending(Node* node) const
    {
        if (node == NULL)
            return;
        descending(node->right);
        cout << node->data << ' ';
        descending(node->left);
    }

    void clear(Node* node)
    {
        if (node == NULL)
            return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

    BinaryTree(const BinaryTree&);
    BinaryTree& operator=(const BinaryTree&);

public:
    BinaryTree() : root(NULL), count(0) {}
    ~BinaryTree() { clear(root); }

    void add(const T& value)
    {
        if (insertNode(root, value))
            count++;
    }
    bool search(const T& key) const
    {
        return searchNode(root, key);
    }
    void printAscending() const            // обхід у висхідному порядку
    {
        ascending(root);
        cout << endl;
    }
    void printDescending() const           // обхід у спадному порядку
    {
        descending(root);
        cout << endl;
    }
    int size() const { return count; }
};

int main()
{
    // ===== Завдання 1 =====
    int a[] = { 5, 12, -3, 8, 20, 7 };
    double b[] = { 1.5, 2.25, 3.75, 4.0, 9.8 };
    char c[] = { 'a', 'k', 'z', 'm' };

    cout << "int, search 8:      " << findIndex(a, 8, 6) << endl;
    cout << "int, search 100:    " << findIndex(a, 100, 6) << endl;
    cout << "double, search 3.75:" << findIndex(b, 3.75, 5) << endl;
    cout << "double, search 7.1: " << findIndex(b, 7.1, 5) << endl;
    cout << "char, search z:     " << findIndex(c, 'z', 4) << endl;
    cout << "char, search q:     " << findIndex(c, 'q', 4) << endl;
    cout << "int array, double 20.0: " << findIndex(a, 20.0, 6) << endl;
    cout << endl;

    // ===== Завдання 2 =====

    BinaryTree<int> t1;
    t1.add(50); t1.add(30); t1.add(70); t1.add(20);
    t1.add(40); t1.add(60); t1.add(80); t1.add(30); // 30 - дублікат
    cout << "Tree<int>, size = " << t1.size() << endl;
    cout << "Ascending:  "; t1.printAscending();
    cout << "Descending: "; t1.printDescending();
    cout << "search 60: " << (t1.search(60) ? "found" : "not found") << endl;
    cout << "search 55: " << (t1.search(55) ? "found" : "not found") << endl;
    cout << endl;


    BinaryTree<double> t2;
    t2.add(3.14); t2.add(1.41); t2.add(2.71);
    t2.add(0.57); t2.add(4.67); t2.add(1.62);
    cout << "Tree<double>, size = " << t2.size() << endl;
    cout << "Ascending:  "; t2.printAscending();
    cout << "Descending: "; t2.printDescending();
    cout << "search 2.71: " << (t2.search(2.71) ? "found" : "not found") << endl;
    cout << "search 9.99: " << (t2.search(9.99) ? "found" : "not found") << endl;
    cout << endl;


    BinaryTree<string> t3;
    t3.add("kiwi"); t3.add("apple"); t3.add("mango");
    t3.add("banana"); t3.add("cherry");
    cout << "Tree<string>, size = " << t3.size() << endl;
    cout << "Ascending:  "; t3.printAscending();
    cout << "Descending: "; t3.printDescending();
    cout << "search mango: " << (t3.search("mango") ? "found" : "not found") << endl;
    cout << "search grape: " << (t3.search("grape") ? "found" : "not found") << endl;

    return 0;
}