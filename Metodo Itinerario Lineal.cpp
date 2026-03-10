#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;

double g(double x){
    return cos(x);
}
int main(){
    double x0, x1;
    double eps = 1e-5;
    double error;
    int k = 0;
    cout << "Ingrese el valor inicial: ";
    cin >> x0;
    cout << fixed << setprecision(10);
    cout << "k\t xk\t\t xk+1\t\t error\n";

    do{

        x1 = g(x0);
        error = fabs(x1 - x0);
        cout << k << "\t"
             << x0 << "\t"
             << x1 << "\t"
             << error << endl;

        x0 = x1;
        k++;

    }while(error > eps);
    cout << "\nRaiz aproximada: " << x1 << endl;
    return 0;
}
