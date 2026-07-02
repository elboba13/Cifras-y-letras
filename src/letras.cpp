#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <cstdlib>
#include "dictionary.h"
#include "letters_bag.h"
#include "letters_set.h"
#include "solver.h"

using namespace std;
//Compilar desde PRACTICA FINAL
// g++ -std=c++11 -Iinclude     src/dictionary.cpp     src/letters_set.cpp     src/letters_bag.cpp     src/solver.cpp     src/letras.cpp     -o letras
//Ejecutar: ./letras data/diccionario.txt data/letras.txt 8 L


//Función auxiliar para generar letras al azar
vector<char> random_letters(const LettersSet &ls, int n){
    vector<char> todas;

    //Guardamos todas las letras en un vector auxiliar
    for(auto it = ls.begin(); it != ls.end(); ++it){
        char letra = it->first;
        int rep = it->second.repetitions;

        for(int i=0; i<rep; i++){
            todas.push_back(letra);
        }
    }

    vector<char> res;
    for(int i=0; i < n && !todas.empty(); i++){
        int pos = rand() % todas.size();
        res.push_back(todas[pos]);
        todas.erase(todas.begin() + pos);	//Borramos la seleccionada
    }
    return res;
}


//Función auxiliar para imprimir arrays

template<typename T>
void print_array(const vector<T> &array){
    for(auto it=array.begin(); it != array.end(); ++it){
        cout << *it << " " ;
    }	
    cout << endl;
}


//Función auxiliar para obtener score según el modo
int get_score(const string &palabra,const LettersSet &ls ,bool points){
    if(points==true){
        return ls.score(palabra);
    }
    else{
	return palabra.size();
    }
}

//Función que compara las frecuencias de mi solución con las del conjunto de letras para ver si se puede formar o no
bool se_puede_formar(const string &palabra, const vector<char> &seleccionadas){
    map<char,int> freq_lista   = freqs(seleccionadas);		//Frecuencia de la lista de letras al azar
    map<char,int> freq_palabra = contar_letras(palabra);	//Frecuencia de mi palabra

    for(auto it = freq_palabra.begin(); it != freq_palabra.end(); ++it){
        char letra = it->first;
        int veces  = it->second;

        auto it2 = freq_lista.find(letra);
        if(it2 == freq_lista.end() || it2->second < veces)
            return false;   // falta esa letra o no hay suficientes
    }
    return true;
}
int main(int argc, char *argv[]){
    if(argc < 5){
        cerr << "Número de argumentos incorrecto.\n";
   	cerr << "Uso: " << argv[0] << " <diccionario> <letters.txt> <num_letras> <L|P>\n";
    	cerr << "Ejemplo: " << argv[0] << " spanish letras.txt 8 L\n";
  	return -1;
    }
    srand(time(NULL));
    string dic_file    = argv[1];
    string letras_file = argv[2];
    int num_letras     = stoi(argv[3]);
    char modo	     = *argv[4];
    bool score_game=false;
  
    if(modo != 'L' && modo != 'P'){
       cerr << "Modo incorrecto. Usa 'L' (longitud) o 'P' (puntuación)." << endl;
       return -1;
    }

    if(modo=='P'){
        score_game=true;
    }
  
    //Cargar diccionario VER IMPLEMENTACIÓN DE LOLA
    Dictionary dic;
    ifstream fdic(dic_file);
  
    if (!fdic) {
        cerr << "Error al abrir el diccionario: " << dic_file << endl;
        return -1;
    }
  
    fdic >> dic;


    cout << "Diccionario cargado con " << dic.size() << " palabras." << endl;

    // Cargar LettersSet
    LettersSet ls = LettersSet(letras_file); //Usamos constructor mediante fichero
  
    string jugar="S";
  
    //Crear solver
    Solver solver=Solver(dic,ls);
  
    while(jugar == "S" || jugar == "s"){
        vector <char> seleccionadas=random_letters(ls,num_letras);
  	
  	cout << "Las letras son: ";
  	print_array(seleccionadas);
  	
  	cout << "Dime tu solución: " << endl;
  	string sol;
  	cin >> sol;
  	int mi_score;
  	
  	if( !se_puede_formar(sol, seleccionadas) ){
    		cout << "La palabra \"" << sol << "\" NO se puede formar con esas letras." << endl;
    		mi_score = 0;
	} else {
    		mi_score = get_score(sol, ls, score_game);
    		cout << sol << " Puntuación: " << mi_score << endl;
	}
  	
  	
  	cout << "Mis soluciones son: " << endl;
  	vector <string> sols= solver.getSolutions(seleccionadas,score_game);
  	print_array(sols);
  	cout << endl;
  	
  	//Buscamos mejor solución
  	string mejor=sol;
  	int best_score=mi_score;
  	for(auto it=sols.begin(); it != sols.end(); ++it){
  	    int n_score=get_score(*it,ls,score_game);
  	    if(n_score > best_score){
  	        best_score=n_score;
  		mejor=*it;
  	    }
  	}
  	cout << "La mejor solución es: " << mejor << " Puntos: " << best_score << endl;
  	
  	cout << "¿Quiere seguir jugando?[S/N]: ";
  	cin >> jugar;
  	
    }

  
} 
