#include <iostream>
using namespace std;

// Function to find minimum and maximum using Divide and Conquer
void findMinMax(int arr[], int low, int high, int &min, int &max)
{
    // If there is only one element
    if (low == high)
    {
        min = max = arr[low];
        return;
    }

    // If there are two elements
    if (high == low + 1)
    {
        if (arr[low] < arr[high])
        {
            min = arr[low];
            max = arr[high];
        }
        else
        {
            min = arr[high];
            max = arr[low];
        }
        return;
    }

    // Divide the array into two halves
    int mid = (low + high) / 2;

    int min1, max1;
    int min2, max2;

    // Recursively find min and max in left half
    findMinMax(arr, low, mid, min1, max1);

    // Recursively find min and max in right half
    findMinMax(arr, mid + 1, high, min2, max2);

    // Combine the results
    min = (min1 < min2) ? min1 : min2;
    max = (max1 > max2) ? max1 : max2;
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    int arr[n];

    cout << "Enter elements:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int min, max;

    findMinMax(arr, 0, n - 1, min, max);

    cout << "\nMinimum element = " << min << endl;
    cout << "Maximum element = " << max << endl;

    return 0;
}