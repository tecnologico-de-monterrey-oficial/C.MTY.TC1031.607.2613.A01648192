#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <vector>
#include <list>
#include <string>

using namespace std;

struct HashNode{
    string key;
    int value;
    HashNode(string k, int v): key(k), value(v){}
};

class HashTable{
private:
    vector<list<HashNode>> table;
    int m;
    int n;
    int rehashes;

    bool isPrime(int num);
    int nextPrime(int num);
    int hashFunction(const string& key, int mod);
    void rehash();

public:
    HashTable(int initialSize= 11);
    void insert(const string& key, int value);
    int search(const string& key, int& comparisons);
    int search(const string& key);
    int getM() const { return m; }
    int getN() const { return n; }
    double getAlpha() const { return (double)n / m; }
    int getEmptyBuckets() const;
    int getLongestChain() const;
    int getRehashes() const { return rehashes; }
    void printStats() const;
};

HashTable::HashTable(int initialSize){
    m= initialSize;
    n= 0;
    rehashes= 0;
    table.resize(m);
}

bool HashTable::isPrime(int num){
    if(num <= 1) return false;
    if(num <= 3) return true;
    if(num % 2 == 0 || num % 3 == 0) return false;
    for(int i= 5; i*i <= num; i+= 6){
        if(num % i == 0 || num % (i + 2) == 0){
            return false;
        }
    }
    return true;
}

int HashTable::nextPrime(int num){
    int candidate= num;
    while(!isPrime(candidate)){
        candidate++;
    }
    return candidate;
}

int HashTable::hashFunction(const string& key, int mod){
    unsigned long long h= 0;
    for(int i= 0; i<(int)key.size(); i++){
        h= (h * 31 + (unsigned char)key[i]) % mod;
    }
    return (int)h;
}

void HashTable::rehash(){
    int oldM= m;
    m= nextPrime(2 * oldM);
    vector<list<HashNode>> newTable(m);

    for(int i= 0; i<oldM; i++){
        for(auto it= table[i].begin(); it != table[i].end(); ++it){
            int idx= hashFunction(it->key, m);
            newTable[idx].push_back(*it);
        }
    }
    table= newTable;
    rehashes++;
}

void HashTable::insert(const string& key, int value){
    int idx= hashFunction(key, m);
    for(auto it= table[idx].begin(); it != table[idx].end(); ++it){
        if(it->key == key){
            it->value= value;
            return;
        }
    }
    table[idx].push_back(HashNode(key, value));
    n++;
    if(getAlpha() > 0.75){
        rehash();
    }
}

int HashTable::search(const string& key, int& comparisons){
    comparisons= 0;
    int idx= hashFunction(key, m);
    for(auto it= table[idx].begin(); it != table[idx].end(); ++it){
        comparisons++;
        if(it->key == key){
            return it->value;
        }
    }
    return -1;
}

int HashTable::search(const string& key){
    int comps= 0;
    return search(key, comps);
}

int HashTable::getEmptyBuckets() const{
    int emptyCount= 0;
    for(int i= 0; i<m; i++){
        if(table[i].empty()){
            emptyCount++;
        }
    }
    return emptyCount;
}

int HashTable::getLongestChain() const{
    int longest= 0;
    for(int i= 0; i<m; i++){
        if((int)table[i].size() > longest){
            longest= (int)table[i].size();
        }
    }
    return longest;
}

void HashTable::printStats() const{
    cout<<"Tamano tabla (m): "<<m<<endl;
    cout<<"Elementos (n): "<<n<<endl;
    cout<<"Factor de carga (alpha): "<<getAlpha()<<endl;
    cout<<"Casillas vacias: "<<getEmptyBuckets()<<endl;
    cout<<"Lista mas larga: "<<getLongestChain()<<endl;
    cout<<"Rehashes realizados: "<<rehashes<<endl;
}

#endif