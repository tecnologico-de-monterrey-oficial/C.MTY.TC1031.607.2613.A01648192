#ifndef TABLASONDEOLINEAL_H
#define TABLASONDEOLINEAL_H

#include <iostream>
#include <vector>
#include <string>

using namespace std;

enum EstadoCasilla{
    VACIA,
    OCUPADA,
    BORRADA
};

struct Casilla{
    string matricula;
    EstadoCasilla estado;
    int hOriginal;

    Casilla(): matricula(""), estado(VACIA), hOriginal(-1){}
};

class TablaSondeoLineal{
private:
    vector<Casilla> table;
    int m;
    int n;
    int colisiones;
    bool sinLapidas;
    int hashMode;

    int hashFunction(const string& matricula) const;

public:
    TablaSondeoLineal(int m= 31, bool sinLapidas= false, int hashMode= 0);
    void setSinLapidas(bool modo) { sinLapidas= modo; }
    bool insertar(const string& matricula, int& casillaFinal, int& sondeos);
    bool insertar(const string& matricula);
    bool buscar(const string& matricula, int& casillaEncontrada, int& sondeos) const;
    bool eliminar(const string& matricula);
    void rehash(int nuevoM);
    void imprimir(ostream& out= cout) const;
    void imprimirEstadisticas(ostream& out= cout) const;

    int getM() const { return m; }
    int getN() const { return n; }
    double getAlpha() const { return (double)n / m; }
    int getCasillasVacias() const;
    int getCasillasBorradas() const;
    int getColisiones() const { return colisiones; }
    int getBloqueMasLargo() const;
    double getPromedioBusquedaExitosa() const;
};

TablaSondeoLineal::TablaSondeoLineal(int m, bool sinLapidas, int hashMode){
    this->m= m;
    this->n= 0;
    this->colisiones= 0;
    this->sinLapidas= sinLapidas;
    this->hashMode= hashMode;
    table.resize(m);
}

int TablaSondeoLineal::hashFunction(const string& matricula) const{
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

bool TablaSondeoLineal::insertar(const string& matricula, int& casillaFinal, int& sondeos){
    sondeos= 0;
    casillaFinal= -1;
    int h= hashFunction(matricula);
    int primeraBorrada= -1;

    // guardar la primera lapida pero seguir hasta VACIA para no duplicar
    for(int paso= 0; paso<m; paso++){
        int idx= (h + paso) % m;
        sondeos++;

        if(table[idx].estado == OCUPADA){
            if(table[idx].matricula == matricula){
                casillaFinal= idx;
                return false;
            }
        }else if(table[idx].estado == BORRADA){
            if(primeraBorrada == -1){
                primeraBorrada= idx;
            }
        }else{
            int destino= (primeraBorrada != -1) ? primeraBorrada : idx;
            if(destino != h){
                colisiones++;
            }
            table[destino].matricula= matricula;
            table[destino].estado= OCUPADA;
            table[destino].hOriginal= h;
            n++;
            casillaFinal= destino;
            return true;
        }
    }

    if(primeraBorrada != -1){
        if(primeraBorrada != h){
            colisiones++;
        }
        table[primeraBorrada].matricula= matricula;
        table[primeraBorrada].estado= OCUPADA;
        table[primeraBorrada].hOriginal= h;
        n++;
        casillaFinal= primeraBorrada;
        return true;
    }

    return false;
}

bool TablaSondeoLineal::insertar(const string& matricula){
    int casilla= -1;
    int sondeos= 0;
    return insertar(matricula, casilla, sondeos);
}

bool TablaSondeoLineal::buscar(const string& matricula, int& casillaEncontrada, int& sondeos) const{
    sondeos= 0;
    casillaEncontrada= -1;
    int h= hashFunction(matricula);

    for(int paso= 0; paso<m; paso++){
        int idx= (h + paso) % m;
        sondeos++;

        if(table[idx].estado == VACIA){
            return false;
        }
        if(table[idx].estado == OCUPADA && table[idx].matricula == matricula){
            casillaEncontrada= idx;
            return true;
        }
    }
    return false;
}

bool TablaSondeoLineal::eliminar(const string& matricula){
    int idx= -1;
    int sondeos= 0;
    if(buscar(matricula, idx, sondeos)){
        table[idx].matricula= "";
        table[idx].hOriginal= -1;
        if(sinLapidas){
            table[idx].estado= VACIA;
        }else{
            table[idx].estado= BORRADA;
        }
        n--;
        return true;
    }
    return false;
}

void TablaSondeoLineal::rehash(int nuevoM){
    vector<Casilla> oldTable= table;
    int oldM= m;

    m= nuevoM;
    n= 0;
    colisiones= 0;
    table.clear();
    table.resize(m);

    for(int i= 0; i<oldM; i++){
        if(oldTable[i].estado == OCUPADA){
            insertar(oldTable[i].matricula);
        }
    }
}

void TablaSondeoLineal::imprimir(ostream& out) const{
    for(int i= 0; i<m; i++){
        out<<"["<<i<<"] ";
        if(table[i].estado == VACIA){
            out<<"VACIA";
        }else if(table[i].estado == BORRADA){
            out<<"BORRADA";
        }else{
            out<<table[i].matricula<<" (h="<<table[i].hOriginal<<")";
        }
        out<<endl;
    }
}

int TablaSondeoLineal::getCasillasVacias() const{
    int vacias= 0;
    for(int i= 0; i<m; i++){
        if(table[i].estado == VACIA){
            vacias++;
        }
    }
    return vacias;
}

int TablaSondeoLineal::getCasillasBorradas() const{
    int borradas= 0;
    for(int i= 0; i<m; i++){
        if(table[i].estado == BORRADA){
            borradas++;
        }
    }
    return borradas;
}

int TablaSondeoLineal::getBloqueMasLargo() const{
    if(getCasillasVacias() == 0) return m;

    int maxBloque= 0;
    for(int start= 0; start<m; start++){
        if(table[start].estado == VACIA){
            int len= 0;
            for(int step= 1; step<m; step++){
                int idx= (start + step) % m;
                if(table[idx].estado != VACIA){
                    len++;
                }else{
                    if(len > maxBloque) maxBloque= len;
                    len= 0;
                }
            }
            if(len > maxBloque) maxBloque= len;
            break;
        }
    }
    return maxBloque;
}

double TablaSondeoLineal::getPromedioBusquedaExitosa() const{
    if(n == 0) return 0.0;
    long long totalSondeos= 0;
    for(int i= 0; i<m; i++){
        if(table[i].estado == OCUPADA){
            int pos= -1;
            int sondeos= 0;
            buscar(table[i].matricula, pos, sondeos);
            totalSondeos+= sondeos;
        }
    }
    return (double)totalSondeos / n;
}

void TablaSondeoLineal::imprimirEstadisticas(ostream& out) const{
    out<<"n: "<<n<<endl;
    out<<"m: "<<m<<endl;
    out<<"Factor de carga (alpha): "<<getAlpha()<<endl;
    out<<"Casillas vacias: "<<getCasillasVacias()<<endl;
    out<<"Casillas BORRADAS: "<<getCasillasBorradas()<<endl;
    out<<"Colisiones: "<<colisiones<<endl;
    out<<"Bloque ocupado/borrado mas largo: "<<getBloqueMasLargo()<<endl;
    out<<"Promedio sondeos busqueda exitosa: "<<getPromedioBusquedaExitosa()<<endl;
}

#endif