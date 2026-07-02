#include <fstream>
#include <iostream>
#include <cmath>
#include "dictionary.h"
#include "letters_set.h"

using namespace std;

// Compilar desde PRACTICA FINAL
//g++ -std=c++11 -Iinclude     src/dictionary.cpp     src/letters_set.cpp     src/cantidad_letras.cpp     -o cantidad_letras

//Ejecutar: ./cantidad_letras data/diccionario.txt data/letras.txt salida.txt
int main(int argc, char *argv[])
{
  if(argc != 4){
    cout << "Los parametros son: " << endl;
    cout << "1.- El fichero con el diccionario" << endl;
    cout << "2.- El fichero con las letras" << endl;
    cout << "3.- El fichero de salida"<<endl;
    return 0;
  }
  string fich_dic=argv[1];
  string fich_ls=argv[2];
  string out= "resultados/";							// Ruta donde guardamos el fichero
  string fich_salida= out + argv[3];
  LettersSet ls= LettersSet(fich_ls);
  
  Dictionary d;
  ifstream fdic(fich_dic);

  if (!fdic) {
    cerr << "No se pudo abrir " << fich_dic << endl;
    return 1;
  }

  fdic >> d;   // usamos el operator>> que ya tienes implementado

  
  double min= INFINITY;
  int totales = d.getTotalLetters();
  map<char,int> freqs;								//Mapa para las frecuencias
  map<char,double> porcentajes;							//Mapa para los porcentajes
  
  for(auto it=ls.begin(); it != ls.end(); ++it){				//Recorremos todas las letras
  	char letra=it->first;
  	int encontrados=d.getOcurrences(letra);
  	double porcentaje= (double)encontrados/totales;				//Casting para generar bien la división
  	porcentajes[letra]=porcentaje;
  	freqs[letra]=encontrados;
  	
  	if(min > porcentaje && porcentaje > 0){					//Actualizamos min
  		min=porcentaje;
  	}
  	
  }
  
  double min_log=-log10(min);
  
  //Escribimos salida
  ofstream fout(fich_salida);
    if (!fout){
        cerr << "No se pudo abrir " << fich_salida << endl;
        return 1;
    }
    
    fout << "#Letra" << " " << "Cantidad" << " " << "Puntos" << "\n";		//Insertamos cabecera 
    for(auto it=ls.begin(); it != ls.end(); ++it){				//Recorremos letra a letra e insertamos
    	char letra=it->first;
    	int apariciones_actual=freqs[letra];
    	double porct_actual=porcentajes[letra];
    	int puntos=0;
    	if(min_log > 0 && apariciones_actual >0){
                double valor = pow(10, -log10(porct_actual) / min_log);  
    		puntos=valor;
    	}
    	
    	
    	fout << letra << " " << apariciones_actual << " " << puntos << "\n";	//Insertamos en el fichero
    }

    fout.close();								//Cerramos

}
