#include <iostream>
#include <vector>
#include <string>
#include <stdexcept>
#include "Edge.h"
#include "Graph.h"
#include "GraphM.h"

using namespace std;

void addUndirectedEdge(vector<Edge<string>>& edges, string a, string b, int weight){
    edges.push_back(Edge<string>(a, b, weight));
    edges.push_back(Edge<string>(b, a, weight));
}

int main(){
    cin.exceptions(ios::failbit | ios::badbit); // siempre se me olvida esto

    vector<string> verticesIniciales= {
        "Aeropuerto", "Valle", "Centro", "Tec",
        "Cumbres", "San Pedro", "Escobedo", "Fundidora"
    };
    vector<Edge<string>> arcosIniciales;
    addUndirectedEdge(arcosIniciales, "Aeropuerto", "Centro", 32);
    addUndirectedEdge(arcosIniciales, "Aeropuerto", "Fundidora", 25);
    addUndirectedEdge(arcosIniciales, "Aeropuerto", "Escobedo", 30);
    addUndirectedEdge(arcosIniciales, "Valle", "Centro", 17);
    addUndirectedEdge(arcosIniciales, "Valle", "Tec", 14);
    addUndirectedEdge(arcosIniciales, "Valle", "San Pedro", 6);
    addUndirectedEdge(arcosIniciales, "Centro", "Tec", 38);
    addUndirectedEdge(arcosIniciales, "Centro", "Fundidora", 10);
    addUndirectedEdge(arcosIniciales, "Centro", "Escobedo", 25);
    addUndirectedEdge(arcosIniciales, "Centro", "Cumbres", 22);
    addUndirectedEdge(arcosIniciales, "Cumbres", "Escobedo", 20);
    addUndirectedEdge(arcosIniciales, "Cumbres", "San Pedro", 25);
    addUndirectedEdge(arcosIniciales, "Tec", "Fundidora", 15);

    Graph<string> graph(verticesIniciales, arcosIniciales);
    GraphM<string> graphM(verticesIniciales, arcosIniciales);

    int opcion= -1;
    do{
        cout<<"\n1. Crear grafo nuevo (constructor con listas)\n2. Agregar vertice (addVertex)\n3. Agregar arco (addEdge)\n";
        cout<<"4. Eliminar vertice (removeVertex)\n5. Eliminar arco (removeEdge)\n6. Imprimir grafo (print)\n";
        cout<<"7. BFS\n8. DFS\n9. Dijkstra\n0. Salir\n> ";

        try{
            cin>>opcion;
            if(opcion == 0){
                break;
            }

            int cual= 0;
            if(opcion>=2 && opcion<=9){
                cout<<"1. Lista (Graph) | 2. Matriz (GraphM) | 3. Ambos\n> ";
                cin>>cual;
                if(cual<1 || cual>3){
                    cout<<"Opcion no valida\n";
                    continue;
                }
            }

            switch(opcion){
                case 1:{
                    int nV= 0, nE= 0;
                    vector<string> vList;
                    vector<Edge<string>> eList;
                    cout<<"Cuantos vertices?: ";
                    cin>>nV;
                    for(int i= 0; i<nV; i++){
                        string v;
                        cout<<"Vertice "<<i+1<<": ";
                        getline(cin>>ws, v);
                        vList.push_back(v);
                    }
                    cout<<"Cuantos arcos?: ";
                    cin>>nE;
                    for(int i= 0; i<nE; i++){
                        string src, dst;
                        int w= 0;
                        cout<<"Origen: ";
                        getline(cin>>ws, src);
                        cout<<"Destino: ";
                        getline(cin>>ws, dst);
                        cout<<"Peso: ";
                        cin>>w;
                        eList.push_back(Edge<string>(src, dst, w));
                    }
                    graph= Graph<string>(vList, eList);
                    graphM= GraphM<string>(vList, eList);
                    break;
                }
                case 2:{
                    string v;
                    cout<<"Vertice a agregar: ";
                    getline(cin>>ws, v);
                    if(cual == 1 || cual == 3){
                        graph.addVertex(v);
                    }
                    if(cual == 2 || cual == 3){
                        graphM.addVertex(v);
                    }
                    break;
                }
                case 3:{
                    string src, dst;
                    int w= 0, dir= 1;
                    cout<<"Origen: ";
                    getline(cin>>ws, src);
                    cout<<"Destino: ";
                    getline(cin>>ws, dst);
                    cout<<"Peso: ";
                    cin>>w;
                    cout<<"1. Dirigido | 2. No dirigido\n> ";
                    cin>>dir;
                    Edge<string> e1(src, dst, w);
                    Edge<string> e2(dst, src, w);
                    if(cual == 1 || cual == 3){
                        graph.addEdge(e1);
                        if(dir == 2){
                            graph.addEdge(e2);
                        }
                    }
                    if(cual == 2 || cual == 3){
                        graphM.addEdge(e1);
                        if(dir == 2){
                            graphM.addEdge(e2);
                        }
                    }
                    break;
                }
                case 4:{
                    string v;
                    cout<<"Vertice a eliminar: ";
                    getline(cin>>ws, v);
                    if(cual == 1 || cual == 3){
                        graph.removeVertex(v);
                    }
                    if(cual == 2 || cual == 3){
                        graphM.removeVertex(v);
                    }
                    break;
                }
                case 5:{
                    string src, dst;
                    int dir= 1;
                    cout<<"Origen: ";
                    getline(cin>>ws, src);
                    cout<<"Destino: ";
                    getline(cin>>ws, dst);
                    cout<<"1. Dirigido | 2. No dirigido\n> ";
                    cin>>dir;
                    Edge<string> e1(src, dst, 0);
                    Edge<string> e2(dst, src, 0);
                    if(cual == 1 || cual == 3){
                        graph.removeEdge(e1);
                        if(dir == 2){
                            graph.removeEdge(e2);
                        }
                    }
                    if(cual == 2 || cual == 3){
                        graphM.removeEdge(e1);
                        if(dir == 2){
                            graphM.removeEdge(e2);
                        }
                    }
                    break;
                }
                case 6:{
                    if(cual == 1 || cual == 3){
                        cout<<"Lista de adyacencias:\n";
                        graph.print();
                    }
                    if(cual == 2 || cual == 3){
                        cout<<"Matriz de adyacencias:\n";
                        graphM.print();
                    }
                    break;
                }
                case 7:{
                    string v;
                    cout<<"Vertice inicial: ";
                    getline(cin>>ws, v);
                    if(cual == 1 || cual == 3){
                        cout<<"BFS (Lista): ";
                        graph.BFS(v);
                    }
                    if(cual == 2 || cual == 3){
                        cout<<"BFS (Matriz): ";
                        graphM.BFS(v);
                    }
                    break;
                }
                case 8:{
                    string v;
                    cout<<"Vertice inicial: ";
                    getline(cin>>ws, v);
                    if(cual == 1 || cual == 3){
                        cout<<"DFS (Lista): ";
                        graph.DFS(v);
                    }
                    if(cual == 2 || cual == 3){
                        cout<<"DFS (Matriz): ";
                        graphM.DFS(v);
                    }
                    break;
                }
                case 9:{
                    string v;
                    cout<<"Vertice inicial: ";
                    getline(cin>>ws, v);
                    if(cual == 1 || cual == 3){
                        cout<<"Dijkstra (Lista):\n";
                        graph.dijkstra(v);
                    }
                    if(cual == 2 || cual == 3){
                        cout<<"Dijkstra (Matriz):\n";
                        graphM.dijkstra(v);
                    }
                    break;
                }
                default:
                    cout<<"Opcion no valida\n";
            }
        }catch(ios_base::failure& ex){
            cout<<"Error, selecciona un valor valido\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }catch(const exception& ex){
            cout<<ex.what()<<endl;
        }
    }while(opcion != 0);

    cout<<"Bye bye"<<endl;
    return 0;
}