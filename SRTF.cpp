/*
Write a program to implement SRTF scheduling algorithm
*/

#include <iostream>
using namespace std;

int main() {
    int n, at[20], bt[20], rt[20], ct[20];

    cout << "Enter number of processes (max 20): ";
    cin >> n;
    if (n < 1 || n > 20) {
        cout << "Enter 1 to 20 only\n";
        return 1;
    }

    for (int i = 0; i < n; i++) {
        cout << "Arrival and burst time of P" << i + 1 << ": ";
        cin >> at[i] >> bt[i];
        rt[i] = bt[i];   // remaining time
    }

    int time = 0, completed = 0;

    while (completed < n) {
        int s = -1;

        for (int i = 0; i < n; i++) {
            if (at[i] <= time && rt[i] > 0) {
                if (s == -1 || rt[i] < rt[s])
                    s = i;
            }
        }

        time++;           // one time unit passes
        if (s == -1)      // CPU is idle
            continue;

        rt[s]--;
        if (rt[s] == 0) {
            ct[s] = time;
            completed++;
        }
    }

    float totalWT = 0, totalTAT = 0;
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++) {
        int tat = ct[i] - at[i];
        int wt = tat - bt[i];
        totalTAT += tat;
        totalWT += wt;
        cout << "P" << i + 1 << "\t" << at[i] << "\t" << bt[i]
             << "\t" << ct[i] << "\t" << tat << "\t" << wt << "\n";
    }

    cout << "Average waiting time = " << totalWT / n << "\n";
    cout << "Average turnaround time = " << totalTAT / n << "\n";
    return 0;
}