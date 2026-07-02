#include "solver.h"


//Función auxiliar para contar las letras de cada palabra
map<char,int> contar_letras(const string &palabra){
    map<char,int> contar;
    for(int i=0; i < palabra.size(); ++i){
        contar[palabra[i]]++;
    }
    return contar;
}

//Función auxiliar para obtener las frecuencias de una lista
map<char,int> freqs(const vector<char> &letters){
    map<char,int> freqs;
    for(auto it=letters.begin(); it != letters.end(); ++it){
        freqs[*it]++;
    }
	
    return freqs;
}

//Métodos

Solver::Solver(Dictionary d, LettersSet ls){
    dictionary=d;
    letters_set=LettersSet(ls);
}



vector<string> Solver::getSolutions(const vector<char> &available_letters,bool score_game){
    vector <string> soluciones;
    int valor=0;
    map<char,int> freq_lista=freqs(available_letters);				
				
    for(auto it_dic= dictionary.begin(); it_dic != dictionary.end(); ++it_dic){				//Recorremos el diccionario
        string palabra=*it_dic;
		
	if(palabra.size() <= available_letters.size()){ 						//Solo comprobamos si la palabra es más corta
											//Comprobamos si se puede formar la palabra actual
            map<char,int> freq_palabra=contar_letras(palabra);
	    bool se_puede=true;
					
	    for(auto it=freq_palabra.begin(); it != freq_palabra.end() && se_puede; ++it){
	        auto busq=freq_lista.find(it->first);
				
		if(busq == freq_lista.end() || busq->second < it->second){			//No se puede formar
		    se_puede=false;		
		}	
	    }
			
	    if(se_puede){										//Se puede formar
	        int n_valor=0;
				
		if(score_game){									//Si jugamos por puntos
		    n_valor=letters_set.score(palabra);
		}
		else{
		    n_valor=palabra.size();
		}
					
														//Actualizamos
		if(n_valor > valor){
		    valor=n_valor;
		    soluciones.clear();							//Limpiamos lista
		    soluciones.push_back(palabra);
		}
		else if(n_valor == valor && n_valor > 0){
		    soluciones.push_back(palabra);
		}
	    }
        }
    }
    return soluciones;
}


