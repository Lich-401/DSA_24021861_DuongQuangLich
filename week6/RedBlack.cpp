
#include <iostream>
using namespace std;

const int RED = 0;
const int BLACK = 1;

struct Node {
    int data;
    int color;

    Node* left;
    Node* right;
    Node* parent;
};

struct RedBlackTree {
    Node* root;
    Node* TNULL;

    // 1. Khoi tao cay
    RedBlackTree() {
        TNULL = new Node;
        TNULL->color = BLACK;
        TNULL->left = TNULL;
        TNULL->right = TNULL;
        TNULL->parent = TNULL;

        root = TNULL;
    }

    // 2. Tao node moi
    Node* createNode(int value) {
        Node* node = new Node;

        node->data = value;
        node->color = RED;
        node->left = TNULL;
        node->right = TNULL;
        node->parent = TNULL;

        return node;
    }

    // 3. Xoay trai
    void leftRotate(Node* x) {
        Node* y = x->right;

        x->right = y->left;

        if (y->left != TNULL)
            y->left->parent = x;

        y->parent = x->parent;

        if (x->parent == TNULL)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;

        y->left = x;
        x->parent = y;
    }

    // 4. Xoay phai
    void rightRotate(Node* x) {
        Node* y = x->left;

        x->left = y->right;

        if (y->right != TNULL)
            y->right->parent = x;

        y->parent = x->parent;

        if (x->parent == TNULL)
            root = y;
        else if (x == x->parent->right)
            x->parent->right = y;
        else
            x->parent->left = y;

        y->right = x;
        x->parent = y;
    }

    // 5. Can bang sau khi Insert
    void fixInsert(Node* k) {
        Node* u;

        while (k->parent->color == RED) {

            if (k->parent == k->parent->parent->right) {
                u = k->parent->parent->left;

                // Truong hop 1: Uncle do
                if (u->color == RED) {
                    u->color = BLACK;
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    k = k->parent->parent;
                }
                else {
                    // Truong hop 2: Tam giac
                    if (k == k->parent->left) {
                        k = k->parent;
                        rightRotate(k);
                    }

                    // Truong hop 3: Duong thang
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    leftRotate(k->parent->parent);
                }
            }
            else {
                u = k->parent->parent->right;

                if (u->color == RED) {
                    u->color = BLACK;
                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    k = k->parent->parent;
                }
                else {
                    if (k == k->parent->right) {
                        k = k->parent;
                        leftRotate(k);
                    }

                    k->parent->color = BLACK;
                    k->parent->parent->color = RED;
                    rightRotate(k->parent->parent);
                }
            }

            if (k == root)
                break;
        }

        root->color = BLACK;
    }

    // 6. INSERT
    void insert(int value) {
        Node* node = createNode(value);

        Node* y = TNULL;
        Node* x = root;

        while (x != TNULL) {
            y = x;

            if (node->data < x->data)
                x = x->left;
            else if (node->data > x->data)
                x = x->right;
            else {
                delete node;
                return;
            }
        }

        node->parent = y;

        if (y == TNULL)
            root = node;
        else if (node->data < y->data)
            y->left = node;
        else
            y->right = node;

        if (node->parent == TNULL) {
            node->color = BLACK;
            return;
        }

        if (node->parent->parent == TNULL)
            return;

        fixInsert(node);
    }

    // 7. SEARCH
    Node* search(int value) {
        Node* current = root;

        while (current != TNULL) {
            if (value == current->data)
                return current;

            if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        return nullptr;
    }

    // 8. Tim node nho nhat
    Node* minimum(Node* node) {
        while (node->left != TNULL)
            node = node->left;

        return node;
    }

    // 9. Thay the node
    void transplant(Node* u, Node* v) {
        if (u->parent == TNULL)
            root = v;
        else if (u == u->parent->left)
            u->parent->left = v;
        else
            u->parent->right = v;

        v->parent = u->parent;
    }

    // 10. Can bang sau khi Delete
    void fixDelete(Node* x) {
        Node* s;

        while (x != root && x->color == BLACK) {

            if (x == x->parent->left) {
                s = x->parent->right;

                if (s->color == RED) {
                    s->color = BLACK;
                    x->parent->color = RED;
                    leftRotate(x->parent);
                    s = x->parent->right;
                }

                if (s->left->color == BLACK &&
                    s->right->color == BLACK) {

                    s->color = RED;
                    x = x->parent;
                }
                else {
                    if (s->right->color == BLACK) {
                        s->left->color = BLACK;
                        s->color = RED;
                        rightRotate(s);
                        s = x->parent->right;
                    }

                    s->color = x->parent->color;
                    x->parent->color = BLACK;
                    s->right->color = BLACK;

                    leftRotate(x->parent);
                    x = root;
                }
            }
            else {
                s = x->parent->left;

                if (s->color == RED) {
                    s->color = BLACK;
                    x->parent->color = RED;
                    rightRotate(x->parent);
                    s = x->parent->left;
                }

                if (s->right->color == BLACK &&
                    s->left->color == BLACK) {

                    s->color = RED;
                    x = x->parent;
                }
                else {
                    if (s->left->color == BLACK) {
                        s->right->color = BLACK;
                        s->color = RED;
                        leftRotate(s);
                        s = x->parent->left;
                    }

                    s->color = x->parent->color;
                    x->parent->color = BLACK;
                    s->left->color = BLACK;

                    rightRotate(x->parent);
                    x = root;
                }
            }
        }

        x->color = BLACK;
    }

    // 11. DELETE
    void deleteNode(int value) {
        Node* z = root;

        while (z != TNULL && z->data != value) {
            if (value < z->data)
                z = z->left;
            else
                z = z->right;
        }

        if (z == TNULL) {
            cout << "Khong tim thay node!\n";
            return;
        }

        Node* y = z;
        Node* x;

        int originalColor = y->color;

        if (z->left == TNULL) {
            x = z->right;
            transplant(z, z->right);
        }
        else if (z->right == TNULL) {
            x = z->left;
            transplant(z, z->left);
        }
        else {
            y = minimum(z->right);
            originalColor = y->color;
            x = y->right;

            if (y->parent == z)
                x->parent = y;
            else {
                transplant(y, y->right);
                y->right = z->right;
                y->right->parent = y;
            }

            transplant(z, y);

            y->left = z->left;
            y->left->parent = y;

            y->color = z->color;
        }

        delete z;

        if (originalColor == BLACK)
            fixDelete(x);
    }

    // 12. Duyet cay Inorder
    void inorder(Node* node) {
        if (node == TNULL)
            return;

        inorder(node->left);

        cout << node->data
             << (node->color == RED ? "(R) " : "(B) ");

        inorder(node->right);
    }

    void display() {
        inorder(root);
        cout << endl;
    }
};

int main() {
    RedBlackTree tree;

    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(15);
    tree.insert(5);
    tree.insert(1);

    cout << "Cay sau khi Insert: ";
    tree.display();

    cout << "Tim kiem 15: ";
    if (tree.search(15) != nullptr)
        cout << "Tim thay!\n";
    else
        cout << "Khong tim thay!\n";

    tree.deleteNode(20);

    cout << "Cay sau khi Delete 20: ";
    tree.display();

    return 0;
}
