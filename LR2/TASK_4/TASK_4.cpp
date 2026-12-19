#include <iostream> 

using namespace std;

int main() {

	int x, y;
    double a, b, c, k;
	cout << "Введите значение x: "; 
	cin >> x; 
	cout << "Введите значение y: "; 
	cin >> y;
		if ( y > x) { 
		 x = 0;
		}
		if ( y < x) {
		 y = 0;
        	}
		if ( y == x) {
		 x = 0; y = 0;
        	}
	cout << "Задайте значение k: ";
	cin >> k;
	cout << "Задайте значение a: ";
        cin >> a;
	cout << "Задайте значение b: ";
        cin >> b;
	cout << "Задайте значение c: ";
        cin >> c;
		if ( a > b && a > c) {
                    a = a - k;
		}
 		if ( b > c && b > a) {
                    b = b - k;
		}
 		if ( c > a && c > b) {
                    c = c - k;
		}
 cout << "x = " << x << "\n" << "y = " << y << "\n" << "a = " << a << "\n" << "b = " << b << "\n" << "c = " << c << endl;
    return 0;
}