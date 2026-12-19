#include <iostream>

int main() {
    using namespace std;

    double x;
        cout << " Введите начальное значение x: ";
        cin >> x;
    
    {
        double y = (23 * x * x * x + 69 * x * x + 32 * x + 8);
        double z = (-23 * x * x * x + 69 * x * x - 32 * x + 8);
        
        cout << "Решение на первый пример: " << y << "\n"
        << "Решение на второй пример: " << z;

    }
        
    return 0;
}