#include <iostream>

using namespace std;

int main() {
    int h1, min1, h2, min2;
    
    cin >> h1 >> min1 >> h2 >> min2;
    
    int start_minutes = h1 * 60 + min1;
    int end_minutes = h2 * 60 + min2;
    
    if (end_minutes < start_minutes) {
        end_minutes += 24 * 60;
    }
    
    int diff_minutes = end_minutes - start_minutes;
    
    int hours = diff_minutes / 60;
    int minutes = diff_minutes % 60;
    
    cout << hours << " часов " << minutes << " минут" << endl;
    
    return 0;
}
