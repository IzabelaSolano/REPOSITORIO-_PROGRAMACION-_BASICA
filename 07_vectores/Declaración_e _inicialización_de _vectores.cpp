#include <iostream>
#include <vector>

using namespace std;

int main() {

    // Declaración e inicialización de un vector
    vector<int> numeros = {10, 20, 30, 40, 50};

    // Mostrar los elementos del vector
    for (int i = 0; i < numeros.size(); i++) {
        cout << "Elemento " << i << ": " << numeros[i] << endl;
    }

    return 0;
}