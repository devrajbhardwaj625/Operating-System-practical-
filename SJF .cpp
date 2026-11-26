/*
Write a program to implement SJF scheduling algorithm.
*/

#include <iostream>
using namespace std;

int main() {
    int n, at[20], bt[20];
    bool done[20] = {false};
    int time = 0, completed = 0;
    float totalWT = 0, totalTAT = 0;

    cout << "Enter number of processes (max 20): ";
    cin >> n;
    if (n < 1 || n > 20) {
        cout << "Enter 1 to 20 only\n";
        return 1;
    }

    for (int i = 0; i < n; i++) {
        cout << "Arrival and burst time of P" << i + 1 << ": ";
        cin >> at[i] >> bt[i];
    }

    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    while (completed < n) {
        int s = -1;   // shortest available process

        for (int i = 0; i < n; i++) {
            if (!done[i] && at[i] <= time) {
                if (s == -1 || bt[i] < bt[s])
                    s = i;
            }
        }

        if (s == -1) {    // no process has arrived
            time++;
            continue;
        }

        time += bt[s];
        int tat = time - at[s];
        int wt = tat - bt[s];
        totalTAT += tat;
        totalWT += wt;
        done[s] = true;
        completed++;

        cout << "P" << s + 1 << "\t" << at[s] << "\t" << bt[s]
             << "\t" << time << "\t" << tat << "\t" << wt << "\n";
    }

    cout << "Average waiting time = " << totalWT / n << "\n";
    cout << "Average turnaround time = " << totalTAT / n << "\n";
    return 0;
}