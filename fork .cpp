#include <iostream>
#include <unistd.h>
#include <sys/wait.h>
using namespace std;

int main() {
    int pid;

    // i. same program, same code
    cout << "--- Same code ---" << endl;
    pid = fork();
    if (pid < 0)
        return 1;
    cout << "Hello from PID " << getpid() << endl;
    if (pid == 0)
        return 0;      // child ends here
    wait(NULL);

    // ii. same program, different code
    cout << "--- Different code ---" << endl;
    pid = fork();
    if (pid < 0)
        return 1;
    if (pid == 0) {
        cout << "I am the child" << endl;
        return 0;
    }
    else {
        cout << "I am the parent" << endl;
        wait(NULL);
    }

    // iii. parent waits for child
    cout << "--- Parent waits ---" << endl;
    pid = fork();
    if (pid < 0)
        return 1;
    if (pid == 0) {
        cout << "Child is working" << endl;
        sleep(2);
        cout << "Child finished" << endl;
        return 0;
    }
    wait(NULL);
    cout << "Parent finished" << endl;
    return 0;
}