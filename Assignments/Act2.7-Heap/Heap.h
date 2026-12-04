#ifndef HEAP_H
#define HEAP_H
#include <vector>
#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T>
class Heap{
    private:
        vector<T> heap;
        void swap(int a, int b);
        void shiftDown(int aux);
    public:
        Heap(){}
        Heap(vector<T> list);
        void push(T data);
        T pop();
        T top();
        bool empty();
        int size();
        void print();
        void printTree(int index= 0, int space= 0);
};

template <typename T>
void Heap<T>::shiftDown(int aux){
    int n= heap.size();
    int lastParent= n/2-1;
    while(aux<=lastParent){
        int first= aux*2+1;
        int elder;
        if(first== n-1){
            elder= first;
        }else{
            int second= aux*2+2;
            elder= (heap[first]>heap[second]) ? first : second;
        }
        if(heap[elder]>heap[aux]){
            swap(aux, elder);
            aux= elder;
        }else{
            aux= lastParent+1;
        }
    }
}

template <typename T>
Heap<T>::Heap(vector<T> list){
    heap= list;
    int n= heap.size();
    int lastParent= n/2-1;
    int parent= lastParent;
    while(parent>=0){
        shiftDown(parent);
        parent--;
    }
}

template <typename T>
void Heap<T>::swap(int a, int b){
    T temp= heap[a];
    heap[a]= heap[b];
    heap[b]= temp;
}

template <typename T>
void Heap<T>::push(T data){
    heap.push_back(data);
    int index= heap.size()-1;
    int father= (index-1)/2;
    while(index>0 && father>=0){
        if(heap[index]>heap[father]){
            swap(index, father);
            index= father;
            father= (index-1)/2;
        }else{
            return;
        }
    }
}

template <typename T>
T Heap<T>::pop(){
    if(!empty()){
        T data= heap[0];
        heap[0]= heap[heap.size()-1];
        heap.pop_back();
        shiftDown(0);
        return data;
    }
    throw out_of_range("El MaxHeap esta vacio.");
}

template <typename T>
T Heap<T>::top(){
    if(!empty()){
        return heap[0];
    }
    throw out_of_range("El MaxHeap esta vacio.");
}

template <typename T>
bool Heap<T>::empty(){
    return heap.empty();
}

template <typename T>
int Heap<T>::size(){
    return heap.size();
}

template <typename T>
void Heap<T>::print(){
    for(int i= 0; i<heap.size(); i++){
        cout<<heap[i]<<" ";
    }
    cout<<endl;
}

template <typename T>
void Heap<T>::printTree(int index, int space){
    if(index>=heap.size()){
        return;
    }
    space+= 5;
    printTree(2*index+2, space);
    cout<<endl;
    for(int i= 5; i<space; i++){
        cout<<" ";
    }
    cout<<heap[index]<<"\n";
    printTree(2*index+1, space);
}

#endif