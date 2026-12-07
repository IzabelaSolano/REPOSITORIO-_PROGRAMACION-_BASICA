#include <iostream>
using namespace std;

// Función que determina si un número es par
bool esPar(int numero)
{
    return numero % 2 == 0;
}

int main()
{
    int num;

    cout << "Ingrese un numero entero: ";
    cin >> num;

    if (esPar(num))
    {
        cout << "El numero es PAR." << endl;
    }
    else
    {
        cout << "El numero es IMPAR." << endl;
    }

    return 0;
}
