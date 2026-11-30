#ifndef Graph_h
#define Graph_h

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include "Edge.h"
using namespace std;

class Graph {
private:
    vector<string> vertices;
    vector< vector<Edge> > adjList;
    int findVertex(string vertex);
public:
    Graph() {};
    void addVertex(string vertex);
    void addEdge(Edge edge);
    void print();
    void BFS(string vertex);
};

int Graph::findVertex(string vertex) {
    auto it = find(vertices.begin(), vertices.end(), vertex);
    if (it != vertices.end()) {
        return it - vertices.begin();
    }
    return -1;
}

void Graph::print() {
    for (int i = 0; i < vertices.size(); i++) {
        cout << vertices[i] << ": ";
        for (int j = 0; j < adjList[i].size(); j++) {
            cout << adjList[i][j].target << "-" << adjList[i][j].weight;
            if (j < adjList[i].size() - 1) {
                cout << ", ";
            }
        }
        cout << endl;
    }
}

void Graph::BFS(string vertex){
    int startIndex= findVertex(vertex);

    if (startIndex == -1){
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> status(vertices.size(), false);
    queue<int> q;

    status[startIndex] = true;
    q.push(startIndex);

    while (!q.empty()){
        startIndex = q.front();
        q.pop();
        for (auto neighbor : adjList[startIndex]){
            int neighborIndex = findVertex(neighbor.target);
            if (!status[neighborIndex]){
                q.push(neighborIndex);
                status[neighborIndex = true];
            }
        }
    }

}




#endif