#include <iostream>
#include <cmath> 

using namespace std;

int main() {

    double z, x, n, k, m, phi_x, result;
    int fynkciya_vybor;

    cout << "Введите начальные параметры: \n";
    cout << "z = ";
    cin >> z;
    cout << "n = "; 
    cin >> n;
    cout << "k = ";
    cin >> k;
    cout << "m = ";
    cin >> m;

    if (z > 1.0) {
        x = z;
    }
    else { 
        x = pow(z, 2.0) + 1.0;
    }
    cout << endl;
    cout << "Выберите функцию ф(x): " << "\n";
    cout << "0 -> функция 2x " << "\n";
    cout << "1 -> функция x^2 " << "\n";
    cout << "2 -> функция x/3 " << "\n";
    cout << "Ваш выбор: ";
    cin >> fynkciya_vybor;

  
    switch (fynkciya_vybor) {
    case 0:
        phi_x = 2.0 * x;
        break;
    case 1:
        phi_x = pow(x, 2.0);
        break;
    case 2:
        phi_x = x / 3.0;
        break;
    default:
        cout << "Ошибка: Неверный ввод функции! " << "\n";
        return 1; 
    }

     result = sin(n * phi_x) + cos(k * x) + log(m * x);

    cout << "Итоговое значение y = " << result << endl;

    return 0;
}