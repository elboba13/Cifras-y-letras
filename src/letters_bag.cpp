#include "letters_bag.h"

LettersBag::LettersBag(const LettersSet &ls){
 	
    for(auto it=ls.begin(); it != ls.end(); ++it){
        char letra= it->first;
        int cantidad=it->second.repetitions;
 		
        //Insertamos la letra cantidad veces
        for(int i=0; i< cantidad; i++){
            letras.push_back(letra);
        }
     }
}

void LettersBag::insert(char letra){
    letras.push_back(letra);
}
 
void LettersBag::erase(char letra){
    for(auto it=letras.begin(); it != letras.end(); ++it){
        if(*it==letra){
           it=letras.erase(it);
        }
    }
}
 
void LettersBag::clear(){
    letras.clear();
}
 
int LettersBag::size(){
    return letras.size();
}
