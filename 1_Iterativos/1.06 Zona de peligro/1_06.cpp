// Washington Morocho Lema
// FAL-E52

#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>

using namespace std;

/*
1. (1 punto) Define un predicado zona_peligro(v, a, b) que reciba un vector y dos puntos, y que se evalúe a cierto si, y solo si, entre las 
posiciones a (incluida) y b (excluida) el consumo de datos es constante y, además, el consumo en b es estrictamente menor que los anteriores.

pred zona_peligro(v, a, b) <-> (para todo i: a <= i < b : v[a] == v[i] && v[i] > v[b])


2. (2 puntos) Utilizando el predicado auxiliar zona_peligro(v, a, b),especifica una función quedado un vector de valores enteros v y un valor t ≥1, 
devuelva si existe alguna zona de peligro.

P: 1 <= N <= 10^8 && 1 <= t <= N
func hayZonaPeligro(v : vector<int>, t : int) dev <ok : bool>
Q: ok = {Existe i,j: 0 <= i < j < N : zona_peligro(v, i, j) && j - i >= t}


3. (6 puntos) Diseña e implementa un algoritmo iterativo eficiente que resuelva el problema propuesto. 
Importante: debes evitar que el algoritmo compruebe todos los datos una vez que se tiene clara una respuesta.

4. (1 punto) Indica y justifica adecuadamente el coste asintótico en el caso peor.

En el caso peor necesitamos recorrer todo el vector para verificar si existe una zona de peligro. Cada acceso al vector tiene un coste constante O(1),
por lo tanto el coste en el caso peor asciende al tamaño del vector O(N).


1.5 puntos adicionales Escribe el invariante del bucle que permite demostrar la corrección del algo ritmo y proporciona una función de cota.

Funcion de cota: t(i) = N - i

Invariante -> I = 1 <= i <= N &&
longitud = (#k : 0 <= k < i : v[k] == v[i]) &&
peligro = (existe a,b : 0 <= a < b < i && b - a >= t : zona_peligro(v, a, b))

*/

// Resuelve un caso de prueba, leyendo de la entrada la configuración, y escribiendo la respuesta

bool zona_peligro(vector<int> datos, int t) {
    bool peligro = true;
    int dato_anterior = datos[0];
    int longitud = 1;

    for (int i = 1; i < datos.size() && peligro; i++) {
        if (dato_anterior == datos[i]) {
            longitud++;
        }
        else if(dato_anterior > datos[i] && longitud >= t) {
            longitud = 0;
            peligro = false;
        }
        else {
            longitud = 1;
        }
        dato_anterior = datos[i];
    }

    return peligro;
}

bool resuelveCaso() {
    // leer los datos de la entrada
    int N = 0, t = 0; cin >> N >> t;

    if (N == 0 && t == 0)
        return false;

    vector<int> datos(N); //inicializamos el vector de los valores

    for (int i = 0; i < N; i++) {
        int valor; cin >> valor;
        datos[i] = valor;
    }

    // escribir sol
    if (zona_peligro(datos, t)) {
        cout << "NO\n";
    }
    else {
        cout << "SI\n";
    }

    return true;

}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("1_06.in");
    auto cinbuf = std::cin.rdbuf(in.rdbuf()); //save old buf and redirect std::cin to casos.txt
#endif 


    while (resuelveCaso())
        ;


    // Para restablecer entrada. Comentar para acepta el reto
#ifndef DOMJUDGE // para dejar todo como estaba al principio
    std::cin.rdbuf(cinbuf);
    system("PAUSE");
#endif

    return 0;
}