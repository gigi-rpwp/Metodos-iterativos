#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

// Función f(x) = (x-2)^2 - ln(x)
double f(double x) {
    return (x - 2) * (x - 2) - log(x);
}

// Primera derivada f'(x) = 2(x-2) - 1/x
double f_prime(double x) {
    return 2.0 * (x - 2) - 1.0 / x;
}

// Segunda derivada f''(x) = 2 + 1/x^2  (CORREGIDA, la imagen tenía error)
double f_double_prime(double x) {
    return 2.0 + 1.0 / (x * x);
}

int main() {
    double x0, x1, fx, fpx, fppx, error;
    double tolerancia = 1e-4;
    int iteracion = 0;
    int max_iter = 100;

    cout << fixed << setprecision(6);

    // ---- FASE 1: BÚSQUEDA DE INTERVALOS CON CAMBIO DE SIGNO ----
    cout << "\n=== FASE 1: Busqueda de intervalos con raiz ===\n";
    cout << setw(10) << "x" << setw(15) << "f(x)" << setw(10) << "Signo" << endl;
    cout << "-----------------------------------------\n";

    double inicio = 0.5, fin = 5.0, paso = 0.5; // Exploramos desde 0.5 hasta 5
    bool hay_raiz = false;
    for (double x = inicio; x <= fin; x += paso) {
        double val = f(x);
        cout << setw(10) << x << setw(15) << val << setw(10) << (val >= 0 ? "+" : "-") << endl;
    }

    // Buscamos cambios de signo más finos (enteros)
    cout << "\nBusqueda en enteros:\n";
    for (int i = 1; i <= 5; i++) {
        double val = f(i);
        cout << "x = " << i << " -> f(x) = " << val << " (" << (val >= 0 ? "+" : "-") << ")\n";
    }

    // Detectamos intervalos
    cout << "\nIntervalos con cambio de signo:\n";
    for (int i = 1; i < 5; i++) {
        if (f(i) * f(i + 1) < 0) {
            cout << "Raiz en [" << i << ", " << i + 1 << "]\n";
            hay_raiz = true;
        }
    }
    if (!hay_raiz) cout << "No se encontraron cambios de signo en enteros.\n";

    // ---- FASE 2: MÉTODO DE NEWTON ----
    cout << "\n=== FASE 2: Metodo de Newton-Raphson ===\n";
    cout << "Ingrese el valor inicial x0 (por ejemplo, 3.5 para la raiz entre 3 y 4, o 1.5 para la raiz entre 1 y 2): ";
    cin >> x0;

    // Encabezado de la tabla
    cout << "\n";
    cout << setw(5) << "Iter"
         << setw(15) << "x"
         << setw(15) << "f(x)"
         << setw(15) << "f'(x)"
         << setw(15) << "f''(x)"
         << setw(15) << "Error" << endl;
    cout << string(80, '-') << endl;

    do {
        fx = f(x0);
        fpx = f_prime(x0);
        fppx = f_double_prime(x0);

        // Verificar derivada cercana a cero
        if (fabs(fpx) < 1e-12) {
            cout << "La derivada es casi cero. Metodo detenido.\n";
            break;
        }

        // Fórmula de Newton
        x1 = x0 - fx / fpx;
        error = fabs(x1 - x0);

        // Mostrar iteración actual
        cout << setw(5) << iteracion
             << setw(15) << x0
             << setw(15) << fx
             << setw(15) << fpx
             << setw(15) << fppx
             << setw(15) << error << endl;

        x0 = x1;
        iteracion++;

        // Criterio de parada: |f(x)| < tolerancia
    } while (fabs(f(x0)) >= tolerancia && iteracion < max_iter);

    // Mostrar última iteración (con el valor final)
    fx = f(x0);
    fpx = f_prime(x0);
    fppx = f_double_prime(x0);
    cout << setw(5) << iteracion
         << setw(15) << x0
         << setw(15) << fx
         << setw(15) << fpx
         << setw(15) << fppx
         << setw(15) << "---" << endl;

    cout << string(80, '-') << endl;
    cout << "\nRaíz aproximada: " << x0 << endl;
    cout << "Valor de f(x): " << fx << endl;
    cout << "Número de iteraciones: " << iteracion << endl;

    return 0;
}

