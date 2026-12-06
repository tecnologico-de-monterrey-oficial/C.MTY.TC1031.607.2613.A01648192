#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <stdexcept>
#include "HashTable.h"
#include "Graph.h"
#include "Sorts.h"
#include "Ruta.h"

using namespace std;

int pedirCiudadValida(const string& mensaje, const HashTable& cityTable){
    while(true){
        cout<<mensaje;
        string input;
        getline(cin, input);
        string norm= normalizeCity(input);
        if(norm.empty()){
            cout<<"Entrada vacia. Intenta de nuevo."<<endl;
            continue;
        }
        int idx= cityTable.search(norm);
        if(idx == -1){
            cout<<"La ciudad '"<<trimString(input)<<"' no existe en el grafo. Intenta de nuevo."<<endl;
        }else{
            return idx;
        }
    }
}

void imprimirDetalleDijkstra(const string& titulo, const string& medio, const string& orig,
                             const string& dest, const DijkstraResult& res, const Graph& graph){
    cout<<"\n"<<titulo<<":"<<endl;
    if(!res.found){
        cout<<"No hay ruta en "<<medio<<" de "<<orig<<" a "<<dest<<endl;
        return;
    }
    cout<<"Ruta: ";
    for(int i= 0; i<(int)res.path.size(); i++){
        cout<<graph.getCityName(res.path[i]);
        if(i < (int)res.path.size() - 1){
            cout<<" -> ";
        }
    }
    cout<<endl;
    cout<<"Distancia total: "<<res.totalDist<<" km"<<endl;
    cout<<"Tiempo total: "<<formatMinutes(res.totalTime)<<endl;
    cout<<"Numero de tramos: "<<(int)res.path.size() - 1<<endl;
    cout<<"Contadores Dijkstra -> push: "<<res.pushes
        <<", pop: "<<res.pops
        <<", pop descartados: "<<res.discardedPops
        <<", relajaciones: "<<res.relaxations<<endl;
}

