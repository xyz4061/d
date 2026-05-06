#include <iostream>
#include <climits>
using namespace std;

#define MAX 10

int n;
int cost[MAX][MAX];

int finalPath[MAX + 1];
bool visited[MAX];

int finalCost = INT_MAX;

// Function to copy current path to final path
void copyPath(int currPath[])
{
    for (int i = 0; i < n; i++)
    {
        finalPath[i] = currPath[i];
    }

    finalPath[n] = currPath[0];
}

// Function to calculate minimum edge cost of a vertex
int firstMin(int i)
{
    int min = INT_MAX;

    for (int k = 0; k < n; k++)
    {
        if (cost[i][k] < min && i != k)
        {
            min = cost[i][k];
        }
    }

    return min;
}

// Function to calculate second minimum edge cost
int secondMin(int i)
{
    int first = INT_MAX, second = INT_MAX;

    for (int j = 0; j < n; j++)
    {
        if (i == j)
            continue;

        if (cost[i][j] <= first)
        {
            second = first;
            first = cost[i][j];
        }
        else if (cost[i][j] < second && cost[i][j] != first)
        {
            second = cost[i][j];
        }
    }

    return second;
}

// Branch and Bound Function
void TSP(int currBound, int currWeight,
         int level, int currPath[])
{
    // Base case
    if (level == n)
    {
        if (cost[currPath[level - 1]][currPath[0]] != 0)
        {
            int currRes = currWeight +
                          cost[currPath[level - 1]][currPath[0]];

            if (currRes < finalCost)
            {
                copyPath(currPath);
                finalCost = currRes;
            }
        }

        return;
    }

    // Try all vertices
    for (int i = 0; i < n; i++)
    {
        if (cost[currPath[level - 1]][i] != 0 &&
            visited[i] == false)
        {
            int temp = currBound;

            currWeight += cost[currPath[level - 1]][i];

            // Compute new bound
            if (level == 1)
            {
                currBound -= ((firstMin(currPath[level - 1]) +
                               firstMin(i)) / 2);
            }
            else
            {
                currBound -= ((secondMin(currPath[level - 1]) +
                               firstMin(i)) / 2);
            }

            // Check promising node
            if (currBound + currWeight < finalCost)
            {
                currPath[level] = i;
                visited[i] = true;

                TSP(currBound, currWeight,
                    level + 1, currPath);
            }

            // Backtrack
            currWeight -= cost[currPath[level - 1]][i];
            currBound = temp;

            for (int j = 0; j < n; j++)
            {
                visited[j] = false;
            }

            for (int j = 0; j < level; j++)
            {
                visited[currPath[j]] = true;
            }
        }
    }
}

// Function to solve TSP
void solveTSP()
{
    int currPath[MAX + 1];

    int currBound = 0;

    // Compute initial bound
    for (int i = 0; i < n; i++)
    {
        currBound += (firstMin(i) + secondMin(i));
    }

    currBound = (currBound & 1) ?
                currBound / 2 + 1 :
                currBound / 2;

    // Initialize visited array
    for (int i = 0; i < n; i++)
    {
        visited[i] = false;
    }

    visited[0] = true;
    currPath[0] = 0;

    TSP(currBound, 0, 1, currPath);

    // Print result
    cout << "\nMinimum Cost = " << finalCost << endl;

    cout << "Path: ";

    for (int i = 0; i <= n; i++)
    {
        cout << finalPath[i] << " ";
    }

    cout << endl;
}

int main()
{
    cout << "Enter number of cities: ";
    cin >> n;

    cout << "Enter cost matrix:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> cost[i][j];
        }
    }

    solveTSP();

    return 0;
}