#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "TablaEncadenamiento.h"
#include "TablaSondeoLineal.h"

using namespace std;

string limpiarLinea(const string& s){
    int inicio= 0;
    while(inicio < (int)s.size() && (s[inicio] == ' ' || s[inicio] == '\t' || s[inicio] == '\r' || s[inicio] == '\n')){
        inicio++;
    }
    int fin= (int)s.size() - 1;
    while(fin >= inicio && (s[fin] == ' ' || s[fin] == '\t' || s[fin] == '\r' || s[fin] == '\n')){
        fin--;
    }
    if(inicio > fin) return "";
    return s.substr(inicio, fin - inicio + 1);
}

vector<string> leerMatriculas(const string& filename){
    vector<string> lista;
    ifstream file(filename);
    if(!file.is_open()){
        cout<<"No se pudo abrir "<<filename<<endl;
        return lista;
    }

    string linea;
    bool primera= true;
    while(getline(file, linea)){
        // quitar BOM si el csv lo trae
        if(primera && linea.size() >= 3 &&
           (unsigned char)linea[0] == 0xEF && (unsigned char)linea[1] == 0xBB && (unsigned char)linea[2] == 0xBF){
            linea= linea.substr(3);
        }
        primera= false;

        string mat= limpiarLinea(linea);
        if(!mat.empty()){
            lista.push_back(mat);
        }
    }
    return lista;
}

void logEnc(const string& texto, ofstream& outEnc){
    cout<<texto<<endl;
    outEnc<<texto<<endl;
}

void logSon(const string& texto, ofstream& outSon){
    cout<<texto<<endl;
    outSon<<texto<<endl;
}

