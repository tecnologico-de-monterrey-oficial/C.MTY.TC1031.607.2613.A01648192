#include <iostream>
#include <vector>
#include <cassert>
#include "Heap.h"
#include "BST.h"
#include "Registros.h"

using namespace std;

int main(){
    cout<<"Pruebas Parte A"<<endl;

    //heap vacio
    Heap<int> emptyHeap;
    assert(emptyHeap.empty());
    assert(emptyHeap.size() == 0);
    assert(emptyHeap.height() == 0);
    bool threwEmpty= false;
    try{
        emptyHeap.pop();
    }catch(const out_of_range&){
        threwEmpty= true;
    }
    assert(threwEmpty);
    cout<<"[OK] Heap vacio"<<endl;

    //1 elemento y duplicados en MaxHeap y MinHeap
    Heap<int, less<int>> maxH;
    maxH.push(42);
    assert(maxH.size() == 1 && maxH.height() == 1 && maxH.top() == 42);
    maxH.push(42);
    maxH.push(10);
    maxH.push(99);
    assert(maxH.top() == 99);
    maxH.pop();
    assert(maxH.top() == 42);
    cout<<"[OK] MaxHeap con 1 elemento y duplicados"<<endl;

    Heap<int, greater<int>> minH;
    minH.push(42);
    minH.push(10);
    minH.push(99);
    minH.push(10);
    assert(minH.top() == 10);
    minH.pop();
    assert(minH.top() == 10);
    minH.pop();
    assert(minH.top() == 42);
    cout<<"[OK] MinHeap con duplicados"<<endl;

    //heapSort ascendente, descendente, vacio y 1 elemento
    vector<int> vEmpty;
    heapSort(vEmpty);
    assert(vEmpty.empty());

    vector<int> vOne= {7};
    heapSort(vOne);
    assert(vOne.size() == 1 && vOne[0] == 7);

    vector<int> nums= {30, 50, 20, 90, 40, 80, 70, 50};
    long long compsAsc= heapSort(nums, greater<int>());
    vector<int> expectedAsc= {20, 30, 40, 50, 50, 70, 80, 90};
    assert(nums == expectedAsc && compsAsc > 0);

    long long compsDesc= heapSort(nums, less<int>());
    vector<int> expectedDesc= {90, 80, 70, 50, 50, 40, 30, 20};
    assert(nums == expectedDesc && compsDesc > 0);
    cout<<"[OK] HeapSort ascendente y descendente"<<endl;

    //comparacion numerica de IPs (no como texto)
    IPv4 ip1, ip2;
    assert(parseIPv4("10.14.9.200", ip1));
    assert(parseIPv4("10.14.100.3", ip2));
    assert(ip1 < ip2);
    cout<<"[OK] IPv4 numerica: 10.14.9.200 < 10.14.100.3"<<endl;

    //bst vacio, duplicados, busqueda y altura degenerada
    BST<IPv4> bst;
    assert(bst.size() == 0 && bst.height() == 0);
    auto resEmpty= bst.search(ip1);
    assert(resEmpty.first == 0 && resEmpty.second == 0);

    bst.insert(ip2);
    bst.insert(ip1);
    bst.insert(ip1);
    bst.insert(ip1);
    assert(bst.size() == 2 && bst.height() == 2);

    auto resFound= bst.search(ip1);
    assert(resFound.first == 3 && resFound.second > 0);
    cout<<"[OK] BST conteo duplicados y busqueda"<<endl;

    //altura bst ordenado vs balanceado
    BST<int> bstSorted;
    BST<int> bstBalanced;
    vector<int> orderedVals= {1, 2, 3, 4, 5, 6, 7};
    vector<int> balancedVals= {4, 2, 6, 1, 3, 5, 7};
    for(int x : orderedVals) bstSorted.insert(x);
    for(int x : balancedVals) bstBalanced.insert(x);
    assert(bstSorted.height() == 7);
    assert(bstBalanced.height() == 3);
    cout<<"[OK] Altura BST (n=7): ordenado="<<bstSorted.height()<<" vs balanceado="<<bstBalanced.height()<<endl;

    cout<<"Todas las pruebas pasaron."<<endl;
    return 0;
}