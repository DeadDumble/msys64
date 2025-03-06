
#include <climits>
#include "bstA.h"

BST::BST(int size) {
    capacity = size;
    tree = new int[capacity];
    for(int i = 0; i < size; i++) {
        tree[i] = INT_MIN;
    }
}

BST::~BST() {
    delete[] tree;
}

int BST::leftChild(int index) {
    return 2 * index + 1;
}

int BST::rightChild(int index) {
    return 2 * index + 2;
}

int BST::parent(int index) {
    return (index - 1) / 2;
}

void BST::insertI(int data) {
    if(tree[0] == INT_MIN) {
        tree[0] = data;
        return;
    }

    int index = 0;

    while(index < capacity) {
        if(tree[index] == data) {
            cout << "Duplicate value " << data << " ignored." << endl;
            return;
        }

        if(data < tree[index]) {
            if(leftChild(index) < capacity && tree[leftChild(index)] == INT_MIN) {
                tree[leftChild(index)] = data;
                return;
            }
            index = leftChild(index);
        } else {
            if(rightChild(index) < capacity && tree[rightChild(index)] == INT_MIN) {
                tree[rightChild(index)] = data;
                return;
            }
            index = rightChild(index);
        }
    }
}

void BST::insertR(int data) {
    insertRhelper(0, data);
}

void BST::insertRhelper(int index, int data) {
    if(index >= capacity) return;
    
    if(tree[index] == INT_MIN) {
        tree[index] = data;
        return;
    }
    
    if (data < tree[index]) {
        insertRhelper(leftChild(index), data);
    } else {
        insertRhelper(rightChild(index), data);
    }
}

bool BST::searchI(int data) {
    int index = 0;
    while(index < capacity) {
        if(tree[index] == INT_MIN) return false;
        if(tree[index] == data) return true;
        index = (data < tree[index]) ? leftChild(index) : rightChild(index);
    }
    return false;
}

bool BST::searchR(int data) {
    return searchRhelper(0, data);
}

bool BST::searchRhelper(int index, int data) {
    if(index >= capacity || tree[index] == INT_MIN) return false;
    if(tree[index] == data) return true;
    return (data < tree[index]) ? searchRhelper(leftChild(index), data) : searchRhelper(rightChild(index), data);
}

void BST::preorder(int index) {
    if (index >= capacity || tree[index] == INT_MIN) return;
    cout << tree[index] << " ";
    preorder(leftChild(index));
    preorder(rightChild(index));
}

void BST::inorder(int index) {
    if (index >= capacity || tree[index] == INT_MIN) return;
    inorder(leftChild(index));
    cout << tree[index] << " ";
    inorder(rightChild(index));
}

void BST::postorder(int index) {
    if (index >= capacity || tree[index] == INT_MIN) return;
    postorder(leftChild(index));
    postorder(rightChild(index));
    cout << tree[index] << " ";
}

void BST::printTree(int index, int depth) {
    if(index >= capacity || tree[index] == INT_MIN) return;
    printTree(rightChild(index), depth + 1);
    for (int i = 0; i < depth; i++) cout << "   ";
    cout << tree[index] << endl;
    printTree(leftChild(index), depth + 1);
}
