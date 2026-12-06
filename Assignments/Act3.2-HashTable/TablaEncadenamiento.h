#ifndef TABLAENCADENAMIENTO_H
#define TABLAENCADENAMIENTO_H

#include <iostream>
#include <vector>
#include <list>
#include <string>

using namespace std;

class TablaEncadenamiento{
private:
    vector<list<string>> table;
    int m;
    int n;
    int colisiones;
    int hashMode;

    int hashFunction(const string& matricula) const;

public:
    TablaEncadenamiento(int m= 31, int hashMode= 0);
    bool insertar(const string& matricula, int& casilla, int& comparaciones);
    bool insertar(const string& matricula);
    bool buscar(const string& matricula, int& comparaciones) const;
    bool eliminar(const string& matricula);
    void rehash(int nuevoM);
    void imprimir(ostream& out= cout) const;
    void imprimirEstadisticas(ostream& out= cout) const;

    int getM() const { return m; }
    int getN() const { return n; }
    double getAlpha() const { return (double)n / m; }
    int getCasillasVacias() const;
    int getColisiones() const { return colisiones; }
    int getListaMasLarga() const;
    double getPromedioBusquedaExitosa() const;
};

TablaEncadenamiento::TablaEncadenamiento(int m, int hashMode){
    this->m= m;
    this->n= 0;
    this->colisiones= 0;
    this->hashMode= hashMode;
    table.resize(m);
}

int TablaEncadenamiento::hashFunction(const string& matricula) const{
    if(hashMode == 1){
        // polinomial base 31 con la A
        unsigned long long h= 0;
        for(int i= 0; i<(int)matricula.size(); i++){
            h= (h * 31 + (unsigned char)matricula[i]) % m;
        }
        return (int)h;
    }

    unsigned long long num= 0;
    if(matricula.size() > 1){
        num= stoull(matricula.substr(1));
    }

    if(hashMode == 2){
        // Knuth + xorshift
        unsigned long long h= num * 2654435761ULL;
        h^= (h >> 16);
        return (int)(h % m);
    }

    return (int)(num % m);
}

bool TablaEncadenamiento::insertar(const string& matricula, int& casilla, int& comparaciones){
    comparaciones= 0;
    casilla= hashFunction(matricula);

    for(auto it= table[casilla].begin(); it != table[casilla].end(); ++it){
        comparaciones++;
        if(*it == matricula){
            return false;
        }
    }

    if(!table[casilla].empty()){
        colisiones++;
    }
    table[casilla].push_back(matricula);
    n++;
    return true;
}

bool TablaEncadenamiento::insertar(const string& matricula){
    int casilla= -1;
    int comps= 0;
    return insertar(matricula, casilla, comps);
}

bool TablaEncadenamiento::buscar(const string& matricula, int& comparaciones) const{
    comparaciones= 0;
    int casilla= hashFunction(matricula);

    for(auto it= table[casilla].begin(); it != table[casilla].end(); ++it){
        comparaciones++;
        if(*it == matricula){
            return true;
        }
    }
    return false;
}

bool TablaEncadenamiento::eliminar(const string& matricula){
    int casilla= hashFunction(matricula);
    for(auto it= table[casilla].begin(); it != table[casilla].end(); ++it){
        if(*it == matricula){
            table[casilla].erase(it);
            n--;
            return true;
        }
    }
    return false;
}

void TablaEncadenamiento::rehash(int nuevoM){
    vector<list<string>> oldTable= table;
    int oldM= m;

    m= nuevoM;
    n= 0;
    colisiones= 0;
    table.clear();
    table.resize(m);

    for(int i= 0; i<oldM; i++){
        for(auto it= oldTable[i].begin(); it != oldTable[i].end(); ++it){
            insertar(*it);
        }
    }
}

void TablaEncadenamiento::imprimir(ostream& out) const{
    for(int i= 0; i<m; i++){
        out<<"["<<i<<"] ";
        if(table[i].empty()){
            out<<"-";
        }else{
            int count= 0;
            int total= (int)table[i].size();
            for(auto it= table[i].begin(); it != table[i].end(); ++it){
                out<<*it;
                if(count < total - 1){
                    out<<" -> ";
                }
                count++;
            }
        }
        out<<endl;
    }
}

int TablaEncadenamiento::getCasillasVacias() const{
    int vacias= 0;
    for(int i= 0; i<m; i++){
        if(table[i].empty()){
            vacias++;
        }
    }
    return vacias;
}

int TablaEncadenamiento::getListaMasLarga() const{
    int maxLen= 0;
    for(int i= 0; i<m; i++){
        if((int)table[i].size() > maxLen){
            maxLen= (int)table[i].size();
        }
    }
    return maxLen;
}

double TablaEncadenamiento::getPromedioBusquedaExitosa() const{
    if(n == 0) return 0.0;
    long long totalComps= 0;
    for(int i= 0; i<m; i++){
        for(auto it= table[i].begin(); it != table[i].end(); ++it){
            int comps= 0;
            buscar(*it, comps);
            totalComps+= comps;
        }
    }
    return (double)totalComps / n;
}

void TablaEncadenamiento::imprimirEstadisticas(ostream& out) const{
    out<<"n: "<<n<<endl;
    out<<"m: "<<m<<endl;
    out<<"Factor de carga (alpha): "<<getAlpha()<<endl;
    out<<"Casillas vacias: "<<getCasillasVacias()<<endl;
    out<<"Colisiones: "<<colisiones<<endl;
    out<<"Lista mas larga: "<<getListaMasLarga()<<endl;
    out<<"Promedio comparaciones busqueda exitosa: "<<getPromedioBusquedaExitosa()<<endl;
}

#endif