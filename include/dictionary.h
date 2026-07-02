//
// Created by Lola Gómez y Darío Robles
//

#ifndef DICTIONARY_H
#define DICTIONARY_H


#include <string>
#include <iostream>
#include <set>
#include <vector>
using namespace std;

/**
 * @class Dictionary
 * @brief Conjunto de palabras con las que se trabaja
 * 
 * Las palabras se almacenan en un set<string> llamado words, para poder
 * recorrerlo y trabajar sobre el
 */

class Dictionary {
private:
    set<string> words;
public:
    /**
     * @brief Constructor 
     * 
     * Pone words vacío al crearse por el set<string>
     */
    Dictionary();
  
    /**
     * @brief Destructor
     * 
     * set<string> se destruye solo por lo que solo limpia words
     */
    ~Dictionary();
  
    /**
     * @brief Vaciar el diccionario
     * 
     * Borra todo usando la función del set<string>
     */
    void clear();
  
    /**
     * @brief Tamaño del diccionario
     * @return unsigned int: el tamaño del diccionario, es decir, la cantidad
     * de palabras que hay
     */
    unsigned int size() const;
  
    /**
     * @brief Comprobar si está vacío
     * @return bool: true si el conjunto está vacío, false en caso contrario
     */
    bool empty() const;
  
    /**
     * @brief Comprobar si existe en el diccionario
     * @param const string val: valor que se desea ver si está o no
     * @return bool: true si el string se encuentra en el diccionario, false 
     * en caso contrario
     */
    bool exists(const string &val);
  
    /**
     * @brief Borrar una palabra específica
     * @param const string val: valor que se desea borrar
     * @return bool: true si se pudo eliminar, false en caso contrario
     */
    bool erase(const string &val);
  
    /**
     * @brief Entrada de datos al diccionario
     * @param istream is: flujo por el que se leeran los valores y que se 
     * desean introducir en el diccionario, dic
     * Dictionary dic: diccionario donde se introducirá la palabra
     * @return istream el flujo de entrada
     */
    friend istream &operator>>(istream &is, Dictionary &dic);

    /**
     * @brief Salida de datos del diccionario
     * @param ostream os: flujo por el que saldrán los valores de salida
     * del diccionario
     * Dictionary dic: diccionario donde se leerá las palabras
     * @return ostream el flujo de salida
     */
    friend ostream &operator<<(ostream &os, const Dictionary &dic);
  
    /**
     * @brief Veces que aparece una letra en el diccionario
     * @param const char c: letra que se desea buscar 
     * @return int: entero que indica las veces que aparece el valor c
     */
    int getOcurrences(const char c) const;
  
    /**
     * @brief Cantidad de palabras de diccionario
     * @return int: entero que indica las palabras que hay
     */
    int getTotalLetters() const;
  
    /**
     * @brief Cantidad de palabras con dicho tamaño
     * @param int lenght: tamaño que se busca que tengan las palabras
     * @return vector<string>: vector con todas las palabrs de dicho tamaño
     */
    vector<string> getWordsLength(int lenght);
  
    /**
     * @class iterator
     * @brief iterador específico para la clase diccionario
     * 
     * Internamente usa un iterador de set<string> llamado it
     */
    class iterator {
    private:
        set<string>::iterator it;
    public:

        /**
         * @brief Constructor 
         * 
         * Crea el iterador
         */
        iterator();

        /**
         * @brief Iguales
         * @param const Dictionary::iterator &i: iterador con el comparar
         * @return bool: true si son iguales, false en caso contrario
         */
        bool operator==(const Dictionary::iterator &i) const;

        /**
         * @brief Distintos
         * @param const Dictionary::iterator &i: iterador con el comparar
         * @return bool: true si son distintos, false en caso contrario
         */
        bool operator!=(const Dictionary::iterator &i) const;

        /**
         * @brief Incrementar
         * Al pasarlo por referencia se incrementa el valor del que hace la 
         * llamada
         */
        Dictionary::iterator& operator++();

        /**
         * @brief Valor que se apunta
         * @return const string: Al pasarlo por referencia devuelve el valor
         * del que hace la llamada
         */
        const string & operator*();

        friend class Dictionary;
    };

    /**
     * @class const_iterator
     * @brief iterador constante específico para la clase diccionario
     * 
     * Internamente usa un iterador constante de set<string> llamado it
     */
    class const_iterator {
    private:
        set<string>::const_iterator it;
    public:

        /**
         * @brief Constructor 
         * 
         * Crea el iterador
         */
        const_iterator();
      
        /**
         * @brief Iguales
         * @param const Dictionary::const_iterator &i: iterador con el comparar
         * @return bool: true si son iguales, false en caso contrario
         */
        bool operator==(const Dictionary::const_iterator&i) const;
      
        /**
         * @brief Distintos
         * @param const Dictionary::const_iterator &i: iterador con el comparar
         * @return bool: true si son distintos, false en caso contrario
         */
        bool operator!=(const Dictionary::const_iterator &i) const;
      
        /**
         * @brief Incrementar
         * Al pasarlo por referencia se incrementa el valor del que hace la 
         * llamada
         */
        Dictionary::const_iterator& operator++();
      
        /**
         * @brief Valor que se apunta
         * @return const string: Al pasarlo por referencia devuelve el valor
         * del que hace la llamada
         */
        const string & operator*();
      
        friend class Dictionary;
    };


    /**
     * @brief Encontar el valor
     * @param const string & w: valor que se busca en el diccionario
     * @return Dictionary::iterator apunta a donde se encuentra el valor
     * o a end() si no está
     */
    Dictionary::iterator find(const string & w);
  
    /**
     * @brief Insertar el valor
     * @param const string & val: valor que se busca en el diccionario
     * @return pair<Dictionary::iterator, bool> el iterador apunta a donde 
     * se inserta y true, si no se inserta devuelve false y end() como iterador
     */
    pair<Dictionary::iterator, bool> insert(const string &val);
  
    /**
     * @brief Plabras con dicho prefijo
     * @param const string & val: prefijo que se busca en el diccionario
     * @return pair<Dictionary::iterator, Dictionary::iterator> desde donde
     * inicia a encontrase val hasta que acaba, si no está ambos a end()
     */
    pair<Dictionary::iterator, Dictionary::iterator> range_prefix(const string &val);
  
    /**
     * @brief Inicio 
     * @return Dictionary::iterator apunta a donde se inicia
     */
    Dictionary::iterator begin();
  
    /**
     * @brief Inicio 
     * @return Dictionary::const_iterator apunta a donde se inicia
     */
    Dictionary::const_iterator begin() const;
  
    /**
     * @brief Fin
     * @return Dictionary::iterator apunta a donde se acaba
     */
    Dictionary::iterator end();
  
    /**
     * @brief Fin
     * @return Dictionary::const_iterator apunta a donde se acaba
     */
    Dictionary::const_iterator end() const;
};

#endif

