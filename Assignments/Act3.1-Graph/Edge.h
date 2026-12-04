#ifndef EDGE_H
#define EDGE_H

template <typename T>
struct Edge{
    T source;
    T target;
    int weight;
    Edge(): source(T()), target(T()), weight(0){}
    Edge(T source, T target, int weight): source(source), target(target), weight(weight){}
};

#endif