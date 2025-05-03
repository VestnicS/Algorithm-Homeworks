#include <iostream>
#include <algorithm>
#include <vector>
#include <cassert>
#include <exception>

class AVLTree
{
private:
    struct Node
    {
        int el;
        Node *left, *right;
        int h;
        int count;
        Node(int _el) : el(_el), left(nullptr), right(nullptr), h(1), count(1) {}
    };

    Node* _root;

    int get_h(Node* root) 
    {
        return (root == nullptr) ? 0 : root->h;
    }

    int get_count(Node* root) 
    {
        return (root == nullptr) ? 0 : root->count;
    }

    void update_node(Node* root) 
    {
        if (root == nullptr) 
            return;
        root->h = 1 + std::max(get_h(root->left), get_h(root->right));
        root->count = 1 + get_count(root->left) + get_count(root->right);
    }

    Node* rotate_right(Node* root) 
    {
        Node* l = root->left;
        Node* temp = l->right;

        l->right = root;
        root->left = temp;

        update_node(root);
        update_node(l);

        return l;
    }

    Node* rotate_left(Node* root) 
    {
        Node* r = root->right;
        Node* temp = r->left;

        r->left = root;
        root->right = temp;

        update_node(root);
        update_node(r);

        return r;
    }

    int get_balance(Node* root) 
    {
        return (root == nullptr) ? 0 : get_h(root->left) - get_h(root->right);
    }

    Node* insert(Node* root, int key) 
    {
        if (root == nullptr)
            return new Node(key);

        if (key < root->el)
            root->left = insert(root->left, key);
        else if (key > root->el)
            root->right = insert(root->right, key);
        else
            return root;

        update_node(root);

        int balance = get_balance(root);

        if (balance > 1 && key < root->left->el)
            return rotate_right(root);

        if (balance < -1 && key > root->right->el)
            return rotate_left(root);

        if (balance > 1 && key > root->left->el) 
        {
            root->left = rotate_left(root->left);
            return rotate_right(root);
        }

        if (balance < -1 && key < root->right->el) 
        {
            root->right = rotate_right(root->right);
            return rotate_left(root);
        }

        return root;
    }

    int get_k_stat(Node* root, int k) 
    {
        int left_count = get_count(root->left);

        if (k < left_count)
            return get_k_stat(root->left, k);
        else if (k > left_count)
            return get_k_stat(root->right, k - left_count - 1);
        else
            return root->el;
    }

    void out(Node* root)
    {
        if(root == nullptr)
            return;
        out(root->left);
        std::cout << root->el << " ";
        out(root->right);
    }

public: 
    AVLTree(): _root(nullptr) {};

    AVLTree(int _el): _root(new Node(_el)) {};

    void insert(int _el)
    {
        _root = insert(_root, _el);
        return;
    }

    int get_k_stat(int k)
    {
        if(_root == nullptr || k < 0 || k >= _root->count)
            throw std::out_of_range("k is invalid");
        return get_k_stat(_root, k);
    }

    void out()
    {
        out(_root);
        return;
    }
};

int main()
{
    int n;
    AVLTree tree;
    std::cout << "Enter a size of array: ";
    std::cin >> n;
    std::cout << "Enter the array: ";
    for (int i = 0; i < n; i++)
    {
        int temp;
        std::cin >> temp;
        tree.insert(temp);
    }
    int k;
    std::cout << "Enter k for statistic: ";
    std::cin >> k;
    std::cout << tree.get_k_stat(k) << '\n';
    tree.out();
}