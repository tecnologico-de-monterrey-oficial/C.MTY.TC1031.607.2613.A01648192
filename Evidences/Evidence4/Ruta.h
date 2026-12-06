#ifndef RUTA_H
#define RUTA_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include "HashTable.h"
#include "Graph.h"

using namespace std;

struct Ruta{
    string origen;
    string destino;
    bool hasTrain;
    int trainTime;
    int trainDist;
    bool hasCar;
    int carTime;
    int carDist;
};

string trimString(const string& s){
    int start= 0;
    while(start < (int)s.size() && (s[start] == ' ' || s[start] == '\t' || s[start] == '\r' || s[start] == '\n')){
        start++;
    }
    int end= (int)s.size() - 1;
    while(end >= start && (s[end] == ' ' || s[end] == '\t' || s[end] == '\r' || s[end] == '\n')){
        end--;
    }
    if(start > end) return "";
    return s.substr(start, end - start + 1);
}

string normalizeCity(const string& input){
    string s= trimString(input);
    string out= "";
    int i= 0;
    while(i < (int)s.size()){
        unsigned char c= (unsigned char)s[i];
        if(c < 0x80){
            if(c >= 'A' && c <= 'Z'){
                out+= (char)(c + ('a' - 'A'));
            }else{
                out+= (char)c;
            }
            i++;
        }else if(c == 0xC3 && i + 1 < (int)s.size()){
            unsigned char c2= (unsigned char)s[i + 1];
            if((c2 >= 0x80 && c2 <= 0x85) || (c2 >= 0xA0 && c2 <= 0xA5)) out+= 'a';
            else if(c2 == 0x86 || c2 == 0xA6) out+= "ae";
            else if(c2 == 0x87 || c2 == 0xA7) out+= 'c';
            else if((c2 >= 0x88 && c2 <= 0x8B) || (c2 >= 0xA8 && c2 <= 0xAB)) out+= 'e';
            else if((c2 >= 0x8C && c2 <= 0x8F) || (c2 >= 0xAC && c2 <= 0xAF)) out+= 'i';
            else if(c2 == 0x90 || c2 == 0xB0) out+= 'd';
            else if(c2 == 0x91 || c2 == 0xB1) out+= 'n';
            else if((c2 >= 0x92 && c2 <= 0x96) || c2 == 0x98 || (c2 >= 0xB2 && c2 <= 0xB6) || c2 == 0xB8) out+= 'o';
            else if((c2 >= 0x99 && c2 <= 0x9C) || (c2 >= 0xB9 && c2 <= 0xBC)) out+= 'u';
            else if(c2 == 0x9D || c2 == 0xBD || c2 == 0xBF) out+= 'y';
            else if(c2 == 0x9E || c2 == 0xBE) out+= "th";
            else if(c2 == 0x9F) out+= "ss";
            i+= 2;
        }else if(c == 0xC4 && i + 1 < (int)s.size()){
            unsigned char c2= (unsigned char)s[i + 1];
            if(c2 >= 0x80 && c2 <= 0x85) out+= 'a';
            else if(c2 >= 0x86 && c2 <= 0x8D) out+= 'c';
            else if(c2 >= 0x8E && c2 <= 0x91) out+= 'd';
            else if(c2 >= 0x92 && c2 <= 0x9B) out+= 'e';
            else if(c2 >= 0x9C && c2 <= 0xA3) out+= 'g';
            else if(c2 >= 0xA4 && c2 <= 0xA7) out+= 'h';
            else if(c2 >= 0xA8 && c2 <= 0xB1) out+= 'i';
            else if(c2 == 0xB2 || c2 == 0xB3) out+= "ij";
            else if(c2 == 0xB4 || c2 == 0xB5) out+= 'j';
            else if(c2 == 0xB6 || c2 == 0xB7) out+= 'k';
            else if(c2 >= 0xB9 && c2 <= 0xBF) out+= 'l';
            i+= 2;
        }else if(c == 0xC5 && i + 1 < (int)s.size()){
            unsigned char c2= (unsigned char)s[i + 1];
            if(c2 >= 0x80 && c2 <= 0x82) out+= 'l';
            else if(c2 >= 0x83 && c2 <= 0x8B) out+= 'n';
            else if(c2 >= 0x8C && c2 <= 0x91) out+= 'o';
            else if(c2 == 0x92 || c2 == 0x93) out+= "oe";
            else if(c2 >= 0x94 && c2 <= 0x99) out+= 'r';
            else if(c2 >= 0x9A && c2 <= 0xA1) out+= 's';
            else if(c2 >= 0xA2 && c2 <= 0xA7) out+= 't';
            else if(c2 >= 0xA8 && c2 <= 0xB3) out+= 'u';
            else if(c2 == 0xB4 || c2 == 0xB5) out+= 'w';
            else if(c2 >= 0xB6 && c2 <= 0xB8) out+= 'y';
            else if(c2 >= 0xB9 && c2 <= 0xBE) out+= 'z';
            i+= 2;
        }else if(c == 0xC8 && i + 1 < (int)s.size()){
            unsigned char c2= (unsigned char)s[i + 1];
            if(c2 >= 0x98 && c2 <= 0x9B) out+= 's';
            else if(c2 >= 0x9C && c2 <= 0x9F) out+= 't';
            i+= 2;
        }else{
            out+= (char)c;
            i++;
        }
    }
    return out;
}

