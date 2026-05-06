#include <iostream>
using namespace std;

int main()
{
    int n, capacity;

    cout << "Enter number of items: ";
    cin >> n;

    int profit[n], weight[n];

    cout << "Enter profits of items:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> profit[i];
    }

    cout << "Enter weights of items:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> weight[i];
    }

    cout << "Enter knapsack capacity: ";
    cin >> capacity;

    // DP table
    int K[n + 1][capacity + 1];

    // Build table K[][]
    for (int i = 0; i <= n; i++)
    {
        for (int w = 0; w <= capacity; w++)
        {
            // Base case
            if (i == 0 || w == 0)
            {
                K[i][w] = 0;
            }

            // If item can be included
            else if (weight[i - 1] <= w)
            {
                K[i][w] = max(
                    profit[i - 1] + K[i - 1][w - weight[i - 1]],
                    K[i - 1][w]);
            }

            // Item cannot be included
            else
            {
                K[i][w] = K[i - 1][w];
            }
        }
    }

    cout << "\nMaximum Profit = " << K[n][capacity] << endl;

    return 0;
}