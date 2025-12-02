#ifndef NODE_H
#define NODE_H

#include <string>

struct Node {
    std::string word; 
    int frequency;   
    Node *left;
    Node *right;

    Node(std::string w, int f) : word(w), frequency(f), left(nullptr), right(nullptr) {}

    Node(int f, Node *l, Node *r) : word(""), frequency(f), left(l), right(r) {}

    bool isLeaf() const {
        return left == nullptr && right == nullptr;
    }
};

#endif