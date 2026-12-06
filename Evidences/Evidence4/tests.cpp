#include <iostream>
#include <cassert>
#include <vector>
#include "HashTable.h"
#include "MinHeap.h"
#include "Graph.h"
#include "Ruta.h"

using namespace std;

int main(){
    cout<<"Pruebas unitarias Parte A"<<endl;

    // 1. Prueba de normalizacion
    assert(normalizeCity("Málaga") == "malaga");
    assert(normalizeCity("Östersund") == "ostersund");
    assert(normalizeCity("  Santiago de Compostela ") == "santiago de compostela");

    // 2. Prueba de HashTable (m=11, rehash > 0.75)
    HashTable ht;
    assert(ht.getM() == 11);
    vector<string> ciudades= {"a", "b", "c", "d", "e", "f", "g", "h", "i"};
    for(int i= 0; i<(int)ciudades.size(); i++){
        ht.insert(ciudades[i], i);
    }
    // Con 9 elementos: 9/11 = 0.818 > 0.75 -> rehash a primer primo >= 22 (23)
    assert(ht.getRehashes() == 1);
    assert(ht.getM() == 23);

    int comps= 0;
    assert(ht.search("e", comps) == 4);
    assert(comps >= 1);
    assert(ht.search("inexistente", comps) == -1);

    // 3. Prueba de MinHeap
    MinHeap<int> mh;
    mh.push(30);
    mh.push(10);
    mh.push(20);
    assert(mh.top() == 10);
    assert(mh.pop() == 10);
    assert(mh.pop() == 20);
    assert(mh.pop() == 30);
    assert(mh.empty());

    // 4. Prueba de Grafo dirigido pequeño hecho a mano (A, B, C, D)
    // A -> B: tren (60 min, 100 km), carro (90 min, 80 km)
    // A -> C: tren (30 min, 40 km), carro (25 min, 50 km)
    // C -> B: tren (20 min, 30 km), carro (40 min, 20 km)
    // B -> D: tren (50 min, 60 km), carro (no existe)
    Graph g;
    int a= g.addVertex("A", "a");
    int b= g.addVertex("B", "b");
    int c= g.addVertex("C", "c");
    int d= g.addVertex("D", "d");

    g.addEdge(a, b, true, 60, 100, true, 90, 80);
    g.addEdge(a, c, true, 30, 40, true, 25, 50);
    g.addEdge(c, b, true, 20, 30, true, 40, 20);
    g.addEdge(b, d, true, 50, 60, false, -1, -1);

    // BFS desde A -> A, B, C, D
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

    // Dijkstra en tren de A a B por km: A -> C -> B (40 + 30 = 70 km, 50 min)
    DijkstraResult rTrainKm= g.dijkstra(a, b, true, true);
    assert(rTrainKm.found);
    assert(rTrainKm.totalDist == 70);
    assert(rTrainKm.totalTime == 50);

    // Dijkstra en carro de A a D: no existe ruta
    DijkstraResult rCarNoRoute= g.dijkstra(a, d, false, true);
    assert(!rCarNoRoute.found);

    // Dijkstra en carro de A a B por km (A->C->B = 70 km, 65 min) vs por tiempo (A->C->B = 65 min)
    DijkstraResult rCarKm= g.dijkstra(a, b, false, true);
    assert(rCarKm.found && rCarKm.totalDist == 70 && rCarKm.totalTime == 65);

    cout<<"Todas las pruebas pasaron correctamente."<<endl;
    return 0;
}