#include <iostream>

int main() {
    using namespace std;
    double x, y, z;
        cout << "Введите начальные параметры:\n";
            do {
                cout << "x = ";
                cin >> x;
                    if (x <= 0) {
                    cout << "Числа должны быть положительными. Попробуйте снова." << "\n";
                    } 
                } while (x <= 0);
            do {
                cout << "y = ";
                cin >> y;
                    if (y <= 0) {
                    cout << "Числа должны быть положительными. Попробуйте снова." << "\n";
                    } 
                } while (y <= 0);
            do {
                cout << "z = ";
                cin >> z;
                    if (z <= 0) {
                    cout << "Числа должны быть положительными. Попробуйте снова." << "\n";
                    } 
                } while (z <= 0);

        if ( x + y > z && z + y > x && x + z > y) {
                cout << "Треугольник существует" << "\n";
                } else {
                cout << "Треугольник не существует" << endl; 
            }

        return 0;
    }