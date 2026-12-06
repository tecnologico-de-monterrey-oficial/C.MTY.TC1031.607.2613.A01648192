#ifndef GRAPH_H
#define GRAPH_H

#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <climits>
#include <stdexcept>
#include "MinHeap.h"

using namespace std;

struct Edge{
    int dest;
    bool hasTrain;
    int trainTime;
    int trainDist;
    bool hasCar;
    int carTime;
    int carDist;

    Edge(int d, bool hT, int tT, int tD, bool hC, int cT, int cD)
        : dest(d), hasTrain(hT), trainTime(tT), trainDist(tD),
          hasCar(hC), carTime(cT), carDist(cD){}
};

struct DijkstraNode{
    int vertex;
    int cost;
    DijkstraNode(): vertex(-1), cost(0){}
    DijkstraNode(int v, int c): vertex(v), cost(c){}
    bool operator<(const DijkstraNode& other) const{
        return cost < other.cost;
    }
};

struct DijkstraResult{
    bool found;
    vector<int> path;
    int totalDist;
    int totalTime;
    int pushes;
    int pops;
    int discardedPops;
    int relaxations;

    DijkstraResult(): found(false), totalDist(0), totalTime(0),
        pushes(0), pops(0), discardedPops(0), relaxations(0){}
};

class Graph{
private:
    vector<string> cityNames;
    vector<string> normNames;
    vector<vector<Edge>> adjList;

    bool comesBefore(int a, int b) const;
    void dfsHelper(int curr, vector<bool>& visited, vector<int>& order);
    vector<int> getSortedNeighbors(int u);

public:
    Graph(){}
    int addVertex(const string& city, const string& normalized);
    bool hasEdge(int src, int dest) const;
    void addEdge(int src, int dest, bool hasTrain, int trainTime, int trainDist,
                 bool hasCar, int carTime, int carDist);
    int getNumVertices() const { return (int)cityNames.size(); }
    string getCityName(int idx) const { return cityNames[idx]; }
    string getNormName(int idx) const { return normNames[idx]; }
    const vector<Edge>& getNeighbors(int idx) const { return adjList[idx]; }

    void print();
    vector<int> BFS(int start, vector<int>& levels);
    vector<int> DFS(int start);
    DijkstraResult dijkstra(int start, int end, bool useTrain, bool byDistance);
};

bool Graph::comesBefore(int a, int b) const{
    if(normNames[a] != normNames[b]){
        return normNames[a] < normNames[b];
    }
    return cityNames[a] < cityNames[b];
}

int Graph::addVertex(const string& city, const string& normalized){
    cityNames.push_back(city);
    normNames.push_back(normalized);
    adjList.push_back(vector<Edge>());
    return (int)cityNames.size() - 1;
}

bool Graph::hasEdge(int src, int dest) const{
    if(src < 0 || src >= (int)adjList.size()) return false;
    for(int i= 0; i<(int)adjList[src].size(); i++){
        if(adjList[src][i].dest == dest){
            return true;
        }
    }
    return false;
}

void Graph::addEdge(int src, int dest, bool hasTrain, int trainTime, int trainDist,
                    bool hasCar, int carTime, int carDist){
    if(src < 0 || src >= (int)adjList.size() || dest < 0 || dest >= (int)adjList.size()){
        throw invalid_argument("Vertice fuera de rango");
    }
    adjList[src].push_back(Edge(dest, hasTrain, trainTime, trainDist, hasCar, carTime, carDist));
}

vector<int> Graph::getSortedNeighbors(int u){
    vector<int> neighbors;
    for(int i= 0; i<(int)adjList[u].size(); i++){
        if(adjList[u][i].hasTrain || adjList[u][i].hasCar){
            neighbors.push_back(adjList[u][i].dest);
        }
    }
    for(int i= 1; i<(int)neighbors.size(); i++){
        int key= neighbors[i];
        int j= i - 1;
        while(j >= 0 && comesBefore(key, neighbors[j])){
            neighbors[j + 1]= neighbors[j];
            j--;
        }
        neighbors[j + 1]= key;
    }
    return neighbors;
}

