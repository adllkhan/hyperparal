#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <omp.h>

using namespace std;

int main() {
    cout << "Задание 4" << endl;
    
    int n = 5000000;
    
    cout << "Потоков: " << omp_get_max_threads() << endl;
    
    srand(time(0));
    
    int* arr = new int[n];
    
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 1000 + 1;
    }
    
    auto start1 = chrono::high_resolution_clock::now();
    
    long long sum1 = 0;
    for (int i = 0; i < n; i++) {
        sum1 = sum1 + arr[i];
    }
    double avg1 = (double)sum1 / n;
    
    auto end1 = chrono::high_resolution_clock::now();
    auto time1 = chrono::duration_cast<chrono::microseconds>(end1 - start1);
    
    cout << endl << "Последовательный:" << endl;
    cout << "Сумма: " << sum1 << endl;
    cout << "Среднее: " << avg1 << endl;
    cout << "Время: " << time1.count() << " мкс" << endl;
    
    auto start2 = chrono::high_resolution_clock::now();
    
    long long sum2 = 0;
    
    #pragma omp parallel for reduction(+:sum2)
    for (int i = 0; i < n; i++) {
        sum2 = sum2 + arr[i];
    }
    double avg2 = (double)sum2 / n;
    
    auto end2 = chrono::high_resolution_clock::now();
    auto time2 = chrono::duration_cast<chrono::microseconds>(end2 - start2);
    
    cout << endl << "Параллельный (OpenMP с редукцией):" << endl;
    cout << "Сумма: " << sum2 << endl;
    cout << "Среднее: " << avg2 << endl;
    cout << "Время: " << time2.count() << " мкс" << endl;
    
    cout << endl << "Ускорение: " << (double)time1.count() / time2.count() << "x" << endl;
    
    delete[] arr;
    
    return 0;
}
