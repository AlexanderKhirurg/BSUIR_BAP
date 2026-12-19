#include <iostream>
#include <cmath>

using namespace std;

int main() {
    double p, q;
    cout << "Введите p, q: ";
    cin >> p >> q;

    double x1 = (q != 0.0) ? -q : 1.0;

    for (int i = 0; i < 50; ++i) {
        double f = x1 * x1 * x1 + p * x1 + q;
        double df = 3.0 * x1 * x1 + p;

        double abs_df = (df < 0) ? -df : df;
        if (abs_df < 1e-12) {
            x1 += 0.1;
            continue;
        }

        double next_x = x1 - f / df;
        double diff = next_x - x1;
        double abs_diff = (diff < 0) ? -diff : diff;

        if (abs_diff < 1e-12) {
            x1 = next_x;
            break;
        }
        x1 = next_x;
    }

    cout << "Действительные корни:\n";
    cout << "x1 = " << x1 << "\n";

    double B = x1;
    double C = x1 * x1 + p;
    double D = B * B - 4.0 * C;

    double abs_D = (D < 0) ? -D : D;

    if (D > 1e-9) {
        double x2 = (-B + sqrt(D)) / 2.0;
        double x3 = (-B - sqrt(D)) / 2.0;
        cout << "x2 = " << x2 << "\n";
        cout << "x3 = " << x3 << "\n";
    } else if (abs_D <= 1e-9) {
        double x2 = -B / 2.0;
        cout << "x2 = x3 = " << x2 << "\n";
    }

    return 0;
}