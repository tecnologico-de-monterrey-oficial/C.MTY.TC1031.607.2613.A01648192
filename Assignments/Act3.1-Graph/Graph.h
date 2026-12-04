#ifndef GRAPH_H
#define GRAPH_H

#include <algorithm>
#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <stdexcept>
#include "Edge.h"

using namespace std;

template <typename T>
class Graph{
private:
    vector<T> vertices;
    vector<vector<Edge<T>>> adjList;
    int findVertex(T vertex);
    void dfsHelper(int index, vector<bool>& status);
public:
    Graph(){}
    Graph(vector<T> vertices, vector<Edge<T>> edges);
    void addVertex(T vertex);
    void addEdge(Edge<T> edge);
    void addEdge(T source, T target, int weight);
    void removeVertex(T vertex);
    void removeEdge(Edge<T> edge);
    void removeEdge(T source, T target);
    void print();
    void BFS(T vertex);
    void DFS(T vertex);
    void dijkstra(T vertex);
};

template <typename T>
Graph<T>::Graph(vector<T> vertices, vector<Edge<T>> edges){
    for(int i= 0; i<(int)vertices.size(); i++){
        addVertex(vertices[i]);
    }
    for(int i= 0; i<(int)edges.size(); i++){
        addEdge(edges[i]);
    }
}

template <typename T>
int Graph<T>::findVertex(T vertex){
    auto it= find(vertices.begin(), vertices.end(), vertex);
    if(it != vertices.end()){
        return it - vertices.begin();
    }
    return -1;
}

template <typename T>
void Graph<T>::addVertex(T vertex){
    if(findVertex(vertex) != -1){
        throw invalid_argument("El vertice ya existe");
    }
    vertices.push_back(vertex);
    adjList.push_back(vector<Edge<T>>());
}

template <typename T>
void Graph<T>::addEdge(Edge<T> edge){
    int sourceIndex= findVertex(edge.source);
    int targetIndex= findVertex(edge.target);
    if(sourceIndex == -1 || targetIndex == -1){
        throw invalid_argument("La fuente o el destino no existen");
    }
    for(int i= 0; i<(int)adjList[sourceIndex].size(); i++){
        if(adjList[sourceIndex][i].target == edge.target){
            adjList[sourceIndex][i].weight= edge.weight;
            return;
        }
    }
    adjList[sourceIndex].push_back(edge);
}

template <typename T>
void Graph<T>::addEdge(T source, T target, int weight){
    addEdge(Edge<T>(source, target, weight));
}

template <typename T>
void Graph<T>::removeVertex(T vertex){
    int index= findVertex(vertex);
    if(index == -1){
        throw invalid_argument("El vertice no existe");
    }
    for(int i= 0; i<(int)adjList.size(); i++){
        for(int j= 0; j<(int)adjList[i].size(); j++){
            if(adjList[i][j].target == vertex){
                adjList[i].erase(adjList[i].begin() + j);
                j--;
            }
        }
    }
    vertices.erase(vertices.begin() + index);
    adjList.erase(adjList.begin() + index);
}

template <typename T>
void Graph<T>::removeEdge(Edge<T> edge){
    int sourceIndex= findVertex(edge.source);
    int targetIndex= findVertex(edge.target);
    if(sourceIndex == -1 || targetIndex == -1){
        throw invalid_argument("La fuente o el destino no existen");
    }
    for(int i= 0; i<(int)adjList[sourceIndex].size(); i++){
        if(adjList[sourceIndex][i].target == edge.target){
            adjList[sourceIndex].erase(adjList[sourceIndex].begin() + i);
            return;
        }
    }
    throw invalid_argument("El arco no existe");
}

template <typename T>
void Graph<T>::removeEdge(T source, T target){
    removeEdge(Edge<T>(source, target, 0));
}

template <typename T>
void Graph<T>::print(){
    for(int i= 0; i<(int)vertices.size(); i++){
        cout<<vertices[i]<<": ";
        for(int j= 0; j<(int)adjList[i].size(); j++){
            cout<<adjList[i][j].target<<"-"<<adjList[i][j].weight;
            if(j < (int)adjList[i].size() - 1){
                cout<<", ";
            }
        }
        cout<<endl;
    }
}

template <typename T>
void Graph<T>::BFS(T vertex){
    int startIndex= findVertex(vertex);
    if(startIndex == -1){
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> status(vertices.size(), false);
    queue<int> q;

    status[startIndex]= true;
    q.push(startIndex);

    while(!q.empty()){
        int aux= q.front();
        q.pop();
        cout<<vertices[aux]<<" ";
        for(int i= 0; i<(int)adjList[aux].size(); i++){
            int neighborIndex= findVertex(adjList[aux][i].target);
            if(neighborIndex != -1 && !status[neighborIndex]){
                status[neighborIndex]= true;
                q.push(neighborIndex);
            }
        }
    }
    cout<<endl;
}

template <typename T>
void Graph<T>::dfsHelper(int index, vector<bool>& status){
    status[index]= true;
    cout<<vertices[index]<<" ";
    for(int i= 0; i<(int)adjList[index].size(); i++){
        int neighborIndex= findVertex(adjList[index][i].target);
        if(neighborIndex != -1 && !status[neighborIndex]){
            dfsHelper(neighborIndex, status);
        }
    }
}

template <typename T>
void Graph<T>::DFS(T vertex){
    int startIndex= findVertex(vertex);
    if(startIndex == -1){
        throw invalid_argument("El vertice inicial no existe");
    }
    vector<bool> status(vertices.size(), false);
    dfsHelper(startIndex, status);
    cout<<endl;
}

template <typename T>
void Graph<T>::dijkstra(T vertex){
    int startIndex= findVertex(vertex);
    if(startIndex == -1){
        throw invalid_argument("El vertice inicial no existe");
    }

    int n= vertices.size();
    vector<int> dist(n, INT_MAX);
    vector<bool> visited(n, false);
    vector<int> parent(n, -1);
    dist[startIndex]= 0;

    for(int count= 0; count<n-1; count++){
        int u= -1;
        int minDist= INT_MAX;
        for(int i= 0; i<n; i++){
            if(!visited[i] && dist[i]<minDist){
                minDist= dist[i];
                u= i;
            }
        }
        if(u == -1){
            break;
        }
        visited[u]= true;

        for(int i= 0; i<(int)adjList[u].size(); i++){
            int v= findVertex(adjList[u][i].target);
            int weight= adjList[u][i].weight;
            if(v != -1 && !visited[v] && dist[u] != INT_MAX && dist[u] + weight < dist[v]){
                dist[v]= dist[u] + weight;
                parent[v]= u;
            }
        }
    }

    for(int i= 0; i<n; i++){
        cout<<vertex<<" -> "<<vertices[i]<<": ";
        if(dist[i] == INT_MAX){
            cout<<"No hay camino"<<endl;
        }else{
            cout<<dist[i]<<" (";
            vector<T> path;
            int curr= i;
            while(curr != -1){
                path.push_back(vertices[curr]);
                curr= parent[curr];
            }
            for(int j= (int)path.size()-1; j>=0; j--){
                cout<<path[j];
                if(j > 0){
                    cout<<" -> ";
                }
            }
            cout<<")"<<endl;
        }
    }
}

#endif