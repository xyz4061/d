#include <iostream>
#include <algorithm>
using namespace std;

int main()
{
    int n;

    cout << "Enter number of files: ";
    cin >> n;

    int files[n];

    cout << "Enter file sizes:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> files[i];
    }

    // Sort file sizes in ascending order (Greedy Approach)
    sort(files, files + n);

    int cumulativeSum = 0;
    int totalRetrievalTime = 0;

    cout << "\nOptimal Order of Storing Files:\n";

    for (int i = 0; i < n; i++)
    {
        cout << files[i] << " ";

        cumulativeSum += files[i];
        totalRetrievalTime += cumulativeSum;
    }

    float MRT = (float)totalRetrievalTime / n;

    cout << "\n\nTotal Retrieval Time = " << totalRetrievalTime;
    cout << "\nMean Retrieval Time = " << MRT << endl;

    return 0;
}