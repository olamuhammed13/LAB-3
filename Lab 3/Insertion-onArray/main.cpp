
//InsertionSort on Array

#include <iostream>
using namespace std;

void InsertionSort(int arr[], int n)
{
    for (int i = 1; i < n; i++)
    {
        int Target = arr[i];
        int j = i - 1;

        while (j >= 0 && arr[j] > Target)
        {
            arr[j + 1] = arr[j];
            j--;
        }

        arr[j + 1] = Target;
    }
}

void Display(int arr[], int n)
{
    for (int i = 0; i < n; i++)
        cout << arr[i] << "\t";
    cout << endl;
}

int main()
{
    int arr[] = {5, 2, 9, 1};
    int n = sizeof(arr) / sizeof(arr[0]);

    Display(arr, n);          // 5 2 9 1
    InsertionSort(arr, n);
    Display(arr, n);          // 1 2 5 9

    return 0;
}
