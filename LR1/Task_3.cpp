#include <iostream>
#include <math.h>

int main() {

    double start, end, step;

        std::cout << "Введите начальное сюда значение x: ";
        std::cin >> start; 
        std::cout << "Введите конечное значение x: ";
        std::cin >> end;
        std::cout << "Введите шаг: ";
        std::cin >> step;
    for (double x = start; x <= end; x += step) {

 double y = sin(x);

 std::cout << x << " | " << y << std::endl;
}
 return 0;
}
