#ifndef REGISTROS_H
#define REGISTROS_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cstdint>
#include <cctype>

using namespace std;

struct IPv4{
    string text;
    uint32_t numeric;

    IPv4() : text("0.0.0.0"), numeric(0) {}
    IPv4(string t, uint32_t num) : text(t), numeric(num) {}

    bool operator<(const IPv4& other) const{ return numeric < other.numeric; }
    bool operator>(const IPv4& other) const{ return numeric > other.numeric; }
    bool operator==(const IPv4& other) const{ return numeric == other.numeric; }
    bool operator!=(const IPv4& other) const{ return numeric != other.numeric; }

    friend ostream& operator<<(ostream& os, const IPv4& ip){
        os<<ip.text;
        return os;
    }
};

struct Registro{
    string month;
    int monthNum;
    int day;
    int year;
    string time;
    int timeSeconds;
    IPv4 ip;
    string message;

    Registro() : month(""), monthNum(0), day(0), year(0), time(""), timeSeconds(0), ip(), message("") {}

    int dateKey() const{
        return year * 10000 + monthNum * 100 + day;
    }

    //orden: ip numerica -> fecha -> hora -> mensaje
    bool operator<(const Registro& other) const{
        if(ip != other.ip) return ip < other.ip;
        if(dateKey() != other.dateKey()) return dateKey() < other.dateKey();
        if(timeSeconds != other.timeSeconds) return timeSeconds < other.timeSeconds;
        return message < other.message;
    }

    bool operator>(const Registro& other) const{
        return other < *this;
    }

    bool operator==(const Registro& other) const{
        return ip == other.ip && dateKey() == other.dateKey() &&
               timeSeconds == other.timeSeconds && message == other.message;
    }

    friend ostream& operator<<(ostream& os, const Registro& r){
        os<<r.month<<" "<<r.day<<" "<<r.year<<" "<<r.time<<" "<<r.ip.text<<" "<<r.message;
        return os;
    }
};

struct InvalidRecord{
    int position;
    string reason;
};

inline string trimStr(const string& s){
    size_t start= 0;
    while(start < s.size() && isspace(static_cast<unsigned char>(s[start]))) start++;
    size_t end= s.size();
    while(end > start && isspace(static_cast<unsigned char>(s[end - 1]))) end--;
    return s.substr(start, end - start);
}

inline int monthToInt(const string& m){
    if(m == "Jan") return 1;
    if(m == "Feb") return 2;
    if(m == "Mar") return 3;
    if(m == "Apr") return 4;
    if(m == "May") return 5;
    if(m == "Jun") return 6;
    if(m == "Jul") return 7;
    if(m == "Aug") return 8;
    if(m == "Sep") return 9;
    if(m == "Oct") return 10;
    if(m == "Nov") return 11;
    if(m == "Dec") return 12;
    return 0;
}

