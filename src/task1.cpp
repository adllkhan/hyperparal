#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

int main() {
    cout << "Задание 1" << endl;
    
    int n = 50000;
    
    srand(time(0));
    
    int* arr = new int[n];
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100 + 1;
    }
    
    cout << "Первые 10 элементов: ";
    for (int i = 0; i < 10; i++) {
        cout << arr[i] << " ";
    }
    cout << endl;
    
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        sum = sum + arr[i];
    }
    
    double avg = (double)sum / n;
    
    cout << "Сумма: " << sum << endl;
    cout << "Среднее: " << avg << endl;
    
    delete[] arr;
    
    return 0;
}
