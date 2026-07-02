#ifndef __LETTER_SET_H__
#define __LETTER_SET_H__

#include <iostream>
#include <map>
#include <fstream>
#include <string>
using namespace std;

/**
  @struct LetterInfo
  @brief Información asociada a una letra.

  Almacena el número de repeticiones que aparece una letra en el
  diccionario y la puntuación que se le asigna en el juego.
*/
struct LetterInfo {
    unsigned int repetitions; ///< Número de repeticiones de la letra
    unsigned int score;       ///< Puntuación asociada a la letra

    /**
      @brief Constructor por defecto.
      Inicializa repetitions y score a 0.
    */
    LetterInfo() : repetitions(0), score(0) {}

    /**
      @brief Constructor con parámetros.
      @param reps Número de repeticiones.
      @param score Puntuación asociada.
    */
    LetterInfo(unsigned int reps, unsigned int score)
        : repetitions(reps), score(score) {}
};


/**
  @class LettersSet
  @brief Conjunto de letras válidas y su información asociada.

  Para cada letra almacena cuántas veces aparece y qué puntuación tiene.
  Es la base para construir la bolsa de letras y para calcular la
  puntuación de palabras en el juego.
*/
class LettersSet {
private:
    map<char, LetterInfo> charSet; ///< Mapa letra → información asociada

public:

    /**
      @brief Constructor desde fichero.

      Crea un LettersSet leyendo de un fichero con el mismo formato
      que letras.txt: letra, repeticiones y puntuación.
      
      @param filename Nombre del fichero de entrada.
    */
    LettersSet(const string &filename);

    /**
      @brief Constructor por defecto.
      Crea un LettersSet vacío.
    */
    LettersSet();

    /**
      @brief Operador de entrada.
      @param is Flujo de entrada.
      @param ls Conjunto donde se cargarán las letras.
      @return El propio flujo de entrada.
    */
    friend istream& operator>>(istream &is, LettersSet &ls);

    /**
      @brief Inserta o actualiza una letra en el conjunto.
      @param letra Letra a insertar.
      @param info Información asociada.
    */
    void insert(char letra, const LetterInfo &info);

    /**
      @brief Elimina una letra del conjunto.
      @param letra Letra que se desea borrar.
    */
    void erase(char letra);

    /**
      @brief Número total de letras distintas almacenadas.
      @return Tamaño del conjunto.
    */
    int size() const;

    /**
      @brief Comprueba si una letra está presente.
      @param letra Letra buscada.
      @return true si está, false si no.
    */
    bool contains(char letra) const;

    /**
      @brief Calcula la puntuación de una palabra.
      @param palabra Palabra a evaluar.
      @return Suma de las puntuaciones de sus letras.
    */
    int score(const string &palabra) const;

    /**
      @brief Genera un resumen de las letras.
      @return Mapa con cada letra y su valor entero asociado.
    */
    map<char,int> summary() const;

    /**
      @brief Devuelve la información de una letra.
      @param letra Letra buscada.
      @return LetterInfo asociado.
    */
    LetterInfo get(char letra) const;

    // Iterador no constante al principio del conjunto
    map<char,LetterInfo>::iterator begin() { return charSet.begin(); }

    // Iterador no constante al final del conjunto
    map<char,LetterInfo>::iterator end() { return charSet.end(); }

    // Iterador constante al principio del conjunto
    map<char,LetterInfo>::const_iterator begin() const { return charSet.begin(); }

    // Iterador constante al final del conjunto
    map<char,LetterInfo>::const_iterator end() const { return charSet.end(); }
};

#endif

