#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// Función f(x) = 2 + cos(e^x - 2) - e^x
double f(double x) {
    return 2 + cos(exp(x) - 2) - exp(x);
}

// Función para determinar el signo
string signo(double valor) {
    if(valor > 0) return "+";
    else if(valor < 0) return "-";
    else return "0";
}

int main() {
    cout << fixed << setprecision(6);
    
    cout << "================================================================================" << endl;
    cout << "               METODO DE BISECCION - CALCULO III" << endl;
    cout << "================================================================================" << endl;
    cout << "Ecuacion: 2 + cos(e^x - 2) - e^x = 0" << endl;
    cout << "f(x) = 2 + cos(e^x - 2) - e^x" << endl;
    
    // --- FASE 1: BUSQUEDA ENTERA (automática) ---
    cout << "\nFASE 1: Busqueda de cambio de signo (Enteros)" << endl;
    cout << "-----------------------------------------------" << endl;
    cout << setw(10) << "X" << setw(15) << "f(x)" << setw(10) << "Signo" << endl;
    cout << "-----------------------------------------------" << endl;
    
    double a_fase1 = 0, b_fase1 = 0;
    
    // Buscar desde -5 hasta 5
    for(int i = -5; i <= 5; i++) {
        double valor = f(i);
        cout << setw(10) << i << setw(15) << valor << setw(10) << signo(valor) << endl;
        
        // Detectar cambio de signo
        if(i > -5) {
            double valor_anterior = f(i-1);
            if((valor_anterior > 0 && valor < 0) || (valor_anterior < 0 && valor > 0)) {
                a_fase1 = i-1;
                b_fase1 = i;
                cout << "  *** Cambio de signo detectado entre " << i-1 << " y " << i << " ***" << endl;
            }
        }
    }
    cout << "-----------------------------------------------" << endl;
    cout << "Intervalo detectado en Fase 1: [" << a_fase1 << ", " << b_fase1 << "]" << endl;
    
    // --- FASE 2: REFINAMIENTO DECIMAL (automático) ---
    cout << "\nFASE 2: Refinamiento en intervalo [" << a_fase1 << ", " << b_fase1 << "]" << endl;
    cout << "-----------------------------------------------" << endl;
    cout << setw(10) << "X" << setw(15) << "f(x)" << setw(10) << "Signo" << endl;
    cout << "-----------------------------------------------" << endl;
    
    double paso = 0.1;
    double a_fase2 = a_fase1, b_fase2 = b_fase1;
    
    for(double x = a_fase1; x <= b_fase1 + 0.01; x += paso) {
        double valor = f(x);
        cout << setw(10) << x << setw(15) << valor << setw(10) << signo(valor) << endl;
        
        // Detectar cambio de signo en el refinamiento
        if(x > a_fase1) {
            double valor_anterior = f(x - paso);
            if((valor_anterior > 0 && valor < 0) || (valor_anterior < 0 && valor > 0)) {
                a_fase2 = x - paso;
                b_fase2 = x;
                cout << "  *** Cambio de signo detectado entre " << x-paso << " y " << x << " ***" << endl;
            }
        }
    }
    cout << "-----------------------------------------------" << endl;
    cout << "Intervalo seleccionado para biseccion: [" << a_fase2 << "; " << b_fase2 << "]" << endl;
    
    // --- FASE 3: METODO DE BISECCION ---
    cout << "\nFASE 3: Metodo de Biseccion" << endl;
    cout << "Criterio de parada: epsilon < 0.001" << endl;
    cout << "\n" << string(80, '-') << endl;
    cout << "| k |     ak     |     bk     |     xk     |    f(xk)    |   |bk - ak|  |" << endl;
    cout << string(80, '-') << endl;
    
    double a = a_fase2;
    double b = b_fase2;
    double epsilon = 0.001;
    double c;
    int iteraciones = 0;
    
    do {
        c = (a + b) / 2;
        
        cout << "| " << left << setw(2) << iteraciones << "| " 
             << setw(10) << a << " | "
             << setw(10) << b << " | " << setw(10) << c << " | "
             << setw(11) << f(c) << " | " << setw(10) << (b - a) << " |" << endl;
        
        if(f(a) * f(c) < 0) {
            b = c;
        } else {
            a = c;
        }
        
        iteraciones++;
        
    } while ((b - a) > epsilon && abs(f(c)) > epsilon && iteraciones < 20);
    
    cout << string(80, '-') << endl;
    
    // --- RESULTADO FINAL ---
    cout << "\nRESULTADO FINAL:" << endl;
    cout << "================================================================================" << endl;
    cout << "Raiz aproximada encontrada: X = " << setprecision(9) << c << endl;
    cout << "Numero de iteraciones: " << iteraciones << endl;
    cout << "Valor de f(x) en la raiz: f(" << c << ") = " << f(c) << endl;
    cout << "================================================================================" << endl;
    
    cout << "\nPresione Enter para salir...";
    cin.get();
    
    return 0;
}
