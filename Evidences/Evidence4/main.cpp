#include <iostream>
#include <vector>
#include <string>
#include "HashTable.h"
#include "Graph.h"
#include "Ruta.h"

using namespace std;

int main(){
    cin.exceptions(ios::failbit | ios::badbit); // siempre se me olvida esto

    vector<Ruta> rutas;
    HashTable cityTable;
    Graph graph;

    loadCSV("EuropeCities2026.csv", rutas, cityTable, graph);

    int opcion= 0;
    do{
        bool opcionValida= false;
        do{
            try{
                cout<<"\n1. Ciudades en orden alfabetico"<<endl;
                cout<<"2. Lista de adyacencias"<<endl;
                cout<<"3. Recorridos del grafo (BFS y DFS)"<<endl;
                cout<<"4. Rutas entre dos ciudades"<<endl;
                cout<<"5. Salir\n> ";
                cin>>opcion;
                opcionValida= true;
            }catch(ios_base::failure& ex){
                cout<<"Error. Introduce un numero valido."<<endl;
                cin.clear();
                cin.ignore(1000, '\n');
            }
        }while(!opcionValida);

        switch(opcion){
            case 1:
                cout<<"Pendiente: ordenar ciudades y generar output602-1.out"<<endl;
                break;
            case 2:
                cout<<"Pendiente: lista de adyacencias y generar output602-2.out"<<endl;
                break;
            case 3:
                cout<<"Pendiente: BFS/DFS y generar output602-3.out y output602-4.out"<<endl;
                break;
            case 4:
                cout<<"Pendiente: rutas con Dijkstra (4 casos) y prediccion"<<endl;
                break;
            case 5:
                cout<<"Bye bye"<<endl;
                break;
            default:
                cout<<"Opcion no valida."<<endl;
                break;
        }
    }while(opcion != 5);

    return 0;
}