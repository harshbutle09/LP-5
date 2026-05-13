#include <iostream>
#include <omp.h>
#include <vector>
#include <cstdlib>
using namespace std;

void bubbleSort(int n, vector<int> arr)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}
void bubbleSortP(int n, vector<int> arr)
{
    for (int i = 0; i < n - 1; i++)
    {
#pragma omp parallel for
        for (int j = 0; j < n - 1; j += 2)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
            }
        }
#pragma omp parallel for
        for (int j = 1; j < n - 1; j += 2)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}
void merge(int left, int mid, int right, vector<int> &arr)
{
    int j = left;
    int k = mid + 1;

    vector<int> temp;
    while (j <= mid && k <= right)
    {
        if (arr[j] < arr[k])
        {
            temp.push_back(arr[j]);
            j++;
        }
        else
        {
            temp.push_back(arr[k]);
            k++;
        }
    }

    while (j <= mid)
    {
        temp.push_back(arr[j]);
        j++;
    }
    while (k <= right)
    {
        temp.push_back(arr[k]);
        k++;
    }

    for (int i = 0; i < temp.size(); i++)
    {
        arr[left + i] = temp[i];
    }
}

void mergeSort(int left, int right, vector<int> &arr)
{
    if (left < right)
    {
        int mid = (left + right) / 2;
        mergeSort(left, mid, arr);
        mergeSort(mid + 1, right, arr);

        merge(left, mid, right, arr);
    }
}

void mergeSortP(int left, int right, vector<int> &arr)
{
    if (left < right)
    {
        int mid = (left + right) / 2;

#pragma omp task shared(arr)

        mergeSortP(left, mid, arr);

#pragma omp task shared(arr)

        mergeSortP(mid + 1, right, arr);
#pragma omp taskwait
        merge(left, mid, right, arr);
    }
}

int main()
{
    int n = 15000;
    vector<int> arr1;
    vector<int> arr2;
    vector<int> arr3;
    vector<int> arr4;

    for (int i = 0; i < n; i++)
    {
        int num = rand() % 100000;
        arr1.push_back(num);
        arr2.push_back(num);
        arr3.push_back(num);
        arr4.push_back(num);
    }
    double start, end;

    cout << "-------------------Seq Bubble Sort---------------" << endl;

    start = omp_get_wtime();
    bubbleSort(n, arr1);
    end = omp_get_wtime();

    cout << end - start << endl;

    cout << "-------------------Parallel Bubble Sort---------------" << endl;

    start = omp_get_wtime();
    bubbleSortP(n, arr2);
    end = omp_get_wtime();

    cout << end - start << endl;

    cout << "-------------------Seq Merge Sort---------------" << endl;

    start = omp_get_wtime();
    mergeSort(0, n - 1, arr3);
    end = omp_get_wtime();

    cout << end - start << endl;
    cout << "-------------------Parallel Merge Sort---------------" << endl;

    start = omp_get_wtime();
    mergeSortP(0, n - 1, arr4);
    end = omp_get_wtime();

    cout << end - start << endl;
    return 0;
}