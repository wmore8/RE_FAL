// Washington Morocho Lema
// FAL-E52

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

/*
1.(1 punto) Define un predicado llano_acotado(w,p,q) que se evalúe a cierto si, y solo si, entre las posiciones p (incluida) y q (excluida) 
el terreno es llano y, además, la altura del punto q es estrictamente mayor que la del llano.

pred llano_acotado(w,p,q) -> { para todo i : p <= i < q : w[i] == w[p] && w[i] < w[q] && p < q}


2.(2 puntos) Utilizando el predicado auxiliar llano_acotado(w,p,q), especifica una función que dado un vector de valores enteros v y un valor c ≥1, 
devuelva si existe un terreno adecuado para que los c castores construyan la presa.

P: 1 <= N <= 10^8 && 1 <= c <= N && |w| = N
func hayPresa( w : vector<int>, c : int ) dev <bool : ok> 
Q: ok = {Existe i, j : 0 <= i < j < N && llano_acotado(w,i,j) : j - i >= c  }


3.(6 puntos) Diseña e implementa un algoritmo iterativo eficiente que resuelva el problema propuesto. Importante: debes evitar que el algoritmo compruebe 
todo el terreno una vez que se tiene clara una respuesta.

4.(1 punto) Indica y justifica adecuadamente el coste asintótico en el caso peor.

En el caso peor necesitamos recorrer todo el vector para verificar si se puede construir una presa. Cada acceso al vector tiene un coste constante O(1), 
por lo tanto el coste en el caso peor asciende al tamaño del vector O(N).


(1.5 puntos adicionales) Escribe el invariante del bucle que permite demostrar la corrección del algoritmo y proporciona una función de cota.

Funcion de cota : t(i) = N - i

Invariante: I = 0 <= i <= N &&
llano = (#k : 0 <= k <= i - 1 : w[k] == w[k+1])
construir = (Existe p : 0 <= p < i  && llano_acotado(w,p,i) : i - p >= c)
*/

// Resuelve un caso de prueba, leyendo de la entrada la
// configuración, y escribiendo la respuesta
bool resuelveCaso() {
    int N = 0, C = 0; cin >> N >> C;

    if (N == 0 && C == 0)
        return false;
    // leer los datos de la entrada
    vector<int> terreno(N);

    for (int i = 0; i < N; i++) {
        int valor; cin >> valor;
        terreno[i] = valor;
    }
    //resolver el problema
    bool construir = false;
    int llano = 0, ultimo_valor = terreno[0];
  
    for (int i = 0; i < N && !construir; i++) {
        if (ultimo_valor == terreno[i]) {
            llano++;
        }
        else if (ultimo_valor < terreno[i] && llano >= C) {
            llano = 0;
            construir = true;
        }
        else {
            llano = 1;
        }

        ultimo_valor = terreno[i];
    }

    // escribir sol
    if (construir) {
        cout << "SI\n";
    }
    else {
        cout << "NO\n";
    }

    return true;

}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("1_05.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif 


    while (resuelveCaso());

    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}