int main(){
    cin.exceptions(ios::failbit | ios::badbit); // siempre se me olvida esto

    vector<Ruta> rutas;
    HashTable cityTable;
    Graph graph;

    string csvFile= "EuropeCities2026.csv";
    ifstream testOpen(csvFile);
    if(!testOpen.is_open()){
        csvFile= "data/EuropeCities2026.csv";
    }else{
        testOpen.close();
    }
    loadCSV(csvFile, rutas, cityTable, graph);

    int opcion= 0;
    do{
        bool opcionValida= false;
        do{
            try{
                cout<<"\n1. Ciudades en orden alfabetico"<<endl;
                cout<<"2. Lista de adyacencias"<<endl;
                cout<<"3. Recorridos del grafo (BFS y DFS)"<<endl;
                cout<<"4. Rutas entre dos ciudades"<<endl;
                cout<<"5. Experimento funcion hash (B.3)"<<endl;
                cout<<"6. Salir\n> ";
                cin>>opcion;
                cin.ignore(1000, '\n');
                opcionValida= true;
            }catch(ios_base::failure& ex){
                cout<<"Error. Introduce un numero valido."<<endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }while(!opcionValida);

        switch(opcion){
            case 1:{
                int n= graph.getNumVertices();
                if(n == 0){
                    cout<<"No hay ciudades cargadas."<<endl;
                    break;
                }

                string predPos, predBytes;
                cout<<"Prediccion - En que posicion aproximada quedaran Malaga y Ostersund?: ";
                getline(cin, predPos);
                cout<<"Prediccion - Que pasaria si compararas los string directamente sin normalizar?: ";
                getline(cin, predBytes);

                vector<int> sortedIndices(n);
                for(int i= 0; i<n; i++){
                    sortedIndices[i]= i;
                }

                long long comps= 0;
                mergeSortCities(sortedIndices, graph, comps);

                ofstream outFile("output602-1.out");
                int posMalaga= -1;
                int posOstersund= -1;
                for(int i= 0; i<n; i++){
                    int idx= sortedIndices[i];
                    outFile<<graph.getCityName(idx)<<endl;
                    if(graph.getNormName(idx) == "malaga") posMalaga= i + 1;
                    if(graph.getNormName(idx) == "ostersund") posOstersund= i + 1;
                }
                outFile.close();

                cout<<"\nAlgoritmo usado: Merge Sort"<<endl;
                cout<<"Numero de ciudades: "<<n<<endl;
                cout<<"Comparaciones realizadas: "<<comps<<endl;
                if(posMalaga != -1) cout<<"Posicion de Malaga: "<<posMalaga<<" de "<<n<<endl;
                if(posOstersund != -1) cout<<"Posicion de Ostersund: "<<posOstersund<<" de "<<n<<endl;
                cout<<"Archivo generado: output602-1.out"<<endl;
                break;
            }
            case 2:{
                int n= graph.getNumVertices();
                if(n == 0){
                    cout<<"No hay ciudades cargadas."<<endl;
                    break;
                }

                vector<int> sortedCities(n);
                for(int i= 0; i<n; i++){
                    sortedCities[i]= i;
                }
                long long comps= 0;
                mergeSortCities(sortedCities, graph, comps);

                ofstream outFile("output602-2.out");
                for(int i= 0; i<n; i++){
                    int u= sortedCities[i];
                    const vector<Edge>& edges= graph.getNeighbors(u);

                    vector<int> edgeIndices(edges.size());
                    for(int j= 0; j<(int)edges.size(); j++){
                        edgeIndices[j]= j;
                    }
                    for(int j= 1; j<(int)edgeIndices.size(); j++){
                        int key= edgeIndices[j];
                        int k= j - 1;
                        while(k >= 0 && cityLessThan(edges[key].dest, edges[edgeIndices[k]].dest, graph)){
                            edgeIndices[k + 1]= edgeIndices[k];
                            k--;
                        }
                        edgeIndices[k + 1]= key;
                    }

                    string line= graph.getCityName(u) + " -> ";
                    if(edgeIndices.empty()){
                        line+= "-";
                    }else{
                        for(int j= 0; j<(int)edgeIndices.size(); j++){
                            const Edge& e= edges[edgeIndices[j]];
                            line+= graph.getCityName(e.dest) + " (tren ";
                            if(e.hasTrain){
                                line+= formatMinutes(e.trainTime) + " " + to_string(e.trainDist) + " km";
                            }else{
                                line+= "-";
                            }
                            line+= " | carro ";
                            if(e.hasCar){
                                line+= formatMinutes(e.carTime) + " " + to_string(e.carDist) + " km";
                            }else{
                                line+= "-";
                            }
                            line+= ")";
                            if(j < (int)edgeIndices.size() - 1){
                                line+= ", ";
                            }
                        }
                    }

                    cout<<line<<endl;
                    outFile<<line<<endl;
                }
                outFile.close();

                cout<<"\nArchivo generado: output602-2.out"<<endl;
                cout<<"\nEstadisticas de la tabla hash:"<<endl;
                cityTable.printStats();
                break;
            }
            case 3:{
                int n= graph.getNumVertices();
                if(n == 0){
                    cout<<"No hay ciudades cargadas."<<endl;
                    break;
                }

                int startIdx= pedirCiudadValida("Ciudad de inicio: ", cityTable);

                vector<int> levels;
                vector<int> bfsOrder= graph.BFS(startIdx, levels);
                vector<int> dfsOrder= graph.DFS(startIdx);

                vector<bool> visitedBFS(n, false);
                cout<<"\nRecorrido BFS desde "<<graph.getCityName(startIdx)<<":"<<endl;
                ofstream outBFS("output602-3.out");
                for(int i= 0; i<(int)bfsOrder.size(); i++){
                    int idx= bfsOrder[i];
                    visitedBFS[idx]= true;
                    cout<<i + 1<<". "<<graph.getCityName(idx)<<" (nivel "<<levels[idx]<<")"<<endl;
                    outBFS<<graph.getCityName(idx)<<endl;
                }

                vector<int> unreachBFS;
                for(int i= 0; i<n; i++){
                    if(!visitedBFS[i]) unreachBFS.push_back(i);
                }
                long long comps= 0;
                mergeSortCities(unreachBFS, graph, comps);

                outBFS<<"No alcanzables: ";
                if(unreachBFS.empty()){
                    outBFS<<"-";
                }else{
                    for(int i= 0; i<(int)unreachBFS.size(); i++){
                        outBFS<<graph.getCityName(unreachBFS[i]);
                        if(i < (int)unreachBFS.size() - 1) outBFS<<", ";
                    }
                }
                outBFS<<endl;
                outBFS.close();

                vector<bool> visitedDFS(n, false);
                cout<<"\nRecorrido DFS desde "<<graph.getCityName(startIdx)<<":"<<endl;
                ofstream outDFS("output602-4.out");
                for(int i= 0; i<(int)dfsOrder.size(); i++){
                    int idx= dfsOrder[i];
                    visitedDFS[idx]= true;
                    cout<<i + 1<<". "<<graph.getCityName(idx)<<endl;
                    outDFS<<graph.getCityName(idx)<<endl;
                }

                vector<int> unreachDFS;
                for(int i= 0; i<n; i++){
                    if(!visitedDFS[i]) unreachDFS.push_back(i);
                }
                mergeSortCities(unreachDFS, graph, comps);

                outDFS<<"No alcanzables: ";
                if(unreachDFS.empty()){
                    outDFS<<"-";
                }else{
                    for(int i= 0; i<(int)unreachDFS.size(); i++){
                        outDFS<<graph.getCityName(unreachDFS[i]);
                        if(i < (int)unreachDFS.size() - 1) outDFS<<", ";
                    }
                }
                outDFS<<endl;
                outDFS.close();

                cout<<"\nArchivos generados: output602-3.out y output602-4.out"<<endl;
                break;
            }
            case 4:{
                if(graph.getNumVertices() == 0){
                    cout<<"No hay ciudades cargadas."<<endl;
                    break;
                }

                int origIdx= pedirCiudadValida("Ciudad de origen: ", cityTable);
                int destIdx= pedirCiudadValida("Ciudad de destino: ", cityTable);
                if(origIdx == destIdx){
                    cout<<"La ciudad de origen y destino son la misma ("<<graph.getCityName(origIdx)<<")."<<endl;
                    break;
                }

                string origName= graph.getCityName(origIdx);
                string destName= graph.getCityName(destIdx);

                string predSame, predFaster;
                cout<<"Prediccion - La ruta mas corta y la mas rapida seran la misma?: ";
                getline(cin, predSame);
                cout<<"Prediccion - Sera mas rapido el tren o el carro?: ";
                getline(cin, predFaster);

                DijkstraResult trainKm= graph.dijkstra(origIdx, destIdx, true, true);
                DijkstraResult trainTime= graph.dijkstra(origIdx, destIdx, true, false);
                DijkstraResult carKm= graph.dijkstra(origIdx, destIdx, false, true);
                DijkstraResult carTime= graph.dijkstra(origIdx, destIdx, false, false);

                imprimirDetalleDijkstra("1) Tren - Mas corta (km)", "tren", origName, destName, trainKm, graph);
                imprimirDetalleDijkstra("2) Tren - Mas rapida (tiempo)", "tren", origName, destName, trainTime, graph);
                imprimirDetalleDijkstra("3) Carro - Mas corta (km)", "carro", origName, destName, carKm, graph);
                imprimirDetalleDijkstra("4) Carro - Mas rapida (tiempo)", "carro", origName, destName, carTime, graph);

                if(trainKm.found && trainTime.found && trainKm.path != trainTime.path){
                    cout<<"\nAviso: En tren, la ruta mas corta (km) y la mas rapida (tiempo) son diferentes."<<endl;
                }
                if(carKm.found && carTime.found && carKm.path != carTime.path){
                    cout<<"\nAviso: En carro, la ruta mas corta (km) y la mas rapida (tiempo) son diferentes."<<endl;
                }
                break;
            }
            case 5:{
                int n= graph.getNumVertices();
                if(n == 0){
                    cout<<"No hay ciudades cargadas."<<endl;
                    break;
                }

                string predPoly, predFirst;
                cout<<"Prediccion - Cual sera la lista mas larga con la funcion polinomial?: ";
                getline(cin, predPoly);
                cout<<"Prediccion - Cual sera la lista mas larga con h(k) = k[0] mod m?: ";
                getline(cin, predFirst);

                HashTable polyTable(11, false);
                HashTable firstCharTable(11, true);
                for(int i= 0; i<n; i++){
                    polyTable.insert(graph.getNormName(i), i);
                    firstCharTable.insert(graph.getNormName(i), i);
                }

                long long totalCompsPoly= 0;
                long long totalCompsFirst= 0;
                for(int i= 0; i<n; i++){
                    int c1= 0, c2= 0;
                    polyTable.search(graph.getNormName(i), c1);
                    firstCharTable.search(graph.getNormName(i), c2);
                    totalCompsPoly+= c1;
                    totalCompsFirst+= c2;
                }

                cout<<"\n1) Tabla con funcion polinomial base 31:"<<endl;
                polyTable.printStats();
                cout<<"Comparaciones promedio (busqueda exitosa): "<<(double)totalCompsPoly / n<<endl;

                cout<<"\n2) Tabla con h(k) = k[0] mod m:"<<endl;
                firstCharTable.printStats();
                cout<<"Comparaciones promedio (busqueda exitosa): "<<(double)totalCompsFirst / n<<endl;
                break;
            }
            case 6:
                cout<<"Bye bye"<<endl;
                break;
            default:
                cout<<"Opcion no valida."<<endl;
                break;
        }
    }while(opcion != 6);

    return 0;
}