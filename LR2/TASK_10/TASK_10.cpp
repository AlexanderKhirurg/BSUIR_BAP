#include <iostream>
#include <cmath>
#include <string>

using namespace std;

string checkCircles(double x1, double y1, double r, double x2, double y2, double R);


int main() {
    double x1, y1, r;
    double x2, y2, R;

    cout << "Введите параметры первого круга M1 (x1 y1 r): ";
    cin >> x1 >> y1 >> r;

    cout << "Введите параметры второго круга M2 (x2 y2 R): ";
    cin >> x2 >> y2 >> R;

    cout << checkCircles(x1, y1, r, x2, y2, R) << endl;

    return 0;
}

string checkCircles(double x1, double y1, double r, double x2, double y2, double R) {
    double d = sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));

    if (d + r <= R) {
        return "Да";
    } else if (d + R <= r) {
        return "Да, но справедливо обратное для двух фигур";
    } else if (d < R + r && d > abs(R - r)) {
        return "Фигуры пересекаются";
    } else {
        return "Ни одно условие не выполнено";
    }
     return 0;
}
