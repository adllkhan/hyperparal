#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <omp.h>

using namespace std;

int main() {
    cout << "Задание 3" << endl;
    
    int n = 1000000;
    
    cout << "Потоков: " << omp_get_max_threads() << endl;
    
    srand(time(0));
    
    int* arr = new int[n];
    
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000000 + 1;
    }
    
    auto start1 = chrono::high_resolution_clock::now();
    
    int min1 = arr[0];
    int max1 = arr[0];
    
    for (int i = 1; i < n; i++) {
        if (arr[i] < min1) min1 = arr[i];
        if (arr[i] > max1) max1 = arr[i];
    }
    
    auto end1 = chrono::high_resolution_clock::now();
    auto time1 = chrono::duration_cast<chrono::microseconds>(end1 - start1);
    
    cout << endl << "Последовательный:" << endl;
    cout << "Min = " << min1 << ", Max = " << max1 << endl;
    cout << "Время: " << time1.count() << " мкс" << endl;
    
    auto start2 = chrono::high_resolution_clock::now();
    
    int min2 = arr[0];
    int max2 = arr[0];
    
    #pragma omp parallel for reduction(min:min2) reduction(max:max2)
    for (int i = 1; i < n; i++) {
        if (arr[i] < min2) min2 = arr[i];
        if (arr[i] > max2) max2 = arr[i];
    }
    
    auto end2 = chrono::high_resolution_clock::now();
    auto time2 = chrono::duration_cast<chrono::microseconds>(end2 - start2);
    
    cout << endl << "Параллельный (OpenMP):" << endl;
    cout << "Min = " << min2 << ", Max = " << max2 << endl;
    cout << "Время: " << time2.count() << " мкс" << endl;
    
    cout << endl << "Ускорение: " << (double)time1.count() / time2.count() << "x" << endl;
    
    delete[] arr;
    
    return 0;
}
