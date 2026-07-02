#ifndef __SOLVER_H__
#define __SOLVER_H__

#include <string>
#include <utility>
#include <vector>

#include "letters_set.h"
#include "dictionary.h"

using namespace std;

/**
  @brief Cuenta cuántas veces aparece cada letra en una palabra.
  @param palabra Palabra a analizar.
  @return Mapa letra → frecuencia.
*/
map<char,int> contar_letras(const string &palabra);

/**
  @brief Calcula la frecuencia de cada letra en un vector de letras.
  @param letters Vector de caracteres.
  @return Mapa letra → frecuencia.
*/
map<char,int> freqs(const vector<char> &letters);


/**
  @class Solver
  @brief Encuentra las mejores soluciones posibles según las reglas del juego.

  Dada una instancia de Dictionary y otra de LettersSet, permite obtener
  las palabras válidas que pueden formarse con un conjunto de letras dado.
  Las soluciones pueden ser:
  
  - las de mayor longitud, o  
  - las de mayor puntuación, según el modo de juego.
*/
class Solver {
private:
    Dictionary dictionary;      // Diccionario de palabras
    LettersSet letters_set;     // Conjunto de letras con puntuaciones y cantidades

public:
    /**
      @brief Constructor.
      @param d Diccionario sobre el que buscar soluciones.
      @param ls Conjunto de letras con sus puntuaciones.
    */
    Solver(Dictionary d, LettersSet ls);

    /**
      @brief Obtiene todas las palabras óptimas que pueden formarse.
      
      @param available_letters Letras disponibles para formar palabras.
      @param score_game Si es true, se optimiza por puntuación;
                        si es false, se optimiza por longitud.
                        
      @return Vector con todas las palabras óptimas (puede devolver varias).
    */
    vector<string> getSolutions(const vector<char> &available_letters, bool score_game);
};

#endif

