#include <iostream>
#include <cstring>
#include <cstdlib>
#include "splay.h"

using namespace std;

struct Node {
    int ip;
    int packet;
    
    Node *left, *right, *parent;

    Node(int ip) : ip(ip), packet(0), left(nullptr), right(nullptr), parent(nullptr) {}
};

Node* root = nullptr;
void leftRotate(Node* x) {
    Node* y = x->right;
    if (!y) return;

    x->right = y->left;
    if (y->left) y->left->parent = x;

    y->parent = x->parent;

    if (!x->parent)
        root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

void rightRotate(Node* x) {
    Node* y = x->left;
    if (!y) return;

    x->left = y->right;
    if (y->right) y->right->parent = x;

    y->parent = x->parent;

    if (!x->parent)
        root = y;
    else if (x == x->parent->right)
        x->parent->right = y;
    else
        x->parent->left = y;

    y->right = x;
    x->parent = y;
}
void splay(Node* n) {
    while (n->parent) {
        if (!n->parent->parent) {
            if (n->parent->left == n)
                rightRotate(n->parent);
            else
                leftRotate(n->parent);
        } else {
            Node* p = n->parent;
            Node* g = p->parent;

            if (p->left == n && g->left == p) {
                rightRotate(g);
                rightRotate(p);
            } else if (p->right == n && g->right == p) {
                leftRotate(g);
                leftRotate(p);
            } else if (p->right == n && g->left == p) {
                leftRotate(p);
                rightRotate(g);
            } else {
                rightRotate(p);
                leftRotate(g);
            }
        }
    }
}
void insert_ip(int ip) {
    Node* z = root;
    Node* p = nullptr;

    while (z) {
        p = z;
        if (ip < z->ip) z = z->left;
        else z = z->right;
    }

    z = new Node(ip);
    z->parent = p;

    if (!p)
        root = z;
    else if (ip < p->ip)
        p->left = z;
    else
        p->right = z;

    splay(z);
}

int search_ip(int ip) {
    Node* z = root;
    while (z) {
        if (z->ip == ip) {
            splay(z);
            z->packet = rand() % 200;
            return z->packet;
        }
        z = (ip < z->ip) ? z->left : z->right;
    }
    return -1;
}
void inorderUtil(Node* n, char* buffer, int& pos, int max) {
    if (!n || pos >= max) return;

    inorderUtil(n->left, buffer, pos, max);

    pos += snprintf(buffer + pos, max - pos,
        "192.168.3.%d -> %d\n", n->ip, n->packet);

    inorderUtil(n->right, buffer, pos, max);
}

void inorder(char* buffer, int bufferSize) {
    int pos = 0;
    inorderUtil(root, buffer, pos, bufferSize);
}

