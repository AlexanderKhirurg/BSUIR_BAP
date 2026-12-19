#include <iostream>
#include <cmath>

using namespace std;

int main() {
   
    double x1, y1, x2, y2, x3, y3;
    const double PI = acos(-1.0);

        cout << "Введите координаты вершин A(x1, y1), B(x2, y2), C(x3, y3):\n";
    if (!(cin >> x1 >> y1 >> x2 >> y2 >> x3 >> y3)) {
        cerr << "Ошибка ввода данных!\n";
        return 1;
    }
    
    double c = hypot(x2 - x1, y2 - y1);
    double a = hypot(x3 - x2, y3 - y2); 
    double b = hypot(x3 - x1, y3 - y1); 

    cout << "1. ДЛИНЫ СТОРОН    \n";
    cout << "Сторона a (BC) = " << a << "\n";
    cout << "Сторона b (AC) = " << b << "\n";
    cout << "Сторона c (AB) = " << c << "\n";
 
    double P = a + b + c;
    double p = P / 2.0;


    double S_heron = sqrt(p * (p - a) * (p - b) * (p - c));

    double S_coord = 0.5 * abs(x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));

    double cos_C = (a * a + b * b - c * c) / (2.0 * a * b);
    double sin_C = sqrt(1.0 - cos_C * cos_C);
    double S_sin = 0.5 * a * b * sin_C;

    double S = S_heron; 

    double h_a = (2.0 * S) / a;
    double h_b = (2.0 * S) / b;
    double h_c = (2.0 * S) / c;

    cout << "2. ВЫСОТЫ ТРЕУГОЛЬНИКА    \n";
    cout << "Высота h_a (к стороне a) = " << h_a << "\n";
    cout << "Высота h_b (к стороне b) = " << h_b << "\n";
    cout << "Высота h_c (к стороне c) = " << h_c << "\n";

    double m_a = 0.5 * sqrt(2.0 * b * b + 2.0 * c * c - a * a);
    double m_b = 0.5 * sqrt(2.0 * a * a + 2.0 * c * c - b * b);
    double m_c = 0.5 * sqrt(2.0 * a * a + 2.0 * b * b - c * c);

    cout << " 3. МЕДИАНЫ ТРЕУГОЛЬНИКА    \n";
    cout << "Медиана m_a (к стороне a) = " << m_a << "\n";
    cout << "Медиана m_b (к стороне b) = " << m_b << "\n";
    cout << "Медиана m_c (к стороне c) = " << m_c << "\n";

    double l_a = (2.0 * sqrt(b * c * p * (p - a))) / (b + c);
    double l_b = (2.0 * sqrt(a * c * p * (p - b))) / (a + c);
    double l_c = (2.0 * sqrt(a * b * p * (p - c))) / (a + b);

    cout << "4. БИССЕКТРИСЫ ТРЕУГОЛЬНИКА    \n";
    cout << "Биссектриса l_a (из вершины A) = " << l_a << "\n";
    cout << "Биссектриса l_b (из вершины B) = " << l_b << "\n";
    cout << "Биссектриса l_c (из вершины C) = " << l_c << "\n";

    double cos_A = (b * b + c * c - a * a) / (2.0 * b * c);
    double cos_B = (a * a + c * c - b * b) / (2.0 * a * c);
    
    double rad_A = acos(cos_A);
    double rad_B = acos(cos_B);
    double rad_C = acos(cos_C);

    double deg_A = rad_A * (180.0 / PI);
    double deg_B = rad_B * (180.0 / PI);
    double deg_C = rad_C * (180.0 / PI);

    cout << "5. УГЛЫ ТРЕУГОЛЬНИКА    \n";
    cout << "Угол A: " << rad_A << " рад. | " << deg_A << " град.\n";
    cout << "Угол B: " << rad_B << " рад. | " << deg_B << " град.\n";
    cout << "Угол C: " << rad_C << " рад. | " << deg_C << " град.\n";

    double r_in = S / p;
    double R_out = (a * b * c) / (4.0 * S);

    cout << "6. РАДИУСЫ ОКРУЖНОСТЕЙ    \n";
    cout << "Радиус вписанной окружности (r) = " << r_in << "\n";
    cout << "Радиус описанной окружности (R) = " << R_out << "\n";

    double L_in = 2.0 * PI * r_in;
    double S_in = PI * r_in * r_in;
    
    double L_out = 2.0 * PI * R_out;
    double S_out = PI * R_out * R_out;

    cout << "7. ПАРАМЕТРЫ ОКРУЖНОСТЕЙ    \n";
    cout << "Вписанная: Длина = " << L_in << ", Площадь = " << S_in << "\n";
    cout << "Описанная: Длина = " << L_out << ", Площадь = " << S_out << "\n";

    cout << "8. ПЕРИМЕТР И ПЛОЩАДЬ ТРЕУГОЛЬНИКА    \n";
    cout << "Периметр (P) = " << P << "\n";
    cout << "Площадь (Способ 1: Герон) = " << S_heron << "\n";
    cout << "Площадь (Способ 2: Координаты) = " << S_coord << "\n";
    cout << "Площадь (Способ 3: Через синус) = " << S_sin << "\n";

    return 0;
}