vector<string> splitCSVLine(const string& line){
    vector<string> fields;
    string current= "";
    for(int i= 0; i<(int)line.size(); i++){
        if(line[i] == ','){
            fields.push_back(trimString(current));
            current= "";
        }else{
            current+= line[i];
        }
    }
    fields.push_back(trimString(current));
    return fields;
}

bool parseTimeMinutes(const string& str, int& totalMinutes){
    int colonPos= -1;
    for(int i= 0; i<(int)str.size(); i++){
        if(str[i] == ':'){
            if(colonPos != -1) return false;
            colonPos= i;
        }
    }
    if(colonPos <= 0) return false;

    string hStr= str.substr(0, colonPos);
    string mStr= str.substr(colonPos + 1);
    if(mStr.size() != 2) return false;

    for(int i= 0; i<(int)hStr.size(); i++){
        if(hStr[i] < '0' || hStr[i] > '9') return false;
    }
    for(int i= 0; i<(int)mStr.size(); i++){
        if(mStr[i] < '0' || mStr[i] > '9') return false;
    }

    int hours= 0;
    int mins= 0;
    try{
        hours= stoi(hStr);
        mins= stoi(mStr);
    }catch(...){
        return false;
    }
    if(mins < 0 || mins > 59) return false;

    totalMinutes= hours * 60 + mins;
    return true;
}

bool parsePositiveInt(const string& str, int& val){
    if(str.empty()) return false;
    for(int i= 0; i<(int)str.size(); i++){
        if(str[i] < '0' || str[i] > '9') return false;
    }
    try{
        val= stoi(str);
    }catch(...){
        return false;
    }
    return val > 0;
}

string formatMinutes(int totalMinutes){
    int h= totalMinutes / 60;
    int m= totalMinutes % 60;
    return to_string(h) + ":" + (m < 10 ? "0" : "") + to_string(m);
}

