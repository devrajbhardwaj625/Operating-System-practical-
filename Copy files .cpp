/*
Write a program to copy files using system calls.
*/

//COPYING FILES
#include <iostream>
#include <string>
#include <stdexcept>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
using namespace std;

#define BUFFSIZE 200

int main()
{
    string source, destination;
    int fd1 = -1, fd2 = -1;
    int status = 0;

    cout << "Enter the source file from which you want to read : ";
    cin >> source;
    cout << "Enter the destination file in which you want to write : ";
    cin >> destination;

    try
    {
        // open the source first, so destination is untouched if this fails
        fd1 = open(source.c_str(), O_RDONLY);
        if (fd1 == -1)
            throw runtime_error("Cannot open source file");

        // stop if both names refer to the same file
        struct stat s, d;
        if (fstat(fd1, &s) == 0 && stat(destination.c_str(), &d) == 0 &&
            s.st_dev == d.st_dev && s.st_ino == d.st_ino)
            throw runtime_error("Source and destination are the same file");

        // O_RDWR because we read the file back afterwards
        fd2 = open(destination.c_str(), O_CREAT | O_RDWR | O_TRUNC, 0644);
        if (fd2 == -1)
            throw runtime_error("Cannot open destination file");

        char buff[BUFFSIZE];
        ssize_t n;

        // copy
        while ((n = read(fd1, buff, BUFFSIZE)) > 0)
        {
            if (write(fd2, buff, n) != n)
                throw runtime_error("Error in writing destination file");
        }
        if (n == -1)
            throw runtime_error("Error in reading source file");

        cout << "\nFile copied successfully!\n";

        // go back to the start and display the copied data
        if (lseek(fd2, 0, SEEK_SET) == -1)
            throw runtime_error("Cannot move to start of file");

        cout << "\nContents of destination file:\n";
        while ((n = read(fd2, buff, BUFFSIZE)) > 0)
        {
            cout.write(buff, n);
        }
        if (n == -1)
            throw runtime_error("Error in reading destination file");
        cout << endl;
    }
    catch (const exception &e)
    {
        cout << "\nError: " << e.what() << " !!!\n";
        status = 1;
    }

    if (fd1 != -1) close(fd1);
    if (fd2 != -1) close(fd2);
    return status;
}