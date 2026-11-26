/*
Write a program to implement first-fit, best-fit and worst-fit allocation strategies
*/

#include <iostream>
using namespace std;

// type: 1 = first fit, 2 = best fit, 3 = worst fit
void allocate(int block[], int m, int process[], int n, int type) {
    int b[20];
    for (int j = 0; j < m; j++)
        b[j] = block[j];      // work on a copy

    for (int i = 0; i < n; i++) {
        int s = -1;           // selected block

        for (int j = 0; j < m; j++) {
            if (b[j] >= process[i]) {
                if (s == -1)
                    s = j;
                else if (type == 2 && b[j] < b[s])
                    s = j;
                else if (type == 3 && b[j] > b[s])
                    s = j;
            }
        }

        cout << "P" << i + 1 << " (" << process[i] << ") -> ";
        if (s == -1)
            cout << "Not allocated\n";
        else {
            b[s] -= process[i];
            cout << "Block " << s + 1 << ", remaining " << b[s] << "\n";
        }
    }
}

int main() {
    int block[20], process[20], m, n;

    cout << "Number of blocks and processes (max 20): ";
    cin >> m >> n;
    if (m < 1 || m > 20 || n < 1 || n > 20) {
        cout << "Enter 1 to 20 only\n";
        return 1;
    }

    cout << "Enter block sizes: ";
    for (int i = 0; i < m; i++)
        cin >> block[i];

    cout << "Enter process sizes: ";
    for (int i = 0; i < n; i++)
        cin >> process[i];

    cout << "\nFirst Fit\n";
    allocate(block, m, process, n, 1);
    cout << "\nBest Fit\n";
    allocate(block, m, process, n, 2);
    cout << "\nWorst Fit\n";
    allocate(block, m, process, n, 3);
    return 0;
}