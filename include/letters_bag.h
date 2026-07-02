#ifndef __LETTERS_BAG_H__
#define __LETTERS_BAG_H__

#include "letters_set.h"
#include <vector>
#include <stdlib.h>
#include <time.h>

using namespace std;

/**
 @class LettersBag
 @brief Bolsa de letras usada en el juego de Letras.
 
 Esta clase almacena tantas veces una letra como indica una instancia de lettersSet
  
 La bolsa permite:
 - extraer letras aleatoriamente,
 - insertar nuevas letras,
 - eliminar una letra,
 - obtener el tamaño total,
 - vaciar la bolsa.
 
 Corresponde al TDA LettersBag descrito en las diapositivas 17–19 del PDF.
 */
class LettersBag {
private:
    vector<char> letras;   // Array donde almacenamos todas las letras
 
public:
    // Métodos
 
    /**
     @brief Constructor a partir de un LettersSet.
     Construye la bolsa añadiendo una copia de cada letra tantas
     veces como indique su cantidad en el LettersSet.
  
     @param ls Conjunto de letras del que se obtienen cantidades y puntuaciones.
     */
    LettersBag(const LettersSet &ls);
 
    /**
     @brief Método que nos permite insertar una letra a este conjunto
     
     @param letra que se va a insertar
     */
    void insert(char letra);
 
    /**
     @brief Método que permite borrar una letra del conjunto
     
     @param letra a borrar
     */
    void erase(char letra);
 
    /**
     @brief Método que vacía la lista
     */
    void clear();
 
    /**
     @brief Método que devuelve el tamaño de la estructura (total de letras)
     
     @return total de letras 
     */
    int size();
};

#endif

