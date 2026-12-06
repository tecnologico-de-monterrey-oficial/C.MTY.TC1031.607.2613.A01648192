#ifndef SORTS_H
#define SORTS_H

#include <vector>
#include <string>
#include "Graph.h"

using namespace std;

bool cityLessThan(int idxA, int idxB, const Graph& graph){
    string normA= graph.getNormName(idxA);
    string normB= graph.getNormName(idxB);
    if(normA != normB){
        return normA < normB;
    }
    return graph.getCityName(idxA) < graph.getCityName(idxB);
}

void mergeCities(vector<int>& indices, int left, int mid, int right, const Graph& graph, long long& comps){
    int n1= mid - left + 1;
    int n2= right - mid;

    vector<int> L(n1);
    vector<int> R(n2);

    for(int i= 0; i<n1; i++){
        L[i]= indices[left + i];
    }
    for(int j= 0; j<n2; j++){
        R[j]= indices[mid + 1 + j];
    }

    int i= 0, j= 0, k= left;
    while(i < n1 && j < n2){
        comps++;
        if(!cityLessThan(R[j], L[i], graph)){
            indices[k]= L[i];
            i++;
        }else{
            indices[k]= R[j];
            j++;
        }
        k++;
    }

    while(i < n1){
        indices[k]= L[i];
        i++;
        k++;
    }
    while(j < n2){
        indices[k]= R[j];
        j++;
        k++;
    }
}

void mergeSortHelper(vector<int>& indices, int left, int right, const Graph& graph, long long& comps){
    if(left < right){
        int mid= left + (right - left) / 2;
        mergeSortHelper(indices, left, mid, graph, comps);
        mergeSortHelper(indices, mid + 1, right, graph, comps);
        mergeCities(indices, left, mid, right, graph, comps);
    }
}

void mergeSortCities(vector<int>& indices, const Graph& graph, long long& comps){
    comps= 0;
    if(!indices.empty()){
        mergeSortHelper(indices, 0, (int)indices.size() - 1, graph, comps);
    }
}

#endif