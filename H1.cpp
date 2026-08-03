#include <iostream>
#include <vector>
#include <deque>
using namespace std;

void printKMax(vector<int> arr, int n, int k)
{
    deque<int> dq;

    for (int i = 0; i < n; i++)
    {
        // Remove indices that are out of the current window
        while (!dq.empty() && dq.front() <= i - k)
        {
            dq.pop_front();
        }

        // Remove smaller elements from the back
        while (!dq.empty() && arr[dq.back()] <= arr[i])
        {
            dq.pop_back();
        }

        // Add current index
        dq.push_back(i);

        // Print maximum after the first window is formed
        if (i >= k - 1)
        {
            cout << arr[dq.front()] << " ";
        }
    }

    cout << endl;
}

int main()
{
    int T;
    cin >> T;

    while (T--)
    {
        int n, k;
        cin >> n >> k;

        vector<int> arr(n);

        for (int i = 0; i < n; i++)
        {
            cin >> arr[i];
        }

        printKMax(arr, n, k);
    }

    return 0;
}