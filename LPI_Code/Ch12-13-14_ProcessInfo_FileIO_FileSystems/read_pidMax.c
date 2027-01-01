/*
    this is a program to read the pid_max value residing in /proc/sys/kernel/pid_max
    pid_max is the numeric max + 1 PID value that can be assigned to a process
*/

#include <fcntl.h> // for open() syscall
#include <unistd.h> // for read() write() syscall
#include <string.h> // for strlen()

int main(){
    char* target_path = "/proc/sys/kernel/pid_max";
    int openFlags = S_IRUSR | S_IRGRP | S_IROTH;
    int fd1 = open(target_path, O_RDONLY, openFlags);
    if(fd1 == -1){
        const char* errMsg = "[!] failed to access /proc/sys/kernel/pid_max\n";
        write(STDOUT_FILENO, errMsg, strlen(errMsg));
        return 1;
    }
    char buff[20];
    int fd2 = read(fd1, buff, sizeof(buff));
    if(fd2 == -1){
        const char* errMsg = "[!] failed to read data in /proc/sys/kernel/pid_max\n";
        write(STDOUT_FILENO, errMsg, strlen(errMsg));
        return 2;
    }
    write(STDOUT_FILENO, buff, strlen(buff));
    return 0;
}