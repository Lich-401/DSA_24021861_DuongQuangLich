
#include <iostream>
using namespace std;

struct Node {
    int key[3];
    Node* child[4];

    int n;
    bool leaf;
};

struct Split {
    bool divided;
    int middle;
    Node* right;
};

Node* createNode(int value) {
    Node* p = new Node;

    p->key[0] = value;
    p->n = 1;
    p->leaf = true;

    for (int i = 0; i < 4; i++)
        p->child[i] = nullptr;

    return p;
}

// SEARCH
Node* search(Node* root, int value) {
    if (root == nullptr)
        return nullptr;

    int i = 0;

    while (i < root->n && value > root->key[i])
        i++;

    if (i < root->n && value == root->key[i])
        return root;

    if (root->leaf)
        return nullptr;

    return search(root->child[i], value);
}

// INSERT RECURSIVE
Split insertRec(Node* node, int value) {
    // Truong hop node la
    if (node->leaf) {
        int temp[3];
        int i = 0;

        while (i < node->n && node->key[i] < value) {
            temp[i] = node->key[i];
            i++;
        }

        if (i < node->n && node->key[i] == value)
            return {false, 0, nullptr};

        temp[i] = value;

        for (int j = i; j < node->n; j++)
            temp[j + 1] = node->key[j];

        int total = node->n + 1;

        if (total <= 2) {
            node->n = total;

            for (int j = 0; j < total; j++)
                node->key[j] = temp[j];

            return {false, 0, nullptr};
        }

        // SPLIT NODE
        Node* right = createNode(temp[2]);

        node->key[0] = temp[0];
        node->n = 1;

        return {true, temp[1], right};
    }

    // Tim vi tri can di xuong
    int i = 0;

    while (i < node->n && value > node->key[i])
        i++;

    if (i < node->n && value == node->key[i])
        return {false, 0, nullptr};

    Split result = insertRec(node->child[i], value);

    if (!result.divided)
        return {false, 0, nullptr};

    // Chen khoa giua vao node cha
    int tempKey[3];
    Node* tempChild[4];

    for (int j = 0; j < node->n; j++)
        tempKey[j] = node->key[j];

    for (int j = 0; j <= node->n; j++)
        tempChild[j] = node->child[j];

    for (int j = node->n; j > i; j--)
        tempKey[j] = tempKey[j - 1];

    tempKey[i] = result.middle;

    for (int j = node->n + 1; j > i + 1; j--)
        tempChild[j] = tempChild[j - 1];

    tempChild[i + 1] = result.right;

    int total = node->n + 1;

    if (total <= 2) {
        node->n = total;

        for (int j = 0; j < total; j++)
            node->key[j] = tempKey[j];

        for (int j = 0; j <= total; j++)
            node->child[j] = tempChild[j];

        return {false, 0, nullptr};
    }

    // Node cha bi tran, tiep tuc split
    Node* right = createNode(tempKey[2]);

    right->leaf = false;
    right->child[0] = tempChild[2];
    right->child[1] = tempChild[3];

    node->key[0] = tempKey[0];
    node->n = 1;

    node->child[0] = tempChild[0];
    node->child[1] = tempChild[1];
    node->child[2] = nullptr;

    return {true, tempKey[1], right};
}

// INSERT
void insert(Node*& root, int value) {
    if (root == nullptr) {
        root = createNode(value);
        return;
    }

    Split result = insertRec(root, value);

    if (result.divided) {
        Node* newRoot = createNode(result.middle);

        newRoot->leaf = false;
        newRoot->child[0] = root;
        newRoot->child[1] = result.right;

        root = newRoot;
    }
}

// XOA KHOA VA DICH CAC KHOA
void removeParentKey(Node* p, int pos) {
    int oldN = p->n;

    for (int i = pos; i < oldN - 1; i++)
        p->key[i] = p->key[i + 1];

    for (int i = pos + 1; i < oldN; i++)
        p->child[i] = p->child[i + 1];

    p->child[oldN] = nullptr;
    p->n--;
}

