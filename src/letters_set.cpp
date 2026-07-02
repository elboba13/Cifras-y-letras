#include "letters_set.h"

//Métodos
LettersSet::LettersSet(const string &filename) {
    std::ifstream file(filename);

    if (!file)
        cerr  << "Error al abrir el archivo";

    file >> *this;     // Llamamos a nuestra sobrecarga de operador
}

LettersSet:: LettersSet(){
    charSet.clear();
}

void LettersSet:: insert(char letra, const LetterInfo &info){
    charSet[letra]=info;
}

void LettersSet:: erase(char letra){
    charSet.erase(letra);
}

int LettersSet:: size() const{
    return charSet.size();
}
  
bool LettersSet::contains(char letra) const{
    return charSet.find(letra) != charSet.end();
}

  
LetterInfo LettersSet::get(char letra) const {
    auto it = charSet.find(letra);
    if (it != charSet.end()){
       return it->second;
    }

    // Si no existe, devolvemos vacio
    return LetterInfo();
}


int LettersSet:: score(const string &palabra)const{
    int puntos=0;
   
    for (int i=0; i < palabra.size(); ++i){
       char c = palabra[i];
       auto it = charSet.find(c);
       if (it != charSet.end()){
           puntos += it->second.score;
       }
    }
    return puntos;
}

map<char,int> LettersSet:: summary() const{
    map<char,int> freqs;
   
    for(auto it=charSet.begin(); it != charSet.end(); ++it){
        char letra=it->first;
        int frecuencia=it->second.repetitions;
        freqs[letra]=frecuencia;
    }
    return freqs;
}

istream& operator>>(std::istream& is, LettersSet& ls){
    ls.charSet.clear();

    string header;
    getline(is, header);   // Saltar cabecera

    char letra;
    int cantidad, puntos;

    while (is >> letra >> cantidad >> puntos) {
        LetterInfo info= LetterInfo(cantidad,puntos);
        ls.insert(letra,info);
    }

    return is;
}

