#ifndef HEAP_H
#define HEAP_H

#include <vector>
#include <functional>
#include <stdexcept>
#include <utility>

using namespace std;

//less<T> = MaxHeap, greater<T> = MinHeap
template <typename T, typename Compare = less<T>>
class Heap{
private:
    vector<T> data;
    Compare comp;
    long long comparisons;

    void siftUp(int index);
    void siftDown(int index);

public:
    Heap() : comparisons(0) {}
    Heap(const vector<T>& list);

    void push(const T& item);
    void pop();
    const T& top() const;
    int size() const;
    bool empty() const;
    int height() const;

    long long getComparisons() const;
    void resetComparisons();
};

//subir
template <typename T, typename Compare>
void Heap<T, Compare>::siftUp(int index){
    while(index > 0){
        int parent= (index - 1) / 2;
        comparisons++;
        if(comp(data[parent], data[index])){
            swap(data[parent], data[index]);
            index= parent;
        }else{
            break;
        }
    }
}

//bajar
template <typename T, typename Compare>
void Heap<T, Compare>::siftDown(int index){
    int n= static_cast<int>(data.size());
    int lastParent= n / 2 - 1;
    while(index <= lastParent){
        int first= index * 2 + 1;
        int second= index * 2 + 2;
        int elder= first;

        if(second < n){
            comparisons++;
            if(comp(data[first], data[second])){
                elder= second;
            }
        }

        comparisons++;
        if(comp(data[index], data[elder])){
            swap(data[index], data[elder]);
            index= elder;
        }else{
            break;
        }
    }
}

template <typename T, typename Compare>
Heap<T, Compare>::Heap(const vector<T>& list) : data(list), comparisons(0){
    int n= static_cast<int>(data.size());
    int lastParent= n / 2 - 1;
    for(int parent= lastParent; parent >= 0; parent--){
        siftDown(parent);
    }
}

template <typename T, typename Compare>
void Heap<T, Compare>::push(const T& item){
    data.push_back(item);
    siftUp(static_cast<int>(data.size()) - 1);
}

template <typename T, typename Compare>
void Heap<T, Compare>::pop(){
    if(data.empty()){
        throw out_of_range("El Heap esta vacio");
    }
    data[0]= data.back();
    data.pop_back();
    if(!data.empty()){
        siftDown(0);
    }
}

template <typename T, typename Compare>
const T& Heap<T, Compare>::top() const{
    if(data.empty()){
        throw out_of_range("El Heap esta vacio");
    }
    return data[0];
}

template <typename T, typename Compare>
int Heap<T, Compare>::size() const{
    return static_cast<int>(data.size());
}

template <typename T, typename Compare>
bool Heap<T, Compare>::empty() const{
    return data.empty();
}

template <typename T, typename Compare>
int Heap<T, Compare>::height() const{
    int h= 0;
    int count= static_cast<int>(data.size());
    while(count > 0){
        h++;
        count/= 2;
    }
    return h;
}

template <typename T, typename Compare>
long long Heap<T, Compare>::getComparisons() const{
    return comparisons;
}

template <typename T, typename Compare>
void Heap<T, Compare>::resetComparisons(){
    comparisons= 0;
}

//heap sort usando clase heap
template <typename T, typename Compare = greater<T>>
long long heapSort(vector<T>& list, Compare = Compare()){
    Heap<T, Compare> heap;
    for(size_t i= 0; i < list.size(); i++){
        heap.push(list[i]);
    }
    for(size_t i= 0; i < list.size(); i++){
        list[i]= heap.top();
        heap.pop();
    }
    return heap.getComparisons();
}

#endif