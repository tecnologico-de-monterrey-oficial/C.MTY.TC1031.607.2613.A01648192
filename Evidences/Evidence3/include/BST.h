#ifndef BST_H
#define BST_H

#include "NodeT.h"
#include <iostream>
#include <vector>
#include <utility>

using namespace std;

template <typename T>
class BST{
private:
    NodeT<T>* root;
    int nodeCount;

    void clear(NodeT<T>* node);
    int heightRec(NodeT<T>* node) const;
    void inOrderRec(NodeT<T>* node) const;
    void collectInOrderRec(NodeT<T>* node, vector<pair<T, int>>& out) const;

public:
    BST() : root(nullptr), nodeCount(0) {}
    ~BST();

    void insert(const T& key);
    pair<int, int> search(const T& key) const; // apariciones, comparaciones
    int size() const;
    int height() const;
    void inOrder() const;
    void getInOrder(vector<pair<T, int>>& out) const;
};

template <typename T>
BST<T>::~BST(){
    clear(root);
}

template <typename T>
void BST<T>::clear(NodeT<T>* node){
    if(node != nullptr){
        clear(node->left);
        clear(node->right);
        delete node;
    }
}

//insertar ip o incrementar contador si ya existe
template <typename T>
void BST<T>::insert(const T& key){
    if(root == nullptr){
        root= new NodeT<T>(key);
        nodeCount++;
        return;
    }

    NodeT<T>* aux= root;
    NodeT<T>* father= root;
    while(aux != nullptr){
        if(key == aux->data){
            aux->count++;
            return;
        }
        father= aux;
        if(key < aux->data){
            aux= aux->left;
        }else{
            aux= aux->right;
        }
    }

    if(key < father->data){
        father->left= new NodeT<T>(key);
    }else{
        father->right= new NodeT<T>(key);
    }
    nodeCount++;
}

//regresa {conteo, comparaciones}
template <typename T>
pair<int, int> BST<T>::search(const T& key) const{
    int comparisons= 0;
    NodeT<T>* aux= root;
    while(aux != nullptr){
        comparisons++;
        if(key == aux->data){
            return {aux->count, comparisons};
        }
        comparisons++;
        if(key < aux->data){
            aux= aux->left;
        }else{
            aux= aux->right;
        }
    }
    return {0, comparisons};
}

template <typename T>
int BST<T>::size() const{
    return nodeCount;
}

template <typename T>
int BST<T>::heightRec(NodeT<T>* node) const{
    if(node == nullptr) return 0;
    int leftH= heightRec(node->left);
    int rightH= heightRec(node->right);
    return 1 + (leftH > rightH ? leftH : rightH);
}

template <typename T>
int BST<T>::height() const{
    return heightRec(root);
}

template <typename T>
void BST<T>::inOrderRec(NodeT<T>* node) const{
    if(node != nullptr){
        inOrderRec(node->left);
        cout<<node->data<<" ("<<node->count<<") ";
        inOrderRec(node->right);
    }
}

template <typename T>
void BST<T>::inOrder() const{
    inOrderRec(root);
    cout<<endl;
}

template <typename T>
void BST<T>::collectInOrderRec(NodeT<T>* node, vector<pair<T, int>>& out) const{
    if(node != nullptr){
        collectInOrderRec(node->left, out);
        out.push_back({node->data, node->count});
        collectInOrderRec(node->right, out);
    }
}

template <typename T>
void BST<T>::getInOrder(vector<pair<T, int>>& out) const{
    out.clear();
    collectInOrderRec(root, out);
}

#endif