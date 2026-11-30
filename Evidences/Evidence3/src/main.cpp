#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <chrono>
#include <cmath>
#include "Registros.h"
#include "Heap.h"
#include "BST.h"

using namespace std;

struct IPCount{
    IPv4 ip;
    int count;
};

//mayor conteo primero
//en empate, menor ip numerica primero
struct TopIPCompare{
    bool operator()(const IPCount& parent, const IPCount& child) const{
        if(parent.count != child.count){
            return parent.count < child.count;
        }
        return parent.ip > child.ip;
    }
};

int askPrediction(){
    int pred= 0;
    bool opcionValida= false;
    do{
        try{
            cout<<"\nPrediccion: Si el archivo tuviera el doble de registros, como crecerian las comparaciones?"<<endl;
            cout<<"1. Aproximadamente igual"<<endl;
            cout<<"2. Aproximadamente el doble"<<endl;
            cout<<"3. Aproximadamente un poco mas del doble"<<endl;
            cout<<"4. Aproximadamente cuatro veces"<<endl;
            cout<<"> ";
            cin>>pred;
            if(pred >= 1 && pred <= 4){
                opcionValida= true;
            }else{
                cout<<"Elige una opcion del 1 al 4."<<endl;
            }
        }catch(ios_base::failure& ex){
            cout<<"Error, ingresa un numero del 1 al 4."<<endl;
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }while(!opcionValida);
    cin.ignore(1000, '\n');
    return pred;
}

void evaluatePrediction(int pred){
    if(pred == 3){
        cout<<"Prediccion: COINCIDIO. Heap Sort es O(n log n), por lo que al duplicar n las comparaciones crecen un poco mas del doble."<<endl;
    }else{
        cout<<"Prediccion: NO COINCIDIO. Heap Sort es O(n log n), por lo que al duplicar n las comparaciones crecen un poco mas del doble (opcion 3)."<<endl;
    }
}

void saveOutput(const string& filename, const vector<Registro>& records){
    ofstream file(filename);
    if(!file.is_open()){
        cout<<"No se pudo crear "<<filename<<endl;
        return;
    }
    for(size_t i= 0; i < records.size(); i++){
        file<<records[i]<<"\n";
    }
    file.close();
    cout<<"Archivo generado: "<<filename<<endl;
}

template <typename Compare>
void ordenarConHeap(const vector<Registro>& records, const string& outputFile, const string& titulo){
    if(records.empty()){
        cout<<"No hay registros validos para ordenar."<<endl;
        return;
    }

    int pred= askPrediction();
    vector<Registro> sorted= records;
    int heapHeight= 0;

    auto start= chrono::high_resolution_clock::now();
    long long comparisons= heapSort(sorted, Compare(), &heapHeight);
    auto end= chrono::high_resolution_clock::now();
    auto durationUs= chrono::duration_cast<chrono::microseconds>(end - start).count();

    cout<<"\nResultados ("<<titulo<<"):"<<endl;
    cout<<"Tiempo de ejecucion: "<<(durationUs / 1000.0)<<" ms ("<<durationUs<<" us)"<<endl;
    cout<<"Comparaciones: "<<comparisons<<endl;
    cout<<"Altura del heap: "<<heapHeight<<endl;
    evaluatePrediction(pred);

    saveOutput(outputFile, sorted);
}

void top10IPs(const BST<IPv4>& bst){
    if(bst.size() == 0){
        cout<<"El BST esta vacio."<<endl;
        return;
    }

    vector<pair<IPv4, int>> ipList;
    bst.getInOrder(ipList);

    Heap<IPCount, TopIPCompare> maxHeap;
    for(size_t i= 0; i < ipList.size(); i++){
        maxHeap.push({ipList[i].first, ipList[i].second});
    }

    cout<<"\nTop 10 IPs con mas incidentes:"<<endl;
    int limit= (maxHeap.size() < 10) ? maxHeap.size() : 10;
    int tenthCount= -1;

    for(int rank= 1; rank <= limit; rank++){
        IPCount current= maxHeap.top();
        maxHeap.pop();
        cout<<rank<<". "<<current.ip.text<<" - "<<current.count<<" registros"<<endl;
        if(rank == 10) tenthCount= current.count;
    }

    if(limit == 10){
        int extraTies= 0;
        while(!maxHeap.empty() && maxHeap.top().count == tenthCount){
            extraTies++;
            maxHeap.pop();
        }
        if(extraTies > 0){
            cout<<"Hay "<<extraTies<<" IP(s) mas con "<<tenthCount<<" registros fuera del top 10."<<endl;
        }
    }
}

void buscarIP(const BST<IPv4>& bst){
    string ipInput;
    IPv4 targetIP;

    while(true){
        cout<<"\nIngresa la IP a buscar: ";
        getline(cin, ipInput);
        ipInput= trimStr(ipInput);
        if(parseIPv4(ipInput, targetIP)) break;
        cout<<"IP invalida. Usa 4 octetos entre 0 y 255 (ej. 10.14.14.131)."<<endl;
    }

    pair<int, int> res= bst.search(targetIP);
    int n= bst.size();
    int actualHeight= bst.height();
    int idealLog2= (n > 0) ? static_cast<int>(ceil(log2(static_cast<double>(n)))) : 0;

    if(res.first > 0){
        cout<<"IP "<<targetIP.text<<": "<<res.first<<" aparicion(es)."<<endl;
    }else{
        cout<<"No hay registros para la IP "<<targetIP.text<<"."<<endl;
    }
    cout<<"Comparaciones: "<<res.second<<endl;
    cout<<"Altura actual del BST: "<<actualHeight<<" (techo log2(n) = "<<idealLog2<<", n = "<<n<<")"<<endl;
}

int main(){
    cin.exceptions(ios::failbit | ios::badbit);

    vector<Registro> validRecords;
    vector<InvalidRecord> invalidRecords;
    int totalRead= 0;

    vector<string> paths= {"data/log607-3.json", "../data/log607-3.json", "data/log608-3.json"};
    bool loaded= false;
    string usedPath= "";

    for(const string& p : paths){
        if(loadLogsFromJson(p, validRecords, invalidRecords, totalRead)){
            loaded= true;
            usedPath= p;
            break;
        }
    }

    while(!loaded){
        cout<<"No se encontro el archivo JSON. Ingresa la ruta: ";
        string customPath;
        getline(cin, customPath);
        customPath= trimStr(customPath);
        if(loadLogsFromJson(customPath, validRecords, invalidRecords, totalRead)){
            loaded= true;
            usedPath= customPath;
        }else{
            cout<<"No se pudo abrir o leer "<<customPath<<endl;
        }
    }

    cout<<"Archivo: "<<usedPath<<endl;
    cout<<"Registros leidos: "<<totalRead<<endl;
    cout<<"Registros validos: "<<validRecords.size()<<endl;
    cout<<"Registros invalidos: "<<invalidRecords.size()<<endl;

    if(!invalidRecords.empty()){
        cout<<"\nRegistros invalidos:"<<endl;
        for(size_t i= 0; i < invalidRecords.size(); i++){
            cout<<"Pos "<<invalidRecords[i].position<<": "<<invalidRecords[i].reason<<endl;
        }
    }

    //construir bst una sola vez
    BST<IPv4> ipBST;
    for(size_t i= 0; i < validRecords.size(); i++){
        ipBST.insert(validRecords[i].ip);
    }

    int opcion= 0;
    do{
        bool opcionValida= false;
        do{
            try{
                cout<<"\n1. Ordenar de mayor a menor (MaxHeap)"<<endl;
                cout<<"2. Ordenar de menor a mayor (MinHeap)"<<endl;
                cout<<"3. Top 10 de IPs con mas registros"<<endl;
                cout<<"4. Busqueda por IP con BST"<<endl;
                cout<<"5. Salir"<<endl;
                cout<<"> ";
                cin>>opcion;
                if(opcion >= 1 && opcion <= 5){
                    opcionValida= true;
                }else{
                    cout<<"Selecciona una opcion del 1 al 5."<<endl;
                }
            }catch(ios_base::failure& ex){
                cout<<"Error, selecciona un valor valido."<<endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }while(!opcionValida);
        cin.ignore(1000, '\n');

        switch(opcion){
            case 1:
                ordenarConHeap<less<Registro>>(validRecords, "output608-1.out", "MaxHeap - Mayor a menor");
                break;
            case 2:
                ordenarConHeap<greater<Registro>>(validRecords, "output608-2.out", "MinHeap - Menor a mayor");
                break;
            case 3:
                top10IPs(ipBST);
                break;
            case 4:
                buscarIP(ipBST);
                break;
            case 5:
                cout<<"Bye bye"<<endl;
                break;
        }
    }while(opcion != 5);

    return 0;
}