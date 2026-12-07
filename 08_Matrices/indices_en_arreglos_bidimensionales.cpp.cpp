#include <iostream>
using namespace std;

int main() {

    int matriz[3][3] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };

    cout << "Elemento en [0][0]: " << matriz[0][0] << endl;
    cout << "Elemento en [1][2]: " << matriz[1][2] << endl;
    cout << "Elemento en [2][1]: " << matriz[2][1] << endl;

    return 0;
}