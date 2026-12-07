#include <iostream>
#include <fstream>
#include <cassert>
#include <vector>
#include "HashTable.h"
#include "MinHeap.h"
#include "Graph.h"
#include "Ruta.h"

using namespace std;

int main(){
    cout<<"Pruebas unitarias Parte A"<<endl;

    // 1. Normalizacion de nombres con acentos y espacios
    assert(normalizeCity("Málaga") == "malaga");
    assert(normalizeCity("Östersund") == "ostersund");
    assert(normalizeCity("  Santiago de Compostela ") == "santiago de compostela");

    // 2. HashTable con encadenamiento (m=11, rehash > 0.75)
    HashTable ht;
    assert(ht.getM() == 11);
    vector<string> claves= {"a", "b", "c", "d", "e", "f", "g", "h", "i"};
    for(int i= 0; i<(int)claves.size(); i++){
        ht.insert(claves[i], i);
    }
    assert(ht.getRehashes() == 1);
    assert(ht.getM() == 23);

    int comps= 0;
    assert(ht.search("e", comps) == 4);
    assert(comps >= 1);
    assert(ht.search("inexistente", comps) == -1);

    // 3. MinHeap propio
    MinHeap<int> mh;
    mh.push(30);
    mh.push(10);
    mh.push(20);
    assert(mh.top() == 10);
    assert(mh.pop() == 10);
    assert(mh.pop() == 20);
    assert(mh.pop() == 30);
    assert(mh.empty());

    // 4. Grafo dirigido pequeno hecho a mano (A, B, C, D)
    // A -> B: tren (100 min, 100 km), carro (90 min, 80 km)
    // A -> C: tren (20 min, 40 km), carro (25 min, 50 km)
    // C -> B: tren (20 min, 30 km), carro (40 min, 20 km)
    // B -> D: tren (50 min, 60 km), carro (no existe)
    Graph g;
    int a= g.addVertex("A", "a");
    int b= g.addVertex("B", "b");
    int c= g.addVertex("C", "c");
    int d= g.addVertex("D", "d");

    g.addEdge(a, b, true, 100, 100, true, 90, 80);
    g.addEdge(a, c, true, 20, 40, true, 25, 50);
    g.addEdge(c, b, true, 20, 30, true, 40, 20);
    g.addEdge(b, d, true, 50, 60, false, -1, -1);

    // BFS desde A -> A (0), B (1), C (1), D (2)
    vector<int> levels;
    vector<int> bfsOrder= g.BFS(a, levels);
    assert(bfsOrder.size() == 4);
    assert(bfsOrder[0] == a && levels[a] == 0);
    assert(bfsOrder[1] == b && levels[b] == 1);
    assert(bfsOrder[2] == c && levels[c] == 1);
    assert(bfsOrder[3] == d && levels[d] == 2);

    // DFS desde A -> A, B, D, C
    vector<int> dfsOrder= g.DFS(a);
    assert(dfsOrder.size() == 4);
    assert(dfsOrder[0] == a);
    assert(dfsOrder[1] == b);
    assert(dfsOrder[2] == d);
    assert(dfsOrder[3] == c);

    // Dijkstra en tren de A a B por km: A -> C -> B (40 + 30 = 70 km, 40 min)
    // Como A->B (100) se inserta primero y luego A->C->B (70) relaja B, el pop viejo de B se descarta
    DijkstraResult rTrainKm= g.dijkstra(a, b, true, true);
    assert(rTrainKm.found);
    assert(rTrainKm.totalDist == 70);
    assert(rTrainKm.totalTime == 40);
    assert(rTrainKm.discardedPops == 1);
    assert(rTrainKm.relaxations == 4);
    
    // Dijkstra en carro de A a D: no existe ruta
    DijkstraResult rCarNoRoute= g.dijkstra(a, d, false, true);
    assert(!rCarNoRoute.found);

    // Dijkstra en carro de A a B por distancia (A->C->B = 70 km, 65 min) vs por tiempo (A->C->B = 65 min)
    DijkstraResult rCarKm= g.dijkstra(a, b, false, true);
    assert(rCarKm.found && rCarKm.totalDist == 70 && rCarKm.totalTime == 65);

    cout<<"Todas las pruebas de Parte A pasaron correctamente."<<endl;

    // 5. Experimento B.3 si EuropeCities2026.csv esta disponible
    string csvPath= "EuropeCities2026.csv";
    ifstream testFile(csvPath);
    if(!testFile.is_open()){
        csvPath= "data/EuropeCities2026.csv";
    }else{
        testFile.close();
    }

    ifstream checkCSV(csvPath);
    if(checkCSV.is_open()){
        checkCSV.close();
        vector<Ruta> rutas;
        HashTable polyTable(11, false);
        Graph cityGraph;
        loadCSV(csvPath, rutas, polyTable, cityGraph);

        HashTable firstCharTable(11, true);
        int totalCities= cityGraph.getNumVertices();
        for(int i= 0; i<totalCities; i++){
            firstCharTable.insert(cityGraph.getNormName(i), i);
        }

        long long totalCompsPoly= 0;
        long long totalCompsFirst= 0;
        for(int i= 0; i<totalCities; i++){
            int c1= 0, c2= 0;
            polyTable.search(cityGraph.getNormName(i), c1);
            firstCharTable.search(cityGraph.getNormName(i), c2);
            totalCompsPoly+= c1;
            totalCompsFirst+= c2;
        }

        cout<<"\nExperimento B.3 (Comparacion de funciones hash):"<<endl;
        cout<<"1) Hash polinomial base 31:"<<endl;
        polyTable.printStats();
        cout<<"Comparaciones promedio (busqueda exitosa): "<<(double)totalCompsPoly / totalCities<<endl;

        cout<<"\n2) Hash primer caracter h(k) = k[0] mod m:"<<endl;
        firstCharTable.printStats();
        cout<<"Comparaciones promedio (busqueda exitosa): "<<(double)totalCompsFirst / totalCities<<endl;
    }

    return 0;
}