#include <iostream>
#include <iomanip> // Para setw() y setprecision()
#include <cmath>   // Para abs()

using namespace std;

int main() {
    double ak, bk, x, fa, fb, fx;
    double tolerancia = 0.05;
    int k = 0;

    // Configuramos para que siempre muestre 4 decimales
    cout << fixed << setprecision(4);

    // --- FASE 1: BUSQUEDA ENTERA ---
    cout << "FASE 1: Busqueda de cambio de signo (Enteros)" << endl;
    cout << setw(10) << "x" << setw(12) << "f(x)" << setw(10) << "Signo" << endl;
    cout << "-----------------------------------------------" << endl;
    for (double i = -4; i <= 5; i++) {
        double val = 1 + i - (i * i) / 4.0;
        cout << setw(10) << (int)i << setw(12) << val << setw(10) << (val >= 0 ? "+" : "-") << endl;
        
        if (val > 0 && (1 + (i+1) - ((i+1)*(i+1))/4.0) < 0) {
            ak = i;
            bk = i + 1;
        }
    }

    // --- FASE 2: REFINAMIENTO DECIMAL ---
    cout << "\nFASE 2: Refinamiento en intervalo [" << (int)ak << ", " << (int)bk << "]" << endl;
    cout << setw(10) << "x" << setw(12) << "f(x)" << setw(10) << "Signo" << endl;
    cout << "-----------------------------------------------" << endl;
    for (double j = ak; j <= bk + 0.01; j += 0.1) {
        double val = 1 + j - (j * j) / 4.0;
        cout << setw(10) << j << setw(12) << val << setw(10) << (val >= 0 ? "+" : "-") << endl;

        if (val > 0 && (1 + (j+0.1) - ((j+0.1)*(j+0.1))/4.0) < 0) {
            ak = j;
            bk = j + 0.1;
        }
    }

    // --- FASE FINAL: TABLA DE FALSA POSICION ---
    cout << "\nMETODO DE LA FALSA POSICION (Iteraciones)" << endl;
    cout << "Intervalo detectado: [" << ak << " , " << bk << "]" << endl;
    cout << "Criterio de parada: |f(x)| < " << tolerancia << endl;
    cout << "----------------------------------------------------------------------" << endl;
    cout << setw(4) << "k" << setw(10) << "ak" << setw(10) << "bk" << setw(12) << "x (Raiz)" << setw(15) << "|f(x)|" << endl;
    cout << "----------------------------------------------------------------------" << endl;

    // El ciclo se repite mientras el valor absoluto de f(x) sea mayor o igual a la tolerancia
    do {
        fa = 1 + ak - (ak * ak) / 4.0;
        fb = 1 + bk - (bk * bk) / 4.0;

        // Formula de la Falsa Posicion
        x = bk - (fb * (ak - bk)) / (fa - fb);
        fx = 1 + x - (x * x) / 4.0;

        // Mostramos la fila con el valor absoluto de la funcion
        cout << setw(4) << k 
             << setw(10) << ak 
             << setw(10) << bk 
             << setw(12) << x 
             << setw(15) << abs(fx) << endl;

        // CRITERIO DE PARADA: Si el valor absoluto es menor a 0.05, salimos
        if (abs(fx) < tolerancia) {
            break;
        }

        // Cambio de limites
        if (fa * fx < 0) {
            bk = x;
        } else {
            ak = x;
        }
        k++;

    } while (k < 10);

    cout << "----------------------------------------------------------------------" << endl;
    cout << "\nResultado: La raiz es " << setprecision(6) << x << endl;
    cout << "Valor de f(x) final: " << fx << endl;

    return 0;
}
