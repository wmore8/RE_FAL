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
- visitado: matriz booleana de tamano n x n para marcar las casillas por las que ya ha pasado el caballo (true) y evitar repetir casilla en un mismo camino
- incX e incY: vectores constantes de 8 posiciones que representan los desplazamientos posibles en ambos ejes para cada salto del caballo
- combinaciones: contador entero con el numero total de caminos validos encontrados hasta la esquina (n - 1, n - 1)

// 2. Describe el espacio de soluciones

El espacio de soluciones entra dentro de un arbol de anchura 8 (los 8 saltos posibles del caballo desde cada casilla) y altura o profundidad maxima n^2 - 1 
(el maximo numero de saltos sin repetir casilla en un tablero de n x n). 
Esto nos deja con un espacio de soluciones acotado por 8^(n^2 - 1) posibles caminos.

// 3. Explica la poda de optimalidad

- Al tratarse de un problema de conteo y no de optimizacion (no buscamos el camino mas corto ni maximizar ningun valor), aplicamos una poda de factibilidad. 
Para tableros de tamano n >= 3, las unicas casillas desde las que se puede saltar a la meta (n - 1, n - 1) son (n - 3, n - 2) y (n - 2, n - 3); 
si ambas ya han sido visitadas y el caballo no esta situado en ninguna de ellas, se corta la rama porque es imposible alcanzar el destino.
*/


// Comprueba que la casilla este dentro del tablero y no se haya pisado antes
inline bool esValido(int sigX, int sigY, int n, const vector<vector<bool>>& visitado) {
    return sigX >= 0 && sigX < n && sigY >= 0 && sigY < n && !visitado[sigX][sigY];
}

// Poda de factibilidad: para n >= 3, las unicas dos casillas desde las que se puede saltar a la meta (n-1, n-1) son (n-3, n-2) y (n-2, n-3). 
// Si ambas estan ya visitadas y no estamos encima de ninguna de ellas, es imposible llegar al destino.
inline bool destinoAlcanzable(int sigX, int sigY, int n, const vector<vector<bool>>& visitado) {
    bool alcanzable = true;
    if (n >= 3 && !(sigX == n - 1 && sigY == n - 1)) {
        bool entrada1Libre = !visitado[n - 3][n - 2] || (sigX == n - 3 && sigY == n - 2);
        bool entrada2Libre = !visitado[n - 2][n - 3] || (sigX == n - 2 && sigY == n - 3);
        alcanzable = entrada1Libre || entrada2Libre;
    }
    return alcanzable;
}

void maneras(int x, int y, int n, vector<vector<bool>>& visitado,
    const vector<int>& incX, const vector<int>& incY, int& combinaciones) {

    for (int i = 0; i < 8; i++) {
        int sigX = x + incX[i];
        int sigY = y + incY[i];

        if (esValido(sigX, sigY, n, visitado) && destinoAlcanzable(sigX, sigY, n, visitado)) {
            // Marcamos
            visitado[sigX][sigY] = true;

            if (sigX == n - 1 && sigY == n - 1) {
                combinaciones++;
            }
            else {
                maneras(sigX, sigY, n, visitado, incX, incY, combinaciones);
            }

            // Desmarcamos
            visitado[sigX][sigY] = false;
        }
    }
}

bool resuelveCaso() {
    int n, x, y;
    cin >> n >> x >> y;

    if (n == 0) return false;

    int combinaciones = 0;

    if (x == n - 1 && y == n - 1) {
        combinaciones = 1;
    }
    else {
        // Los 8 posibles saltos del caballo
        const vector<int> incX = { -2, -2, -1, -1,  1, 1,  2, 2 };
        const vector<int> incY = { -1,  1, -2,  2, -2, 2, -1, 1 };

        vector<vector<bool>> visitado(n, vector<bool>(n, false));
        visitado[x][y] = true; // Marcamos la casilla de salida para no volver a pisarla

        maneras(x, y, n, visitado, incX, incY, combinaciones);
    }

    cout << combinaciones << "\n";
    

    return true;
}

int main() {
    // Para la entrada por fichero.
    // Comentar para acepta el reto
#ifndef DOMJUDGE
    std::ifstream in("4_07.in");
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
