#include <iostream>
#include <cstdlib>
#include <fstream>
#include <chrono>
#include <cmath>
using namespace std::chrono;
using namespace std;
void printArr(long long *a, const int n){
    for(int i = 0; i < n ;i++){
        cout<<a[i]<<' ';
    }
    cout<<endl;
}
//Quick Sort
void QuickSort(int *a, const int left, const int right){
    int pivot, i, j;
    if(left < right){
        i = left;
        j = right + 1;
        pivot = a[left];
        do{
            do{
                i++;
            }while(i <= right &&a[i] < pivot);
            do{
                j--;
            }while(a[j] > pivot);
            if(i < j) swap(a[i], a[j]);
        }while(i < j);
        swap(a[left], a[j]);
        QuickSort(a, left, j - 1);
        QuickSort(a, j + 1, right);
    }
}

//Merger Sort
void Merge(int *init, int *result, const int l, const int m, const int n) {
    int i1 = l, i2 = m + 1, iResult = l;
    while (i1 <= m && i2 <= n) {
        if (init[i1] <= init[i2]) {
            result[iResult++] = init[i1++];
        } else {
            result[iResult++] = init[i2++];
        }
    }
    while (i1 <= m) result[iResult++] = init[i1++];
    while (i2 <= n) result[iResult++] = init[i2++];
}
void MergePass(int *init, int *result, const int n, const int s) {
    int i = 0;
    for (i = 0; i <= n - 2 * s; i += 2 * s) {
        Merge(init, result, i, i + s - 1, i + 2 * s - 1);
    }
    if (i + s < n) {
        Merge(init, result, i, i + s - 1, n - 1);
    } else {
        for (int j = i; j < n; j++) {
            result[j] = init[j];
        }
    }
}
void MergeSort(int *a, const int n) {
    int *temp = new int[n];
    for (int l = 1; l < n; l *= 2) {
        MergePass(a, temp, n, l);
        
        l *= 2;
        if (l < n) {
            MergePass(temp, a, n, l);
        } else {
            for (int i = 0; i < n; i++) a[i] = temp[i];
        }
    }
    delete[] temp;
}
//HeapSort
void Adjust(int *a, const int root, const int n){
    int e = a[root];
    int j;
    for(j = 2 * root + 1; j <= n ; j = 2 * j + 1){
        if(j < n && a[j] < a[j+1] )j++;
        if(e >= a[j]) break;
        a[(j-1)/2] = a[j];
    }
    a[(j-1)/2] = e;
}
void HeapSort(int *a, const int n){
    for(int i = (n-2)/2; i >= 0; i--){
        Adjust(a, i, n-1);
    }
    for(int i = n-1; i > 0; i--){
        swap(a[0], a[i]);
        Adjust(a, 0, i-1);
    }
}
/*
給我一個c++ 程式
我已有陣列int exp_num_amount[5] = {10, 100, 1000, 10000, 100000}
根據其值決定執行多少次int randnum = rand%exp_num_amount[i] + 1
並將其輸出到amount_{exp_num_amount[I]}.csv
同時也要要可以將檔案輸入成陣列的程式
*/
void generateAndSave(int amount) {
    string fileName = "amount_" + to_string(amount) + ".csv";
    ofstream outFile(fileName);
    for (int i = 0; i < amount; i++) {
        int randNum = (rand() % amount) + 1;
        outFile << randNum;
        if (i < amount - 1) outFile << ",";
    }
    outFile.close();
}
int* readCSVToArray(int amount) {
    string fileName = "amount_" + to_string(amount) + ".csv";
    ifstream inFile(fileName);
    int* data = new int[amount];
    string temp;
    int idx = 0;
    while (getline(inFile, temp, ',') && idx < amount) {
        data[idx++] = stoi(temp);
    }
    inFile.close();
    return data;
}
int main() {
    const int exp = 10;
    // 直接在宣告時初始化
    int exp_num_amount[exp] = {
        10000, 
        (int)(10000 * pow(3, 1)), 
        (int)(10000 * pow(3, 2)),
        (int)(10000 * pow(3, 3)),
        (int)(10000 * pow(3, 4)),
        (int)(10000 * pow(3, 5)),
        (int)(10000 * pow(3, 6)),
        (int)(10000 * pow(3, 7)),
        (int)(10000 * pow(3, 8)),
        (int)(10000 * pow(3, 9))
    };
    srand(static_cast<unsigned int>(time(0)));
    for (int i = 0; i < exp; i++) {
        generateAndSave(exp_num_amount[i]);
    }
    //QuickSort
    long long quicksort_times[exp];
    for(int i = 0 ; i < exp; i++){
        int *quicksort_arr = readCSVToArray(exp_num_amount[i]);
        auto start = high_resolution_clock::now();
        QuickSort(quicksort_arr, 0, exp_num_amount[i] );
        auto end = high_resolution_clock::now();
        long long t = duration_cast<microseconds>(end - start).count();
        cout<<t<<endl;
        string fileName = "quicksorted_" + to_string(exp_num_amount[i]) + ".csv";
        ofstream outFile(fileName);
        for (int j = 0; j < exp_num_amount[i]; j++) {
            outFile << quicksort_arr[j];
            if (j < exp_num_amount[i] - 1) outFile << ",";
        }
        outFile.close();
        delete[] quicksort_arr;
        quicksort_times[i] = t;
    }
    cout<<"Quick Sort:"<<endl;
    printArr(quicksort_times, exp);

    //MergeSort
    long long mergesort_times[exp];
    for(int i = 0 ; i < exp; i++){
        int *mergesort_arr = readCSVToArray(exp_num_amount[i]);
        auto start = high_resolution_clock::now();
        MergeSort(mergesort_arr, exp_num_amount[i] );
        auto end = high_resolution_clock::now();
        long long t = duration_cast<microseconds>(end - start).count();
        cout<<t<<endl;
        string fileName = "mergesorted_" + to_string(exp_num_amount[i]) + ".csv";
        ofstream outFile(fileName);
        for (int j = 0; j < exp_num_amount[i]; j++) {
            outFile << mergesort_arr[j];
            if (j < exp_num_amount[i] - 1) outFile << ",";
        }
        outFile.close();
        delete[] mergesort_arr;
        mergesort_times[i] = t;
    }
    cout<<"Merge Sort:"<<endl;
    printArr(mergesort_times, exp);

    //HeapSort
    long long heapsort_times[exp];
    for(int i = 0 ; i < exp; i++){
        int *heapsort_arr = readCSVToArray(exp_num_amount[i]);
        auto start = high_resolution_clock::now();
        HeapSort(heapsort_arr, exp_num_amount[i] );
        auto end = high_resolution_clock::now();
        long long t = duration_cast<microseconds>(end - start).count();
        cout<<t<<endl;
        string fileName = "heapsorted_" + to_string(exp_num_amount[i]) + ".csv";
        ofstream outFile(fileName);
        for (int j = 0; j < exp_num_amount[i]; j++) {
            outFile << heapsort_arr[j];
            if (j < exp_num_amount[i] - 1) outFile << ",";
        }
        outFile.close();
        delete[] heapsort_arr;
        heapsort_times[i] = t;
    }
    cout<<"Heap Sort:"<<endl;
    printArr(heapsort_times, exp);

    return 0;
}