void loadCSV(const string& filename, vector<Ruta>& rutas, HashTable& cityTable, Graph& graph){
    ifstream file(filename);
    if(!file.is_open()){
        cout<<"No se pudo abrir el archivo: "<<filename<<endl;
        return;
    }

    string line;
    int lineNumber= 0;
    int readRows= 0;
    int validRows= 0;
    int discardedRows= 0;

    if(getline(file, line)){
        lineNumber++;
    }

    while(getline(file, line)){
        lineNumber++;
        if(lineNumber == 2 && line.size() >= 3 &&
           (unsigned char)line[0] == 0xEF && (unsigned char)line[1] == 0xBB && (unsigned char)line[2] == 0xBF){
            line= line.substr(3);
        }

        if(trimString(line).empty()){
            readRows++;
            discardedRows++;
            cout<<"Linea "<<lineNumber<<" descartada: renglon vacio"<<endl;
            continue;
        }

        readRows++;
        vector<string> fields= splitCSVLine(line);
        if((int)fields.size() != 6){
            discardedRows++;
            cout<<"Linea "<<lineNumber<<" descartada: no tiene exactamente 6 campos"<<endl;
            continue;
        }

        string cityA= fields[0];
        string cityB= fields[1];
        string normA= normalizeCity(cityA);
        string normB= normalizeCity(cityB);

        if(cityA.empty() || cityB.empty() || normA == normB){
            discardedRows++;
            cout<<"Linea "<<lineNumber<<" descartada: ciudad origen o destino vacia, o son la misma ciudad"<<endl;
            continue;
        }

        bool trainEmpty= fields[2].empty() && fields[3].empty();
        bool carEmpty= fields[4].empty() && fields[5].empty();

        if(trainEmpty && carEmpty){
            discardedRows++;
            cout<<"Linea "<<lineNumber<<" descartada: vienen vacios los datos de tren y de carro"<<endl;
            continue;
        }

        bool hasTrain= false;
        int trainTime= -1;
        int trainDist= -1;
        if(!trainEmpty){
            if(fields[2].empty() || fields[3].empty() ||
               !parseTimeMinutes(fields[2], trainTime) || !parsePositiveInt(fields[3], trainDist)){
                discardedRows++;
                cout<<"Linea "<<lineNumber<<" descartada: datos de tren invalidos"<<endl;
                continue;
            }
            hasTrain= true;
        }

        bool hasCar= false;
        int carTime= -1;
        int carDist= -1;
        if(!carEmpty){
            if(fields[4].empty() || fields[5].empty() ||
               !parseTimeMinutes(fields[4], carTime) || !parsePositiveInt(fields[5], carDist)){
                discardedRows++;
                cout<<"Linea "<<lineNumber<<" descartada: datos de carro invalidos"<<endl;
                continue;
            }
            hasCar= true;
        }

        int idxA= cityTable.search(normA);
        int idxB= cityTable.search(normB);
        if(idxA != -1 && idxB != -1 && graph.hasEdge(idxA, idxB)){
            discardedRows++;
            cout<<"Linea "<<lineNumber<<" descartada: conexion duplicada ("<<cityA<<" -> "<<cityB<<")"<<endl;
            continue;
        }

        if(idxA == -1){
            idxA= graph.addVertex(cityA, normA);
            cityTable.insert(normA, idxA);
        }
        if(idxB == -1){
            idxB= graph.addVertex(cityB, normB);
            cityTable.insert(normB, idxB);
        }

        Ruta r;
        r.origen= cityA;
        r.destino= cityB;
        r.hasTrain= hasTrain;
        r.trainTime= trainTime;
        r.trainDist= trainDist;
        r.hasCar= hasCar;
        r.carTime= carTime;
        r.carDist= carDist;
        rutas.push_back(r);

        graph.addEdge(idxA, idxB, hasTrain, trainTime, trainDist, hasCar, carTime, carDist);
        validRows++;
    }

    cout<<"\nResumen de carga:"<<endl;
    cout<<"Renglones leidos: "<<readRows<<endl;
    cout<<"Renglones validos: "<<validRows<<endl;
    cout<<"Renglones descartados: "<<discardedRows<<endl;
    cout<<"Numero de ciudades: "<<graph.getNumVertices()<<endl;
    cout<<"\nEstadisticas de la tabla hash:"<<endl;
    cityTable.printStats();
}

#endif