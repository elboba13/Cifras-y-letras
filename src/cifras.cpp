#include <iostream>
#include <vector>
#include <set>
#include <cmath>
#include <climits>
#include <ctime>
#include <cassert>

//COMPILAR DESDE /SRC!!!
//Compilar: g++ -std=c++11 cifras.cpp -o cifras
//Ejecutar: ./cifras
using namespace std;

//Struct auxiliar para almacenar el valor y las distintas operaciones que se van probando
struct Estado {
    int valor;
    vector<string> ops;
};

//Función auxiliar para imprimir arrays

template<typename T>
void print_array(const vector<T> &array){
    for(auto it=array.begin(); it != array.end(); ++it){
        cout << *it << " " ;
    }	
    cout << endl;
}

// A Completar de forma aleatoria se escogen 6 letras del conjunto de numeros, diapositivas
// elegir de forma aleatoria 6 valores
vector<int> conjunto_aleatorio(const vector<int> &c, int n_vals=6){
    assert(n_vals <= c.size());
	
    vector<int> randoms;
	
    for(int i=0; i< n_vals; ++i){
        int ran_pos = rand() % c.size();	//Generamos posición al azar del vector ( nos da igual q se repitan en principio )
	randoms.push_back(c[ran_pos]);
    }
	
    return randoms;
	
}


// función para calcular un valor de máximo tres cifras hecho con operaciones sobre los valores de S,
// n es cada número en el conjunto
vector<Estado>GeneraOperaciones(const Estado &actual, int n){
    int valor= actual.valor;
    vector<Estado>  res;
    int suma = valor + n;
    if (suma > 0 && suma <= 999){
    	Estado e = actual;
    	e.valor=suma;
    	e.ops.push_back( to_string(valor)+ "+" + to_string(n) );
    	res.push_back(e);
    }
    
    int resta = valor - n;
    if (resta > 0 && resta <= 999){	
        Estado e = actual;
        e.valor=resta;
        e.ops.push_back( to_string(valor)+ "-" + to_string(n) );
        res.push_back(e);
    }
    
    int multi= valor *n;
    if (multi > 0 && multi <= 999){
        Estado e = actual;
        e.valor=multi;
        e.ops.push_back( to_string(valor)+ "*" + to_string(n) );
        res.push_back(e);
    }
    
    if (n != 0 && valor % n == 0){
        int div = valor / n;
        if (div > 0 && div <= 999){
            Estado e = actual;
            e.valor = div;
            e.ops.push_back( to_string(valor) + "/" + to_string(n) );
            res.push_back(e);
        }
    }
    
    
    return res;
}



// función para calcular la mejor de las opciones
void Cifras(const vector<int> &S, int objetivo, Estado actual, Estado &best){
     
    //  Si actual.valor == objetivo 
    if (actual.valor == objetivo){
        best = actual;
        return;
    }
    
    // Si actual es mejor que best (o best sin valor)
    if (best.valor == -1 || abs(actual.valor - objetivo) < abs(best.valor - objetivo)){
        best = actual;
    }
     
     //Casos base
     if(S.empty()){
     	return;
     }
     
     //Recursividad
     for(int i=0; i < S.size(); ++i){
     	
     	int n=S[i];
     	
     	//Generamos restantes
     	vector<int> restantes = S;
	restantes.erase(restantes.begin() + i);

 
 	//Recorremos operaciones
     	vector <Estado> operaciones=GeneraOperaciones(actual,n);
     	for (auto op=operaciones.begin(); op != operaciones.end(); ++op){
     		Cifras(restantes,objetivo,*op,best);
     	}
     }
     
}


int main(int argc, char *argv[]){
    srand(time(NULL));
    const vector<int> c = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 25, 50, 75, 100};		//Vector de donde cojemos los valores
    Estado actual;		
    actual.valor = 0;
    actual.ops.clear();

    string game="S";
    
    while (game == "S" || game == "s"){
    	//Generamos números al azar
    	const vector<int> s = conjunto_aleatorio(c);
    	cout << "---------------------------------------------------------------" << endl;
    	cout << "Conjunto proporcionado: ";
    	print_array(s);
    	cout << endl;
    	
    	cout << "Objetivo: ";
    	int objetivo = 1+ rand() % 999; 
    	cout << objetivo << endl;
    	
    	Estado best;
    	best.valor=-1;
    	best.ops.clear();
    	
    	Cifras(s,objetivo,actual,best);
    	
    	cout << "\n=== MEJOR APROXIMACIÓN ENCONTRADA ===\n";
        cout << "Valor: " << best.valor << endl;
        cout << "Secuencia: ";
    	print_array(best.ops); //Imprimimos el camino de soluciones
    	
    	cout << "¿Probar otro? [S/N]:";
    	cin >> game;
    	cout << endl;
    	
    }

    return 0;
}