// FIX UNDERFLOW
void fixUnderflow(Node* p, int idx) {
    Node* c = p->child[idx];

    // Muon khoa tu anh em ben trai
    if (idx > 0 && p->child[idx - 1]->n == 2) {
        Node* left = p->child[idx - 1];

        c->key[0] = p->key[idx - 1];
        p->key[idx - 1] = left->key[1];

        if (!c->leaf) {
            c->child[1] = c->child[0];
            c->child[0] = left->child[2];
            left->child[2] = nullptr;
        }

        c->n = 1;
        left->n = 1;
        return;
    }

    // Muon khoa tu anh em ben phai
    if (idx < p->n && p->child[idx + 1]->n == 2) {
        Node* right = p->child[idx + 1];

        c->key[0] = p->key[idx];
        p->key[idx] = right->key[0];

        if (!c->leaf) {
            c->child[1] = right->child[0];

            right->child[0] = right->child[1];
            right->child[1] = right->child[2];
            right->child[2] = nullptr;
        }

        right->key[0] = right->key[1];
        right->n = 1;
        c->n = 1;
        return;
    }

    // Gop voi anh em ben trai
    if (idx > 0) {
        Node* left = p->child[idx - 1];

        left->key[1] = p->key[idx - 1];
        left->n = 2;

        if (!c->leaf)
            left->child[2] = c->child[0];

        delete c;
        removeParentKey(p, idx - 1);
    }
    else {
        // Gop voi anh em ben phai
        Node* right = p->child[1];

        c->key[0] = p->key[0];
        c->key[1] = right->key[0];
        c->n = 2;

        if (!c->leaf) {
            c->child[1] = right->child[0];
            c->child[2] = right->child[1];
        }

        delete right;
        removeParentKey(p, 0);
    }
}

// DELETE RECURSIVE
bool eraseRec(Node* node, int value) {
    int i = 0;

    while (i < node->n && value > node->key[i])
        i++;

    // Tim thay khoa
    if (i < node->n && value == node->key[i]) {

        if (node->leaf) {
            for (int j = i; j < node->n - 1; j++)
                node->key[j] = node->key[j + 1];

            node->n--;
            return true;
        }

        // Tim predecessor
        Node* pred = node->child[i];

        while (!pred->leaf)
            pred = pred->child[pred->n];

        int predecessor = pred->key[pred->n - 1];

        node->key[i] = predecessor;

        bool ok = eraseRec(node->child[i], predecessor);

        if (node->child[i]->n == 0)
            fixUnderflow(node, i);

        return ok;
    }

    if (node->leaf)
        return false;

    bool ok = eraseRec(node->child[i], value);

    if (ok && node->child[i]->n == 0)
        fixUnderflow(node, i);

    return ok;
}

// DELETE
void remove(Node*& root, int value) {
    if (root == nullptr)
        return;

    if (!eraseRec(root, value)) {
        cout << "Khong tim thay khoa!\n";
        return;
    }

    // Root rong thi ha cap cay
    if (root->n == 0) {
        Node* oldRoot = root;

        if (root->leaf)
            root = nullptr;
        else
            root = root->child[0];

        delete oldRoot;
    }
}

// INORDER
void traverse(Node* root) {
    if (root == nullptr)
        return;

    for (int i = 0; i < root->n; i++) {
        if (!root->leaf)
            traverse(root->child[i]);

        cout << root->key[i] << " ";
    }

    if (!root->leaf)
        traverse(root->child[root->n]);
}

// GIAI PHONG BO NHO
void destroy(Node* root) {
    if (root == nullptr)
        return;

    for (int i = 0; i <= root->n; i++)
        destroy(root->child[i]);

    delete root;
}

int main() {
    Node* root = nullptr;

    // INSERT
    insert(root, 10);
    insert(root, 20);
    insert(root, 30);
    insert(root, 15);
    insert(root, 5);
    insert(root, 1);

    cout << "Cay sau Insert: ";
    traverse(root);

    cout << "\n\nSearch 15: ";

    if (search(root, 15) != nullptr)
        cout << "Tim thay!";
    else
        cout << "Khong tim thay!";

    // DELETE
    remove(root, 20);

    cout << "\n\nCay sau Delete 20: ";
    traverse(root);

    cout << endl;

    destroy(root);

    return 0;
}