int main(){
    vector<string> matriculas= leerMatriculas("Students.csv");
    if(matriculas.empty()){
        return 1;
    }

    ofstream outEnc("encadenamiento.out");
    ofstream outSon("sondeo.out");

    TablaEncadenamiento tablaEnc(31, 0);
    TablaSondeoLineal tablaSon(31, false, 0);

    // paso 1: cargar csv
    for(int i= 0; i<(int)matriculas.size(); i++){
        tablaEnc.insertar(matriculas[i]);
        tablaSon.insertar(matriculas[i]);
    }

    logEnc("=== PASO 1: Cargar Students.csv con m = 31 (Encadenamiento) ===", outEnc);
    tablaEnc.imprimir(cout);
    tablaEnc.imprimir(outEnc);
    logEnc("\nEstadisticas Paso 1:", outEnc);
    tablaEnc.imprimirEstadisticas(cout);
    tablaEnc.imprimirEstadisticas(outEnc);

    logSon("\n=== PASO 1: Cargar Students.csv con m = 31 (Sondeo Lineal) ===", outSon);
    tablaSon.imprimir(cout);
    tablaSon.imprimir(outSon);
    logSon("\nEstadisticas Paso 1:", outSon);
    tablaSon.imprimirEstadisticas(cout);
    tablaSon.imprimirEstadisticas(outSon);

    // copia antes de borrar para probar sin lapidas en el paso 3
    TablaSondeoLineal tablaSinLapidas= tablaSon;

    // paso 2: bajas
    vector<string> bajas= {"A01287161", "A01287044", "A00844802"};
    for(int i= 0; i<(int)bajas.size(); i++){
        tablaEnc.eliminar(bajas[i]);
        tablaSon.eliminar(bajas[i]);
    }

    logEnc("\n=== PASO 2: Despues de bajas (Encadenamiento) ===", outEnc);
    tablaEnc.imprimir(cout);
    tablaEnc.imprimir(outEnc);

    logSon("\n=== PASO 2: Despues de bajas con lapidas (Sondeo Lineal) ===", outSon);
    tablaSon.imprimir(cout);
    tablaSon.imprimir(outSon);

    // paso 3: busquedas
    vector<string> busquedas= {
        "A01724225", "A00846007", "A00844457",
        "A00845422", "A00843645", "A01287161"
    };

    logEnc("\n=== PASO 3: Busquedas (Encadenamiento) ===", outEnc);
    for(int i= 0; i<(int)busquedas.size(); i++){
        int comps= 0;
        bool ok= tablaEnc.buscar(busquedas[i], comps);
        string msg= busquedas[i] + " -> " + (ok ? "Encontrada" : "No encontrada")
                  + " | comparaciones: " + to_string(comps);
        logEnc(msg, outEnc);
    }

    logSon("\n=== PASO 3: Busquedas con lapidas (Sondeo Lineal) ===", outSon);
    for(int i= 0; i<(int)busquedas.size(); i++){
        int pos= -1;
        int sondeos= 0;
        bool ok= tablaSon.buscar(busquedas[i], pos, sondeos);
        string msg= busquedas[i] + " -> " + (ok ? "Encontrada en [" + to_string(pos) + "]" : "No encontrada")
                  + " | sondeos: " + to_string(sondeos);
        logSon(msg, outSon);
    }

    tablaSinLapidas.setSinLapidas(true);
    for(int i= 0; i<(int)bajas.size(); i++){
        tablaSinLapidas.eliminar(bajas[i]);
    }

    logSon("\n=== PASO 3 (Extra): Busquedas en modo SIN LAPIDAS (Sondeo Lineal) ===", outSon);
    int fallosSinLapidas= 0;
    for(int i= 0; i<(int)busquedas.size(); i++){
        int pos= -1;
        int sondeos= 0;
        bool ok= tablaSinLapidas.buscar(busquedas[i], pos, sondeos);
        if(!ok && busquedas[i] != "A01287161"){
            fallosSinLapidas++;
        }
        string msg= busquedas[i] + " -> " + (ok ? "Encontrada en [" + to_string(pos) + "]" : "No encontrada")
                  + " | sondeos: " + to_string(sondeos);
        logSon(msg, outSon);
    }
    logSon("Matriculas inscritas que fallaron sin lapidas: " + to_string(fallosSinLapidas), outSon);

    // paso 4: altas
    vector<string> altas= {"A00846007", "A01700026", "A01287161", "A01700009"};

    logEnc("\n=== PASO 4: Altas (Encadenamiento) ===", outEnc);
    for(int i= 0; i<(int)altas.size(); i++){
        int casilla= -1;
        int comps= 0;
        bool ok= tablaEnc.insertar(altas[i], casilla, comps);
        string msg= altas[i] + " -> " + (ok ? "Insertada en [" + to_string(casilla) + "]" : "Rechazada (duplicada en [" + to_string(casilla) + "])")
                  + " | comparaciones: " + to_string(comps);
        logEnc(msg, outEnc);
    }

    logSon("\n=== PASO 4: Altas (Sondeo Lineal) ===", outSon);
    for(int i= 0; i<(int)altas.size(); i++){
        int casilla= -1;
        int sondeos= 0;
        bool ok= tablaSon.insertar(altas[i], casilla, sondeos);
        string msg= altas[i] + " -> " + (ok ? "Insertada en [" + to_string(casilla) + "]" : "Rechazada (duplicada en [" + to_string(casilla) + "])")
                  + " | sondeos: " + to_string(sondeos);
        logSon(msg, outSon);
    }

    // paso 5: estadisticas
    logEnc("\n=== PASO 5: Estadisticas (Encadenamiento) ===", outEnc);
    tablaEnc.imprimirEstadisticas(cout);
    tablaEnc.imprimirEstadisticas(outEnc);

    logSon("\n=== PASO 5: Estadisticas (Sondeo Lineal) ===", outSon);
    tablaSon.imprimirEstadisticas(cout);
    tablaSon.imprimirEstadisticas(outSon);

    // paso 6: rehash
    tablaEnc.rehash(67);
    tablaSon.rehash(67);

    logEnc("\n=== PASO 6: Rehash a m = 67 (Encadenamiento) ===", outEnc);
    tablaEnc.imprimir(cout);
    tablaEnc.imprimir(outEnc);
    logEnc("\nEstadisticas Paso 6:", outEnc);
    tablaEnc.imprimirEstadisticas(cout);
    tablaEnc.imprimirEstadisticas(outEnc);

    logSon("\n=== PASO 6: Rehash a m = 67 (Sondeo Lineal) ===", outSon);
    tablaSon.imprimir(cout);
    tablaSon.imprimir(outSon);
    logSon("\nEstadisticas Paso 6:", outSon);
    tablaSon.imprimirEstadisticas(cout);
    tablaSon.imprimirEstadisticas(outSon);

    outEnc.close();
    outSon.close();

    // tabla comparativa de hashes sin bajas
    cout<<"\n=== TABLA COMPARATIVA DE FUNCIONES HASH (SIN BAJAS) ==="<<endl;
    string nombresFunc[3]= {
        "h(k) = numero mod m",
        "Polinomial base 31 (con la A)",
        "La tuya (Knuth + xorshift)"
    };
    int tamanos[2]= {31, 67};

    for(int f= 0; f<3; f++){
        for(int t= 0; t<2; t++){
            int mVal= tamanos[t];
            TablaEncadenamiento eTest(mVal, f);
            TablaSondeoLineal sTest(mVal, false, f);
            for(int i= 0; i<(int)matriculas.size(); i++){
                eTest.insertar(matriculas[i]);
                sTest.insertar(matriculas[i]);
            }
            cout<<nombresFunc[f]<<" | m="<<mVal
                <<" | Vacias (Enc/Son): "<<eTest.getCasillasVacias()<<"/"<<sTest.getCasillasVacias()
                <<" | Lista mas larga: "<<eTest.getListaMasLarga()
                <<" | Bloque mas largo: "<<sTest.getBloqueMasLargo()<<endl;
        }
    }

    return 0;
}