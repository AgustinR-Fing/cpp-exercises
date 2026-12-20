#include <stdio.h>

struct Node {
    int key;
    Node* left;
    Node* right;
};

// Add a key to the tree. If the key is already there, do nothing
void insert(Node*& root, int key) {
    if (root == nullptr) {
        root = new Node;
        root->key = key;
        root->left = nullptr;
        root->right = nullptr;
    } else if (key < root->key) {
        insert(root->left, key);
    } else if (key > root->key) {
        insert(root->right, key);
    }
}

bool search(Node* root, int key) {
    if (root == nullptr) {
        return false;
    }
    if (key == root->key) {
        return true;
    }
    if (key < root->key) {
        return search(root->left, key);
    }
    return search(root->right, key);
}

// The height of an empty tree is 0
int height(Node* root) {
    if (root == nullptr) {
        return 0;
    }
    int left = height(root->left);
    int right = height(root->right);
    if (left > right) {
        return left + 1;
    }
    return right + 1;
}

// left, node, right (the keys come out in order)
void inorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    inorder(root->left);
    printf("%d ", root->key);
    inorder(root->right);
}

// node, left, right
void preorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    printf("%d ", root->key);
    preorder(root->left);
    preorder(root->right);
}

// left, right, node
void postorder(Node* root) {
    if (root == nullptr) {
        return;
    }
    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->key);
}

// Delete all the nodes. The children go first, then the node
void freeTree(Node*& root) {
    if (root == nullptr) {
        return;
    }
    freeTree(root->left);
    freeTree(root->right);
    delete root;
    root = nullptr;
}

int main() {
    Node* root = nullptr;

    int keys[] = {50, 30, 70, 20, 40, 60, 80, 35};
    for (int i = 0; i < 8; i++) {
        insert(root, keys[i]);
    }

    printf("inorder:   ");
    inorder(root);
    printf("\n");
    printf("preorder:  ");
    preorder(root);
    printf("\n");
    printf("postorder: ");
    postorder(root);
    printf("\n");

    printf("height: %d\n", height(root));
    printf("Is 60 in the tree? %s\n", search(root, 60) ? "yes" : "no");
    printf("Is 65 in the tree? %s\n", search(root, 65) ? "yes" : "no");

    freeTree(root);
    return 0;
}
