#ifndef HUFFMAN_NODE_H
#define HUFFMAN_NODE_H

struct Node {
    unsigned char ch;
    int freq;
    Node* left;
    Node* right;

    Node(unsigned char c, int f, Node* l = nullptr, Node* r = nullptr) {
        ch = c;
        freq = f;
        left = l;
        right = r;
    }

    bool isLeaf() {
        return left == nullptr && right == nullptr;
    }
};

#endif
