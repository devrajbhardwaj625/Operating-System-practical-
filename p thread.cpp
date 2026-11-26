/*
Write a program to calculate sum of n numbers using Pthreads. A list of n numbers is divided into two smaller list of equal size, two separate threads are used to sum the sub lists.
*/

#include <iostream>
#include <pthread.h>
using namespace std;

int a[100];

class Part {
public:
    int start, end, sum;
};

void* findSum(void* arg) {
    Part* p = (Part*)arg;
    p->sum = 0;
    for (int i = p->start; i < p->end; i++)
        p->sum += a[i];
    return NULL;
}

int main() {
    int n;
    cout << "Enter an even number of elements (max 100): ";
    cin >> n;
    if (n < 2 || n > 100 || n % 2 != 0) {
        cout << "Enter an even number from 2 to 100\n";
        return 1;
    }

    cout << "Enter the numbers: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    Part first, second;
    first.start = 0;
    first.end = n / 2;
    second.start = n / 2;
    second.end = n;

    pthread_t t1, t2;
    if (pthread_create(&t1, NULL, findSum, &first) != 0 ||
        pthread_create(&t2, NULL, findSum, &second) != 0) {
        cout << "Thread creation failed\n";
        return 1;
    }

    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    cout << "Sum of first half = " << first.sum << "\n";
    cout << "Sum of second half = " << second.sum << "\n";
    cout << "Total sum = " << first.sum + second.sum << "\n";
    return 0;
}