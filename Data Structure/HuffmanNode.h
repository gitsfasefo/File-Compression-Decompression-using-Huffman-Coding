// ============================================================
// Marwan (Student 1) - Huffman Tree (Node Definition)
// Responsibility: Defines a single node in the Huffman Binary Tree.
//
// How it works:
// - Leaf nodes store an actual character (ch) and its frequency (freq).
// - Internal (parent) nodes store the combined frequency of their
//   left and right children, and do not represent a real character.
// ============================================================
#ifndef HUFFMAN_NODE_H
#define HUFFMAN_NODE_H

struct Node {
    unsigned char ch;   // Character / byte value (0 to 255). Unsigned avoids negative array indices.
    int freq;           // How many times this character (or subtree) appears in the file.
    Node* left;         // Pointer to left child  (represents bit '0' in the Huffman code).
    Node* right;        // Pointer to right child (represents bit '1' in the Huffman code).

    // Constructor: initializes a new node (leaf node by default when l and r are nullptr).
    Node(unsigned char c, int f, Node* l = nullptr, Node* r = nullptr) {
        ch = c;
        freq = f;
        left = l;
        right = r;
    }

    // Returns true if this node has no children (meaning it holds an actual character).
    bool isLeaf() {
        return left == nullptr && right == nullptr;
    }
};

#endif // HUFFMAN_NODE_H
