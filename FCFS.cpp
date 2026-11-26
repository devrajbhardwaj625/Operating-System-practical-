/*
Write a program to implement FCFS scheduling algorithm.
*/

#include <iostream>
using namespace std;

int main() {
    int n, at[20], bt[20], ct, tat, wt;
    int time = 0;
    float totalWT = 0, totalTAT = 0;

    cout << "Enter number of processes (max 20): ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        cout << "Arrival and burst time of P" << i + 1 << ": ";
        cin >> at[i] >> bt[i];
    }

    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++) {
        if (time < at[i])
            time = at[i];          // CPU is idle

        time = time + bt[i];
        ct = time;                 // completion time
        tat = ct - at[i];          // turnaround time
        wt = tat - bt[i];          // waiting time

        totalWT += wt;
        totalTAT += tat;

        cout << "P" << i + 1 << "\t" << at[i] << "\t" << bt[i]
             << "\t" << ct << "\t" << tat << "\t" << wt << "\n";
    }

    cout << "Average waiting time = " << totalWT / n << "\n";
    cout << "Average turnaround time = " << totalTAT / n << "\n";
    return 0;
}