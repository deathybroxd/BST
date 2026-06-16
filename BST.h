#ifndef BST_H
#define BST_H
#include <iostream>

template <class T>
class BST {
public:
    // default constructor
    BST();

    // destructor
    ~BST();

    // insert a node
    void Insert(T val);

    // search and return a node
    bool Search(T val);

    // remove a node
    bool Remove(T val);

    // in order 
    void InOrder();

    // pre order
    void PreOrder();

    // post order
    void PostOrder();

    // IsEmpty
    bool IsEmpty();

    // size
    int Size();

    void Clear();

private:
    struct Node {
        T m_data;
        Node* m_left;
        Node* m_right;
        
        Node(T data) {
            m_data = data;
            m_left = nullptr;
            m_right = nullptr;
        }
    };
    Node* m_root;
    int m_size;

    // ===== OVERLOADED PRIVATE RECURSIVE HELPERS ===== //
    Node* Insert(Node* node, T val) {
        // base case
        if(node == nullptr) {
            m_size++;
            return new Node(val);
        }

        if(val < node->m_data) {
            node->m_left = Insert(node->m_left, val);
        } else if(val > node->m_data) {
            node->m_right = Insert(node->m_right, val);
        }
        // duplicate node
        return node;
    }

    Node* Remove(Node* node, T val) {
        if(node == nullptr) {
            return nullptr;
        }

        if(node->m_data == val) {
            // 0 child case
            if(node->m_left == nullptr && node->m_right == nullptr) {
                delete node;
                m_size--;
                return nullptr;
            // 1 left child case 
            } else if(node->m_left == nullptr) {
                Node* child = node->m_right;
                m_size--;
                delete node;
                return child;
            // 1 right child case
            } else if (node->m_right == nullptr) {
                Node* child = node->m_left;
                m_size--;
                delete node;
                return child;
            // 2 child case
            } else {
                // find the min of the right subtree
                Node* min = GetMin(node->m_right);
                node->m_data = min->m_data;

                // remove min recursively after copying
                node->m_right = Remove(node->m_right, min->m_data);
                return node;
            }
        }

        if(val < node->m_data) {
            node->m_left = Remove(node->m_left, val);
        } else if (val > node->m_data) {
            node->m_right = Remove(node->m_right, val);
        }
        return node;
    }

    Node* Search(Node* node, T val) {
        if(node == nullptr) {
            return nullptr;
        }

        if(node->m_data == val) {
            return node;
        }

        if(val < node->m_data) {
            return Search(node->m_left, val);
        } else if (val > node->m_data) {
            return Search(node->m_right, val);
        }
        return node;
    }

    Node* GetMin(Node* node) {
        if(node == nullptr) {
            return nullptr;
        }

        if(node->m_left == nullptr) {
            return node;
        }

        node = node->m_left;
        return GetMin(node);
    }

    void InOrder(Node* node) {
        if(node == nullptr) {
            return;
        }
        InOrder(node->m_left);
        std::cout << node->m_data << std::endl;
        InOrder(node->m_right);
    }

    void PreOrder(Node* node) {
        if(node == nullptr) {
            return;
        }
        std::cout << node->m_data << std::endl;
        PreOrder(node->m_left);
        PreOrder(node->m_right);
    }

    void PostOrder(Node* node) {
        if(node == nullptr) {
            return;
        }
        PostOrder(node->m_left);
        PostOrder(node->m_right);
        std::cout << node->m_data << std::endl;
    }

    void DestroyTree(Node* node) {
        if(node == nullptr) {
            return;
        }
        DestroyTree(node->m_left);
        DestroyTree(node->m_right);
        delete node;
    }

};

template <class T>
BST<T>::BST() {
    m_root = nullptr;
    m_size = 0;
}

// destructor
template <class T>
BST<T>::~BST() {
    Clear();
}

template <class T>
void BST<T>::Insert(T val) {
    m_root = Insert(m_root, val);
}

template <class T>
bool BST<T>::Search(T val) {
    return Search(m_root, val) != nullptr;
}

template <class T>
bool BST<T>::Remove(T val) {
    if (Search(m_root, val)) { // verify node exists before deletion
        m_root = Remove(m_root, val);
        return true;
    } else {
        return false;
    }
}

template <class T>
void BST<T>::InOrder() {
    InOrder(m_root);
}

template <class T>
void BST<T>::PreOrder() {
    PreOrder(m_root);
}

template <class T>
void BST<T>::PostOrder() {
    PostOrder(m_root);
}

template <class T>
bool BST<T>::IsEmpty() {
    if(m_root == nullptr) {
        return true;
    } else {
        return false;
    }
}

template <class T>
int BST<T>::Size() {
    return m_size;
}

template <class T>
void BST<T>::Clear() {
    DestroyTree(m_root);
    m_root = nullptr;
    m_size = 0;
}

#endif