#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>

using namespace std;

int main() {
    cout << "Задание 2" << endl;
    
    int n = 1000000;
    
    srand(time(0));
    
    int* arr = new int[n];
    
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000000 + 1;
    }
    
    cout << "Массив создан" << endl;
    
    auto start = chrono::high_resolution_clock::now();
    int min_el = arr[0];
    int max_el = arr[0];
    
    for (int i = 1; i < n; i++) {
        if (arr[i] < min_el) {
            min_el = arr[i];
        }
        if (arr[i] > max_el) {
            max_el = arr[i];
        }
    }
    
    auto end = chrono::high_resolution_clock::now();
    auto time = chrono::duration_cast<chrono::microseconds>(end - start);
    
    cout << "Минимум: " << min_el << endl;
    cout << "Максимум: " << max_el << endl;
    cout << "Время: " << time.count() << " микросекунд" << endl;
    
    delete[] arr;
    
    return 0;
}
