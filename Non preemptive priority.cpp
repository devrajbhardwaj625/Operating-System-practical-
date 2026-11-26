/*
Write a program to implement non-preemptive priority-based scheduling algorithm.
*/

#include <iostream>
using namespace std;

int main() {
    int n, at[20], bt[20], pr[20];
    bool done[20] = {false};

    cout << "Enter number of processes (max 20): ";
    cin >> n;
    if (n < 1 || n > 20) {
        cout << "Enter 1 to 20 only\n";
        return 1;
    }

    for (int i = 0; i < n; i++) {
        cout << "Arrival, burst and priority of P" << i + 1 << ": ";
        cin >> at[i] >> bt[i] >> pr[i];
    }

    int time = 0, completed = 0;
    float totalWT = 0, totalTAT = 0;

    cout << "\nProcess\tAT\tBT\tPR\tCT\tTAT\tWT\n";

    while (completed < n) {
        int h = -1;   // highest priority process

        for (int i = 0; i < n; i++) {
            if (!done[i] && at[i] <= time) {
                if (h == -1 || pr[i] < pr[h] ||
                    (pr[i] == pr[h] && at[i] < at[h]))
                    h = i;
            }
        }

        if (h == -1) {    // CPU is idle
            time++;
            continue;
        }

        time += bt[h];
        int tat = time - at[h];
        int wt = tat - bt[h];
        totalTAT += tat;
        totalWT += wt;
        done[h] = true;
        completed++;

        cout << "P" << h + 1 << "\t" << at[h] << "\t" << bt[h]
             << "\t" << pr[h] << "\t" << time << "\t" << tat
             << "\t" << wt << "\n";
    }

    cout << "Average waiting time = " << totalWT / n << "\n";
    cout << "Average turnaround time = " << totalTAT / n << "\n";
    return 0;
}