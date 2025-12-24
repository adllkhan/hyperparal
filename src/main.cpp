#include <omp.h>

#include <chrono>
#include <cstdlib>
#include <ctime>
#include <iostream>

using namespace std;

int main() {
    cout << "Assignment 1" << endl;
    cout << "Потоков OpenMP: " << omp_get_max_threads() << endl;

    srand(time(0));

    cout << endl << "=== Задание 1 ===" << endl;

    int n1 = 50000;
    int* arr1 = new int[n1];

    for (int i = 0; i < n1; i++) {
        arr1[i] = rand() % 100 + 1;
    }

    cout << "Первые 10: ";
    for (int i = 0; i < 10; i++) {
        cout << arr1[i] << " ";
    }
    cout << endl;

    long long sum1 = 0;
    for (int i = 0; i < n1; i++) {
        sum1 = sum1 + arr1[i];
    }

    cout << "Среднее: " << (double)sum1 / n1 << endl;

    delete[] arr1;

    cout << endl << "=== Задание 2 ===" << endl;

    int n2 = 1000000;
    int* arr2 = new int[n2];

    for (int i = 0; i < n2; i++) {
        arr2[i] = rand() % 1000000 + 1;
    }

    auto start2 = chrono::high_resolution_clock::now();

    int min2 = arr2[0];
    int max2 = arr2[0];
    for (int i = 1; i < n2; i++) {
        if (arr2[i] < min2) min2 = arr2[i];
        if (arr2[i] > max2) max2 = arr2[i];
    }

    auto end2 = chrono::high_resolution_clock::now();
    auto time2 = chrono::duration_cast<chrono::microseconds>(end2 - start2);

    cout << "Min: " << min2 << ", Max: " << max2 << endl;
    cout << "Время: " << time2.count() << " мкс" << endl;

    delete[] arr2;

    cout << endl << "=== Задание 3 ===" << endl;

    int n3 = 1000000;
    int* arr3 = new int[n3];

    for (int i = 0; i < n3; i++) {
        arr3[i] = rand() % 1000000 + 1;
    }

    auto start3a = chrono::high_resolution_clock::now();
    int min3a = arr3[0], max3a = arr3[0];
    for (int i = 1; i < n3; i++) {
        if (arr3[i] < min3a) min3a = arr3[i];
        if (arr3[i] > max3a) max3a = arr3[i];
    }
    auto end3a = chrono::high_resolution_clock::now();
    auto time3a = chrono::duration_cast<chrono::microseconds>(end3a - start3a);

    cout << "Последовательный: " << time3a.count() << " мкс" << endl;

    auto start3b = chrono::high_resolution_clock::now();
    int min3b = arr3[0], max3b = arr3[0];

#pragma omp parallel for reduction(min : min3b) reduction(max : max3b)
    for (int i = 1; i < n3; i++) {
        if (arr3[i] < min3b) min3b = arr3[i];
        if (arr3[i] > max3b) max3b = arr3[i];
    }
    auto end3b = chrono::high_resolution_clock::now();
    auto time3b = chrono::duration_cast<chrono::microseconds>(end3b - start3b);

    cout << "Параллельный: " << time3b.count() << " мкс" << endl;
    cout << "Ускорение: " << (double)time3a.count() / time3b.count() << "x" << endl;

    delete[] arr3;

    cout << endl << "=== Задание 4 ===" << endl;

    int n4 = 5000000;
    int* arr4 = new int[n4];

    for (int i = 0; i < n4; i++) {
        arr4[i] = rand() % 1000 + 1;
    }

    auto start4a = chrono::high_resolution_clock::now();
    long long sum4a = 0;
    for (int i = 0; i < n4; i++) {
        sum4a = sum4a + arr4[i];
    }
    auto end4a = chrono::high_resolution_clock::now();
    auto time4a = chrono::duration_cast<chrono::microseconds>(end4a - start4a);

    cout << "Последовательный: " << time4a.count() << " мкс, среднее = " << (double)sum4a / n4
         << endl;

    auto start4b = chrono::high_resolution_clock::now();
    long long sum4b = 0;

#pragma omp parallel for reduction(+ : sum4b)
    for (int i = 0; i < n4; i++) {
        sum4b = sum4b + arr4[i];
    }
    auto end4b = chrono::high_resolution_clock::now();
    auto time4b = chrono::duration_cast<chrono::microseconds>(end4b - start4b);

    cout << "Параллельный: " << time4b.count() << " мкс, среднее = " << (double)sum4b / n4 << endl;
    cout << "Ускорение: " << (double)time4a.count() / time4b.count() << "x" << endl;

    delete[] arr4;

    cout << endl << "Готово!" << endl;

    return 0;
}
