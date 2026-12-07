#include <iostream>
using namespace std;

int main() {

    // Declaración e inicialización de una matriz 3x3
    int matriz[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    // Mostrar la matriz
    cout << "Matriz 3x3:" << endl;

    for (int fila = 0; fila < 3; fila++) {
        for (int columna = 0; columna < 3; columna++) {
            cout << matriz[fila][columna] << " ";
        }
        cout << endl;
    }

    return 0;
}