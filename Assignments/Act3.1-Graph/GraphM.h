#ifndef GRAPHM_H
#define GRAPHM_H

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <stdexcept>
#include "Edge.h"

using namespace std;

template <typename T>
class GraphM{
private:
    vector<vector<int>> matrix;
    vector<T> vertices;
    int findVertex(T vertex);
    void dfsHelper(int index, vector<bool>& status);
public:
    GraphM(){}
    GraphM(vector<T> vertices, vector<Edge<T>> edges);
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
GraphM<T>::GraphM(vector<T> vertices, vector<Edge<T>> edges){
    for(int i= 0; i<(int)vertices.size(); i++){
        addVertex(vertices[i]);
    }
    for(int i= 0; i<(int)edges.size(); i++){
        addEdge(edges[i]);
    }
}

template <typename T>
int GraphM<T>::findVertex(T vertex){
    for(int i= 0; i<(int)vertices.size(); i++){
        if(vertices[i] == vertex){
            return i;
        }
    }
    return -1;
}

template <typename T>
void GraphM<T>::addVertex(T vertex){
    if(findVertex(vertex) != -1){
        throw invalid_argument("El vertice ya existe");
    }
    vertices.push_back(vertex);
    int n= vertices.size();
    for(int i= 0; i<(int)matrix.size(); i++){
        matrix[i].push_back(0);
    }
    matrix.push_back(vector<int>(n, 0));
}

template <typename T>
void GraphM<T>::addEdge(Edge<T> edge){
    int sourceIndex= findVertex(edge.source);
    int targetIndex= findVertex(edge.target);
    if(sourceIndex != -1 && targetIndex != -1){
        matrix[sourceIndex][targetIndex]= edge.weight;
    }else{
        throw invalid_argument("La fuente o el destino no existen");
    }
}

template <typename T>
void GraphM<T>::addEdge(T source, T target, int weight){
    addEdge(Edge<T>(source, target, weight));
}

template <typename T>
void GraphM<T>::removeVertex(T vertex){
    int index= findVertex(vertex);
    if(index == -1){
        throw invalid_argument("El vertice no existe");
    }
    vertices.erase(vertices.begin() + index);
    matrix.erase(matrix.begin() + index);
    for(int i= 0; i<(int)matrix.size(); i++){
        matrix[i].erase(matrix[i].begin() + index);
    }
}

template <typename T>
void GraphM<T>::removeEdge(Edge<T> edge){
    int sourceIndex= findVertex(edge.source);
    int targetIndex= findVertex(edge.target);
    if(sourceIndex == -1 || targetIndex == -1){
        throw invalid_argument("La fuente o el destino no existen");
    }
    if(matrix[sourceIndex][targetIndex] == 0){
        throw invalid_argument("El arco no existe");
    }
    matrix[sourceIndex][targetIndex]= 0;
}

template <typename T>
void GraphM<T>::removeEdge(T source, T target){
    removeEdge(Edge<T>(source, target, 0));
}

template <typename T>
void GraphM<T>::print(){
    cout<<"\t";
    for(int i= 0; i<(int)vertices.size(); i++){
        cout<<vertices[i]<<"\t";
    }
    cout<<endl;

    for(int i= 0; i<(int)vertices.size(); i++){
        cout<<vertices[i]<<"\t";
        for(int j= 0; j<(int)vertices.size(); j++){
            cout<<matrix[i][j]<<"\t";
        }
        cout<<endl;
    }
}

template <typename T>
void GraphM<T>::BFS(T vertex){
    int startIndex= findVertex(vertex);
    if(startIndex == -1){
        throw invalid_argument("El vertice inicial no existe");
    }

    int n= vertices.size();
    vector<bool> status(n, false);
    queue<int> q;

    status[startIndex]= true;
    q.push(startIndex);

    while(!q.empty()){
        int aux= q.front();
        q.pop();
        cout<<vertices[aux]<<" ";
        for(int j= 0; j<n; j++){
            if(matrix[aux][j] != 0 && !status[j]){
                status[j]= true;
                q.push(j);
            }
        }
    }
    cout<<endl;
}

template <typename T>
void GraphM<T>::dfsHelper(int index, vector<bool>& status){
    status[index]= true;
    cout<<vertices[index]<<" ";
    for(int j= 0; j<(int)vertices.size(); j++){
        if(matrix[index][j] != 0 && !status[j]){
            dfsHelper(j, status);
        }
    }
}

template <typename T>
void GraphM<T>::DFS(T vertex){
    int startIndex= findVertex(vertex);
    if(startIndex == -1){
        throw invalid_argument("El vertice inicial no existe");
    }
    vector<bool> status(vertices.size(), false);
    dfsHelper(startIndex, status);
    cout<<endl;
}

template <typename T>
void GraphM<T>::dijkstra(T vertex){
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

        for(int v= 0; v<n; v++){
            if(matrix[u][v] != 0 && !visited[v] && dist[u] != INT_MAX && dist[u] + matrix[u][v] < dist[v]){
                dist[v]= dist[u] + matrix[u][v];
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