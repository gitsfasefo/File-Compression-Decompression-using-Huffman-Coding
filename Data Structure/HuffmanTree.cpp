#include "HuffmanTree.h"

#include <iostream>

using namespace std;

Node* buildHuffmanTree(MinHeap& pq) {
    if (pq.isEmpty()) {
        return nullptr;
    }

    while (pq.getSize() > 1) {
        Node* left = pq.extractMin();
        Node* right = pq.extractMin();

        Node* parent = new Node(0, left->freq + right->freq, left, right);

        pq.insert(parent);
    }

    return pq.extractMin();
}

void generateCodes(Node* root, string code, string codes[256]) {
    if (root == nullptr) {
        return;
    }

    if (root->isLeaf()) {
        if (code == "") {
            codes[root->ch] = "0";
        } else {
            codes[root->ch] = code;
        }
        return;
    }

    generateCodes(root->left, code + "0", codes);
    generateCodes(root->right, code + "1", codes);
}

void deleteTree(Node* root) {
    if (root == nullptr) {
        return;
    }
    deleteTree(root->left);
    deleteTree(root->right);
    delete root;
}

void printCodes(int freq[256], string codes[256]) {
    cout << "\nChar\t\tFreq\tCode\n";
    cout << "--------------------------------\n";
    for (int i = 0; i < 256; i++) {
        if (freq[i] > 0) {
            if (i == ' ')                 cout << "[SPACE]\t\t";
            else if (i == '\n')           cout << "[\\n]\t\t";
            else if (i == '\r')           cout << "[\\r]\t\t";
            else if (i == '\t')           cout << "[\\t]\t\t";
            else if (i >= 33 && i <= 126) cout << "'" << (char)i << "'\t\t";
            else                          cout << "ASCII(" << i << ")\t";

            cout << freq[i] << "\t" << codes[i] << "\n";
        }
    }
}