void Graph::print(){
    for(int i= 0; i<(int)cityNames.size(); i++){
        cout<<cityNames[i]<<" -> ";
        for(int j= 0; j<(int)adjList[i].size(); j++){
            Edge& e= adjList[i][j];
            cout<<cityNames[e.dest]<<" (tren ";
            if(e.hasTrain){
                cout<<(e.trainTime / 60)<<":"<<(e.trainTime % 60 < 10 ? "0" : "")<<(e.trainTime % 60)
                    <<" "<<e.trainDist<<" km";
            }else{
                cout<<"-";
            }
            cout<<" | carro ";
            if(e.hasCar){
                cout<<(e.carTime / 60)<<":"<<(e.carTime % 60 < 10 ? "0" : "")<<(e.carTime % 60)
                    <<" "<<e.carDist<<" km";
            }else{
                cout<<"-";
            }
            cout<<")";
            if(j < (int)adjList[i].size() - 1){
                cout<<", ";
            }
        }
        cout<<endl;
    }
}

vector<int> Graph::BFS(int start, vector<int>& levels){
    int n= getNumVertices();
    if(start < 0 || start >= n){
        throw invalid_argument("El vertice inicial no existe");
    }

    vector<bool> visited(n, false);
    levels.assign(n, -1);
    vector<int> order;
    queue<int> q;

    visited[start]= true;
    levels[start]= 0;
    q.push(start);

    while(!q.empty()){
        int curr= q.front();
        q.pop();
        order.push_back(curr);

        vector<int> neighbors= getSortedNeighbors(curr);
        for(int i= 0; i<(int)neighbors.size(); i++){
            int next= neighbors[i];
            if(!visited[next]){
                visited[next]= true;
                levels[next]= levels[curr] + 1;
                q.push(next);
            }
        }
    }
    return order;
}

void Graph::dfsHelper(int curr, vector<bool>& visited, vector<int>& order){
    visited[curr]= true;
    order.push_back(curr);

    vector<int> neighbors= getSortedNeighbors(curr);
    for(int i= 0; i<(int)neighbors.size(); i++){
        int next= neighbors[i];
        if(!visited[next]){
            dfsHelper(next, visited, order);
        }
    }
}

vector<int> Graph::DFS(int start){
    int n= getNumVertices();
    if(start < 0 || start >= n){
        throw invalid_argument("El vertice inicial no existe");
    }
    vector<bool> visited(n, false);
    vector<int> order;
    dfsHelper(start, visited, order);
    return order;
}

DijkstraResult Graph::dijkstra(int start, int end, bool useTrain, bool byDistance){
    int n= getNumVertices();
    if(start < 0 || start >= n || end < 0 || end >= n){
        throw invalid_argument("Vertice invalido en Dijkstra");
    }

    DijkstraResult res;
    vector<int> dist(n, INT_MAX);
    vector<int> parent(n, -1);
    vector<int> parentEdgeIdx(n, -1);
    MinHeap<DijkstraNode> pq;

    dist[start]= 0;
    pq.push(DijkstraNode(start, 0));
    res.pushes++;

    while(!pq.empty()){
        DijkstraNode curr= pq.pop();
        res.pops++;

        int u= curr.vertex;
        if(curr.cost > dist[u]){
            res.discardedPops++;
            continue;
        }

        for(int i= 0; i<(int)adjList[u].size(); i++){
            const Edge& e= adjList[u][i];
            if(useTrain && !e.hasTrain) continue;
            if(!useTrain && !e.hasCar) continue;

            int weight= 0;
            if(useTrain){
                weight= byDistance ? e.trainDist : e.trainTime;
            }else{
                weight= byDistance ? e.carDist : e.carTime;
            }

            int v= e.dest;
            if(dist[u] != INT_MAX && dist[u] + weight < dist[v]){
                dist[v]= dist[u] + weight;
                parent[v]= u;
                parentEdgeIdx[v]= i;
                pq.push(DijkstraNode(v, dist[v]));
                res.pushes++;
                res.relaxations++;
            }
        }
    }

    if(dist[end] == INT_MAX){
        res.found= false;
        return res;
    }

    res.found= true;
    vector<int> revPath;
    int curr= end;
    while(curr != -1){
        revPath.push_back(curr);
        int p= parent[curr];
        if(p != -1){
            const Edge& e= adjList[p][parentEdgeIdx[curr]];
            if(useTrain){
                res.totalDist+= e.trainDist;
                res.totalTime+= e.trainTime;
            }else{
                res.totalDist+= e.carDist;
                res.totalTime+= e.carTime;
            }
        }
        curr= p;
    }

    for(int i= (int)revPath.size() - 1; i>=0; i--){
        res.path.push_back(revPath[i]);
    }
    return res;
}

#endif