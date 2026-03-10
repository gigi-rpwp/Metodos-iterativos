#include <iostream>
#include <cmath>
#include <iomanip>

using namespace std;

double f(double x){
    return 2*x*cos(2*x) - pow(x+1,2);
}

int main(){

    double A = -0.8;   // x(k-1)
    double B = -0.7;   // x(k)
    double X;          // x(k+1)

    cout << fixed << setprecision(10);

    cout << "k\tA=x(k-1)\t\tB=x(k)\t\tf(A)\t\tf(B)\t\tx(k+1)\n";

    for(int k=0; k<4; k++){

        double fA = f(A);
        double fB = f(B);

        X = (A*fB - B*fA) / (fB - fA);

        cout << k << "\t"
             << A << "\t"
             << B << "\t"
             << fA << "\t"
             << fB << "\t"
             << X << endl;

        A = B;
        B = X;
    }

    cout << "\nRaiz aproximada = " << B << endl;

    cout << "\nIntervalo final I = ["
         << A << " , "
         << B << "]" << endl;

    cout << "\nEn 4 cifras significativas: "
         << setprecision(4) << B << endl;

    return 0;
}
