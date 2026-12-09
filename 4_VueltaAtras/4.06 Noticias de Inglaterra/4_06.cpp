// Washington Morocho Lema
// FAL-E52


#include <iostream>
#include <iomanip>
#include <fstream>
#include <vector>

using namespace std;

/*
// 1. Explica claramente los marcadores que has utilizado

Para poder resolver el ejercicio se han utilizado los siguientes marcadores:
- tablero: matriz de tamano N x N (con N = T + R) para saber que casillas estan disponibles (0) y cuales rotas (-1)
- piezas: vector de 2 posiciones para controlar cuantas torres (piezas[0]) y reinas (piezas[1]) quedan disponibles por colocar
- filas: vector contador de tamano N para saber cuantas piezas hay en cada fila y evitar ataques horizontales
- diag_asc_reina y diag_desc_reina: vectores contadores de tamano 2*N - 1 para controlar las diagonales (fila + k y fila - k + N - 1) atacadas por reinas
- diag_asc_torre y diag_desc_torre: vectores contadores de tamano 2*N - 1 para registrar las torres en cada diagonal (se permiten entre torres, pero impiden colocar una reina ahi)
- combinaciones: el numero total de configuraciones validas encontradas

// 2. Describe el espacio de soluciones

El espacio de soluciones entra dentro de un arbol de anchura 2*N, siendo N = T + R (en cada columna probamos N filas para torre y N filas para reina), y altura 
o profundidad N, que corresponde a las N columnas del tablero. 
Esto nos deja con un espacio de soluciones acotado entre (2*N)^N posibles combinaciones.

// 3. Explica la poda de optimalidad

- Al tratarse de un problema de conteo y no de optimizacion (no buscamos maximizar ni minimizar ningun valor), realmente aplicamos una poda de factibilidad. 
Una poda seria comprobar antes de marcar si todavia quedan piezas de ese tipo disponibles (piezas[tipo] > 0) o si alguna columna futura ya no tiene ninguna 
fila libre donde colocar ficha, cortando esa rama sin seguir explorando.
*/

bool esValido(const vector<vector<int>>& tablero, int fila, int k, int tipo,
    const vector<int>& piezas, const vector<int>& filas,
    const vector<int>& diag_asc_reina, const vector<int>& diag_desc_reina,
    const vector<int>& diag_asc_torre, const vector<int>& diag_desc_torre) {

    int N = tablero.size();
    int d_asc = fila + k;
    int d_desc = fila - k + N - 1;

    // La casilla no puede estar rota, deben quedar piezas de ese tipo y la fila debe tener solo esta pieza
    if (tablero[fila][k] == -1 || piezas[tipo] < 0 || filas[fila] > 1) {
        return false;
    }

    if (tipo == 0) { // TORRE: no puede haber reinas en sus diagonales (otras torres si)
        return diag_asc_reina[d_asc] == 0 && diag_desc_reina[d_desc] == 0;
    }
    else { // REINA: no puede haber ni otras reinas (> 1 contando esta) ni torres (> 0) en sus diagonales
        return diag_asc_reina[d_asc] == 1 && diag_desc_reina[d_desc] == 1 && diag_asc_torre[d_asc] == 0 && diag_desc_torre[d_desc] == 0;
    }
}

void maneras(const vector<vector<int>>& tablero, int k, int N, int& combinaciones, vector<int>& piezas, vector<int>& filas,
    vector<int>& diag_asc_reina, vector<int>& diag_desc_reina, vector<int>& diag_asc_torre, vector<int>& diag_desc_torre) {

    for (int i = 0; i < 2 * N; i++) {
        int fila = i % N;
        int tipo = i / N; // 0 = Torre, 1 = Reina

        // Poda de factibilidad: solo marcamos y exploramos si quedan piezas de ese tipo, la fila esta libre y la casilla no esta rota
        if (piezas[tipo] > 0 && filas[fila] == 0 && tablero[fila][k] == 0) {

            int d_asc = fila + k;
            int d_desc = fila - k + N - 1;

            // Marcamos
            --piezas[tipo];
            ++filas[fila];
            if (tipo == 0) {
                ++diag_asc_torre[d_asc];
                ++diag_desc_torre[d_desc];
            }
            else {
                ++diag_asc_reina[d_asc];
                ++diag_desc_reina[d_desc];
            }

            if (esValido(tablero, fila, k, tipo, piezas, filas,
                diag_asc_reina, diag_desc_reina, diag_asc_torre, diag_desc_torre)) {
                if (k == N - 1) {
                    combinaciones++;
                }
                else {
                    maneras(tablero, k + 1, N, combinaciones, piezas, filas,
                        diag_asc_reina, diag_desc_reina, diag_asc_torre, diag_desc_torre);
                }
            }

            // desmarcamos
            if (tipo == 0) {
                --diag_asc_torre[d_asc];
                --diag_desc_torre[d_desc];
            }
            else {
                --diag_asc_reina[d_asc];
                --diag_desc_reina[d_desc];
            }
            --filas[fila];
            ++piezas[tipo];
        
        }

    }
}

bool resuelveCaso() {
    int T, R;
    cin >> T >> R;

    if (!std::cin)
        return false;

    int N = T + R;
    int numInvalidas = 0, fila = 0, columna = 0, combinaciones = 0;
    vector<vector<int>> tablero(N, vector<int>(N, 0)); // creamos el tablero (T+R) con todas las casillas disponibles

    cin >> numInvalidas;

    for (int i = 0; i < numInvalidas; i++) {
        cin >> fila >> columna; 
        tablero[fila - 1][columna - 1] = -1; // casilla invalida
    }

    vector<int> piezas = { T, R };
    vector<int> filas(N, 0);
    vector<int> diag_asc_reina(2 * N - 1, 0);
    vector<int> diag_desc_reina(2 * N - 1, 0);
    vector<int> diag_asc_torre(2 * N - 1, 0);
    vector<int> diag_desc_torre(2 * N - 1, 0);

    maneras(tablero, 0, N, combinaciones, piezas, filas, diag_asc_reina, diag_desc_reina, diag_asc_torre, diag_desc_torre);

    cout << combinaciones << "\n";

    return true;
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("4_06.in");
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
