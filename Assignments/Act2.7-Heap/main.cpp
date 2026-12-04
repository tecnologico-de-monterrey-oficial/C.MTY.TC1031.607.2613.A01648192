#include <iostream>
#include <vector>
#include <stdexcept>
#include "Heap.h"
#include "MinHeap.h"

using namespace std;

template <typename T>
void heapSort(vector<T>& list, bool ascendente){
    if(ascendente){
        MinHeap<T> auxHeap(list);
        for(int i= 0; i<list.size(); i++){
            list[i]= auxHeap.pop();
        }
    }else{
        Heap<T> auxHeap(list);
        for(int i= 0; i<list.size(); i++){
            list[i]= auxHeap.pop();
        }
    }
}

template <typename T>
void printVec(const vector<T>& list){
    for(int i= 0; i<list.size(); i++){
        cout<<list[i]<<" ";
    }
    cout<<endl;
}

int main(){
    cin.exceptions(ios::failbit | ios::badbit);
    Heap<int> maxHeap;
    MinHeap<int> minHeap;
    int opcion= 0;

    do{
        bool opcionValida= false;
        do{
            try{
                cout<<"\n--- MENU PRIORITY QUEUE ---"<<endl;
                cout<<"1. Insertar valor (push)"<<endl;
                cout<<"2. Eliminar tope (pop)"<<endl;
                cout<<"3. Consultar tope (top)"<<endl;
                cout<<"4. Verificar si esta vacio (empty)"<<endl;
                cout<<"5. Obtener tamano (size)"<<endl;
                cout<<"6. HeapSort (ascendente y descendente)"<<endl;
                cout<<"7. Imprimir heaps"<<endl;
                cout<<"8. Salir\n> ";
                cin>>opcion;
                opcionValida= true;
            }catch(ios_base::failure& ex){
                cout<<"Error. Ingresa un numero valido."<<endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }while(!opcionValida);

        switch(opcion){
            case 1:{
                int cual= 0, dato= 0;
                try{
                    cout<<"1. MaxHeap | 2. MinHeap | 3. Ambos\n> ";
                    cin>>cual;
                    cout<<"Ingresa el entero a insertar: ";
                    cin>>dato;
                    if(cual== 1 || cual== 3){
                        maxHeap.push(dato);
                    }
                    if(cual== 2 || cual== 3){
                        minHeap.push(dato);
                    }
                    if(cual<1 || cual>3){
                        cout<<"Opcion no valida."<<endl;
                    }
                }catch(ios_base::failure& ex){
                    cout<<"Error. Entrada invalida."<<endl;
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
                break;
            }
            case 2:{
                int cual= 0;
                try{
                    cout<<"1. MaxHeap | 2. MinHeap\n> ";
                    cin>>cual;
                    if(cual== 1){
                        cout<<"Eliminado de MaxHeap: "<<maxHeap.pop()<<endl;
                    }else if(cual== 2){
                        cout<<"Eliminado de MinHeap: "<<minHeap.pop()<<endl;
                    }else{
                        cout<<"Opcion no valida."<<endl;
                    }
                }catch(const out_of_range& ex){
                    cout<<ex.what()<<endl;
                }catch(ios_base::failure& ex){
                    cout<<"Error. Entrada invalida."<<endl;
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
                break;
            }
            case 3:{
                int cual= 0;
                try{
                    cout<<"1. MaxHeap | 2. MinHeap\n> ";
                    cin>>cual;
                    if(cual== 1){
                        cout<<"Tope MaxHeap: "<<maxHeap.top()<<endl;
                    }else if(cual== 2){
                        cout<<"Tope MinHeap: "<<minHeap.top()<<endl;
                    }else{
                        cout<<"Opcion no valida."<<endl;
                    }
                }catch(const out_of_range& ex){
                    cout<<ex.what()<<endl;
                }catch(ios_base::failure& ex){
                    cout<<"Error. Entrada invalida."<<endl;
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
                break;
            }
            case 4:{
                cout<<"MaxHeap vacio: "<<(maxHeap.empty() ? "Si" : "No")<<endl;
                cout<<"MinHeap vacio: "<<(minHeap.empty() ? "Si" : "No")<<endl;
                break;
            }
            case 5:{
                cout<<"Tamano MaxHeap: "<<maxHeap.size()<<endl;
                cout<<"Tamano MinHeap: "<<minHeap.size()<<endl;
                break;
            }
            case 6:{
                int modo= 0;
                try{
                    cout<<"1. Lista de ejemplo | 2. Capturar lista\n> ";
                    cin>>modo;
                    vector<int> lista;
                    if(modo== 2){
                        int n= 0, val= 0;
                        cout<<"Cuantos elementos?: ";
                        cin>>n;
                        for(int i= 0; i<n; i++){
                            cout<<"Elemento "<<i+1<<": ";
                            cin>>val;
                            lista.push_back(val);
                        }
                    }else{
                        lista= {15, 7, 3, 9, 12, 5, 2, 11};
                    }

                    vector<int> asc= lista;
                    vector<int> desc= lista;
                    heapSort(asc, true);
                    heapSort(desc, false);

                    cout<<"Original:    ";
                    printVec(lista);
                    cout<<"Ascendente:  ";
                    printVec(asc);
                    cout<<"Descendente: ";
                    printVec(desc);
                }catch(ios_base::failure& ex){
                    cout<<"Error. Entrada invalida."<<endl;
                    cin.clear();
                    cin.ignore(1000, '\n');
                }
                break;
            }
            case 7:{
                cout<<"MaxHeap: ";
                maxHeap.print();
                cout<<"MinHeap: ";
                minHeap.print();
                break;
            }
            case 8:{
                cout<<"Bye bye"<<endl;
                break;
            }
            default:
                cout<<"Opcion no valida."<<endl;
                break;
        }
    }while(opcion != 8);

    return 0;
}