inline bool isValidDate(int monthNum, int day, int year){
    if(year < 1 || year > 9999 || monthNum < 1 || monthNum > 12 || day < 1) return false;
    int maxDays= 31;
    if(monthNum == 4 || monthNum == 6 || monthNum == 9 || monthNum == 11){
        maxDays= 30;
    }else if(monthNum == 2){
        bool leap= (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        maxDays= leap ? 29 : 28;
    }
    return day <= maxDays;
}

inline bool parseTime(const string& t, int& totalSeconds){
    if(t.size() != 8 || t[2] != ':' || t[5] != ':') return false;
    for(int i= 0; i < 8; i++){
        if(i == 2 || i == 5) continue;
        if(!isdigit(static_cast<unsigned char>(t[i]))) return false;
    }
    int hh= stoi(t.substr(0, 2));
    int mm= stoi(t.substr(3, 2));
    int ss= stoi(t.substr(6, 2));
    if(hh < 0 || hh > 23 || mm < 0 || mm > 59 || ss < 0 || ss > 59) return false;
    totalSeconds= hh * 3600 + mm * 60 + ss;
    return true;
}

inline bool parseIPv4(const string& ipStr, IPv4& outIP){
    if(ipStr.empty() || ipStr.front() == '.' || ipStr.back() == '.') return false;

    vector<string> parts;
    string current= "";
    for(char c : ipStr){
        if(c == '.'){
            parts.push_back(current);
            current= "";
        }else if(isdigit(static_cast<unsigned char>(c))){
            current+= c;
        }else{
            return false;
        }
    }
    parts.push_back(current);
    if(parts.size() != 4) return false;

    uint32_t octets[4];
    for(int i= 0; i < 4; i++){
        if(parts[i].empty() || parts[i].size() > 3) return false;
        int val= stoi(parts[i]);
        if(val < 0 || val > 255) return false;
        octets[i]= static_cast<uint32_t>(val);
    }

    uint32_t numeric= (octets[0] << 24) | (octets[1] << 16) | (octets[2] << 8) | octets[3];
    outIP= IPv4(ipStr, numeric);
    return true;
}

inline void skipWS(const string& s, size_t& pos){
    while(pos < s.size() && isspace(static_cast<unsigned char>(s[pos]))) pos++;
}

inline bool readJsonString(const string& s, size_t& pos, string& out){
    if(pos >= s.size() || s[pos] != '"') return false;
    pos++;
    out= "";
    while(pos < s.size()){
        char c= s[pos++];
        if(c == '"') return true;
        if(c == '\\' && pos < s.size()){
            out+= s[pos++];
        }else{
            out+= c;
        }
    }
    return false;
}

inline bool parseStrictInt(const string& tok, int& outInt){
    if(tok.empty()) return false;
    size_t i= (tok[0] == '-' || tok[0] == '+') ? 1 : 0;
    if(i == tok.size()) return false;
    for(; i < tok.size(); i++){
        if(!isdigit(static_cast<unsigned char>(tok[i]))) return false;
    }
    try{
        outInt= stoi(tok);
        return true;
    }catch(...){
        return false;
    }
}

//leer y validar registros del json
inline bool loadLogsFromJson(const string& filename,
                             vector<Registro>& validRecords,
                             vector<InvalidRecord>& invalidRecords,
                             int& totalRead){
    ifstream file(filename);
    if(!file.is_open()) return false;

    stringstream buffer;
    buffer<<file.rdbuf();
    string content= buffer.str();
    file.close();

    validRecords.clear();
    invalidRecords.clear();
    totalRead= 0;

    size_t pos= 0;
    skipWS(content, pos);
    if(pos >= content.size() || content[pos] != '[') return false;
    pos++;

    while(pos < content.size()){
        skipWS(content, pos);
        if(pos >= content.size() || content[pos] == ']') break;
        if(content[pos] == ','){
            pos++;
            continue;
        }
        if(content[pos] != '{'){
            pos++;
            continue;
        }

        totalRead++;
        int currentPos= totalRead;
        pos++;

        bool hasMonth= false, hasDay= false, hasYear= false;
        bool hasTime= false, hasIp= false, hasMessage= false;
        bool monthOk= false, dayOk= false, yearOk= false;
        bool timeOk= false, ipOk= false, msgOk= false;

        string monthVal= "", timeVal= "", ipVal= "", msgVal= "";
        int dayVal= 0, yearVal= 0;
        bool syntaxError= false;

        while(pos < content.size()){
            skipWS(content, pos);
            if(pos < content.size() && content[pos] == '}'){
                pos++;
                break;
            }
            if(pos < content.size() && content[pos] == ','){
                pos++;
                continue;
            }

            string key;
            if(!readJsonString(content, pos, key)){
                syntaxError= true;
                while(pos < content.size() && content[pos] != '}') pos++;
                if(pos < content.size()) pos++;
                break;
            }

            skipWS(content, pos);
            if(pos >= content.size() || content[pos] != ':'){
                syntaxError= true;
                while(pos < content.size() && content[pos] != '}') pos++;
                if(pos < content.size()) pos++;
                break;
            }
            pos++;
            skipWS(content, pos);

            if(pos < content.size() && content[pos] == '"'){
                string strVal;
                if(!readJsonString(content, pos, strVal)){
                    syntaxError= true;
                    break;
                }
                if(key == "month"){ hasMonth= true; monthOk= true; monthVal= strVal; }
                else if(key == "day"){ hasDay= true; dayOk= false; }
                else if(key == "year"){ hasYear= true; yearOk= false; }
                else if(key == "time"){ hasTime= true; timeOk= true; timeVal= strVal; }
                else if(key == "ip"){ hasIp= true; ipOk= true; ipVal= strVal; }
                else if(key == "message"){ hasMessage= true; msgOk= true; msgVal= strVal; }
            }else{
                size_t litStart= pos;
                while(pos < content.size() && content[pos] != ',' && content[pos] != '}' &&
                      !isspace(static_cast<unsigned char>(content[pos]))){
                    pos++;
                }
                string lit= content.substr(litStart, pos - litStart);
                int num= 0;
                bool isInt= parseStrictInt(lit, num);

                if(key == "month"){ hasMonth= true; monthOk= false; }
                else if(key == "day"){ hasDay= true; dayOk= isInt; dayVal= num; }
                else if(key == "year"){ hasYear= true; yearOk= isInt; yearVal= num; }
                else if(key == "time"){ hasTime= true; timeOk= false; }
                else if(key == "ip"){ hasIp= true; ipOk= false; }
                else if(key == "message"){ hasMessage= true; msgOk= false; }
            }
        }

        if(syntaxError){
            invalidRecords.push_back({currentPos, "Error de sintaxis JSON"});
            continue;
        }
        if(!hasMonth || !hasDay || !hasYear || !hasTime || !hasIp || !hasMessage){
            invalidRecords.push_back({currentPos, "Campos faltantes"});
            continue;
        }
        if(!monthOk || !dayOk || !yearOk || !timeOk || !ipOk || !msgOk){
            invalidRecords.push_back({currentPos, "Tipo de dato invalido"});
            continue;
        }

        int mNum= monthToInt(monthVal);
        if(mNum == 0){
            invalidRecords.push_back({currentPos, "Mes invalido: " + monthVal});
            continue;
        }
        if(!isValidDate(mNum, dayVal, yearVal)){
            invalidRecords.push_back({currentPos, "Fecha imposible: " + monthVal + " " + to_string(dayVal) + " " + to_string(yearVal)});
            continue;
        }
        int tSec= 0;
        if(!parseTime(timeVal, tSec)){
            invalidRecords.push_back({currentPos, "Hora invalida: " + timeVal});
            continue;
        }
        IPv4 parsedIP;
        if(!parseIPv4(ipVal, parsedIP)){
            invalidRecords.push_back({currentPos, "IP mal formada: " + ipVal});
            continue;
        }
        if(trimStr(msgVal).empty()){
            invalidRecords.push_back({currentPos, "Mensaje vacio"});
            continue;
        }

        Registro reg;
        reg.month= monthVal;
        reg.monthNum= mNum;
        reg.day= dayVal;
        reg.year= yearVal;
        reg.time= timeVal;
        reg.timeSeconds= tSec;
        reg.ip= parsedIP;
        reg.message= msgVal;
        validRecords.push_back(reg);
    }

    return true;
}

#endif