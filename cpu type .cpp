/*
Write a program to report the behaviour/information of the Linux kernel, including kernel version, CPU type and CPU information.
*/

#include <iostream>
#include <stdlib.h>
using namespace std;

int main()
{
    cout << "---------- MENU ----------\n";
    cout << "1. Kernel Version\n";
    cout << "2. CPU Type\n";
    cout << "3. CPU Information\n";

    int n;
    cout << "Enter your choice: ";
    cin >> n;

    if (n == 1) {
        system("cat /proc/sys/kernel/osrelease");
    }
    else if (n == 2) {
        system("cat /proc/cpuinfo | grep 'model name'");
    }
    else if (n == 3) {
        system("cat /proc/cpuinfo");
    }
    else {
        cout << "Invalid choice!\n";
    }
    return 0;
}