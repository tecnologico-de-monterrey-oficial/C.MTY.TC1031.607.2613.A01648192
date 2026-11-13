#ifndef GraphM_h
#define GraphM_h

#include <iostream>
#include <string>
using namespace std;

class GraphM {
private:
    int matrix[8][8];
    string vertices[8];
    int size;
    int findVertex(string vertex);
public:
    GraphM();
    void addVertex(string vertex);
    void addEdge(string source, string target, int weight);
    void print();
};

GraphM::GraphM() {
    for (int i = 0; i < 8; i++) {
        vertices[i] = "";
        for (int j = 0; j < 8; j++) {
            matrix[i][j] = 0;
        }
    }
    size = 0;
}

int GraphM::findVertex(string vertex) {
    for (int i=0; i<size; i++) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

void GraphM::addVertex(string vertex) {
    if (size < 8) {
        vertices[size] = vertex;
        size++;
    } else {
        throw out_of_range("La matriz ya esta llena");
    }
}

void GraphM::addEdge(string source, string target, int weight) {
    int sourceIndex = findVertex(source);
    int targetIndex = findVertex(target);
    if (sourceIndex != -1 && targetIndex != -1) {
        matrix[sourceIndex][targetIndex] = weight;
    } else {
        throw invalid_argument("La fuente o el destino no existen");
    }

}

void GraphM::print() {
    cout << "\t";
    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
    }
    cout << endl;

    for (int i = 0; i < size; i++) {
        cout << vertices[i] << "\t";
        for (int j = 0; j < size; j++) {
            cout << matrix[i][j] << "\t";
        }
        cout << endl;
    }
}
#endif