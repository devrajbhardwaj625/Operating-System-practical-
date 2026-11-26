/*
Write a program to report behaviour of Linux kernel including information on configured memory, amount of free and used memory. (Memory information)
*/

#include <iostream>
#include <stdlib.h>
using namespace std;

int main() {
    cout << "--- Report of Linux Server ---\n";
    cout << "---------- MENU ----------\n";
    cout << "1. Information on configured memory\n";
    cout << "2. Memory information (used and free)\n";

    int ch;
    cout << "Enter your choice: ";
    cin >> ch;

    switch (ch) {
    case 1: {
        cout << "Configured Memory\n" << flush;
        system("cat /proc/meminfo");
        break;
    }
    case 2: {
        cout << "Info of used and free memory\n" << flush;
        system("free -h");
        break;
    }
    default: {
        cout << "Error...\n";
    }
    }
    return 0;
}