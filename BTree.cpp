// Ahmed Mustafa El-Sheikh Talaat - 20230636

#include <iostream>

using namespace std;

template <typename T, int order>
class Node {
public:
    T *keys;
    Node<T, order> **C;
    bool isLeaf;
    int n;

    Node(bool isLeaf = true) {
        this->isLeaf = isLeaf;
        keys = new T[order - 1];
        C = new Node<T, order> *[order];
        n = 0;
    }

    void insert(T key) {
        int i = n - 1;

        if (isLeaf) {
            while (i >= 0 && keys[i] > key) {
                keys[i + 1] = keys[i];
                i--;
            }
            keys[i + 1] = key;
            n++;
        } else {
            while (i >= 0 && keys[i] > key) {
                i--;
            }
            i++;
            if (C[i]->n == order - 1) {
                split(i);
                if (keys[i] < key) {
                    i++;
                }
            }
            C[i]->insert(key);
        }
    }

    void split(int i) {
        Node<T, order> *y = C[i];
        Node<T, order> *z = new Node<T, order>(y->isLeaf);
        z->n = (order - 1) / 2;

        for (int j = 0; j < (order - 1) / 2; j++) {
            z->keys[j] = y->keys[j + (order / 2)];
        }

        if (!y->isLeaf) {
            for (int j = 0; j < order / 2; j++) {
                z->C[j] = y->C[j + (order / 2)];
            }
        }

        y->n = order / 2 - 1;

        for (int j = n; j >= i + 1; j--) {
            C[j + 1] = C[j];
        }

        C[i + 1] = z;

        for (int j = n - 1; j >= i; j--) {
            keys[j + 1] = keys[j];
        }
        keys[i] = y->keys[(order / 2) - 1];
        n++;
    }
};


template <typename T, int order>
class BTree {

private:
    Node<T, order> *root;
    
public:
    BTree();
    ~BTree();

    void Insert(T key) {
        if (root == nullptr) {
            root = new Node<T, order>(true);
            root->keys[0] = key;
            root->n = 1;
        } else {
            if (root->n == order - 1) {
                Node<T, order> *s = new Node<T, order>(false);
                s->C[0] = root;
                s->split(0);
                int i = 0;
                if (s->keys[0] < key) {
                    i++;
                }
                s->C[i]->insert(key);
                root = s;
            } else {
                root->insert(key);
            }
        }
    }

    void Print(Node<T, order>* node = nullptr) {
        for (int i = 0; i < node->n - 1; i++) {
            cout << node->keys[i] << ", ";
        }

        if (node->n > 0) {
            cout << node->keys[node->n - 1] << endl;
        }

        for (int i = 0; i <= node->n; i++) {
            print(node->C[i]);
        }
    }
};

int main()
{
    // Construct a BTree of order 3, which stores int data
    BTree<int,3> t1;

    t1.Insert(1);
    t1.Insert(5);
    t1.Insert(0);
    t1.Insert(4);
    t1.Insert(3);
    t1.Insert(2);

    t1.Print(); // Should output the following on the screen:

    /*
    1,4
      0
      2,3
      5
    */

    // Construct a BTree of order 5, which stores char data
    BTree<char,5> t;

    // Look at the example in our lecture:
    t.Insert('G');
    t.Insert('I');
    t.Insert('B');
    t.Insert('J');
    t.Insert('C');
    t.Insert('A');
    t.Insert('K');
    t.Insert('E');
    t.Insert('D');
    t.Insert('S');
    t.Insert('T');
    t.Insert('R');
    t.Insert('L');
    t.Insert('F');
    t.Insert('H');
    t.Insert('M');
    t.Insert('N');
    t.Insert('P');
    t.Insert('Q');

    t.Print(); // Should output the following on the screen:

    /*
    K
      C,G
        A,B
        D,E,F
        H,I,J
      N,R
        L,M
        P,Q
        S,T
    */

    return 0;
}