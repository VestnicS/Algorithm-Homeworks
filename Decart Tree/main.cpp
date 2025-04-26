#include <iostream>
#include <ctime>
#include <vector>
#include <unordered_set>
#include <algorithm>

template<typename T>
class Decart_tree
{
private:
    struct Node
    {
        T x;
        int y;
        Node* left = nullptr, *right = nullptr;
        Node(T _x, int _y) : x(_x), y(_y), left(nullptr), right(nullptr) {};
    };

    int _size;
    Node* root;
    std::unordered_set<int> used_y;

    int generate_unique_y() 
    {
        int y;
        do
        {
            y = rand() % 1000000 + 1;
        } while (used_y.count(y) > 0);
        used_y.insert(y);
        return y;
    }

    Node* merge(Node* left, Node* right)
    {
        if (left == nullptr) 
            return right;
        if (right == nullptr)
            return left;
        if (left->y > right->y)
        {
            left->right = merge(left->right, right);
            return left;
        }
        else
        {
            right->left = merge(left, right->left);
            return right;
        }
    }

    std::pair<Node*, Node*> split(Node* tree, const T& elem)
    {
        if (tree == nullptr) 
            return {nullptr, nullptr};

        if (tree->x < elem)
        {
            auto [left, right] = split(tree->right, elem);
            tree->right = left;
            return {tree, right};
        }
        else
        {
            auto [left, right] = split(tree->left, elem);
            tree->left = right;
            return {left, tree};
        }
    }

    void out(Node* root)
    {
        if(root == nullptr)
            return;

        out(root->left);
        std::cout << root->x << " ";
        out(root->right);
    }

public:
    Decart_tree() : _size(0), root(nullptr) {}

    void insert(const T& elem)
    {
        int y = generate_unique_y();
        auto [left, right] = split(root, elem);
        root = merge(merge(left, new Node(elem, y)), right);
        ++_size;
    }

    void remove(const T& elem) 
    {
        auto [left, temp] = split(root, elem);
        auto [mid, right] = split(temp, elem + 1);

        if (mid != nullptr) 
        {
            Node* mid_left = mid->left;
            Node* mid_right = mid->right;
            used_y.erase(mid->y);
            delete mid;
            _size--;
            Node* new_mid = merge(mid_left, mid_right);
            root = merge(merge(left, new_mid), right);
        } 
        else 
            root = merge(left, right);
    }

    void out()
    {
        out(root);
    }

    int size() const
    {
        return _size;
    }
};

int main() 
{
    srand(time(nullptr));

}