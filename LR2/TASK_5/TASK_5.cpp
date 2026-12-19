#include <iostream>

using namespace std;

int main() {
    double x, y;

    cout << "Введите X: ";
    cin >> x;

    cout << "Введите Y: ";
    cin >> y;

    double max1 = (x > y) ? x : y;

    cout << "MAX: " << max1 << "\n";

    return 0;
}