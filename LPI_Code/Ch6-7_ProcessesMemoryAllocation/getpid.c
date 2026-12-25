#include <unistd.h> // used for getpid() function
#include <stdio.h> // used for printf function


int main(){
    /*
        getpid() function is used to get the Process PID of the calling process
        so currently this is a program, when it will be executed it will become a process
        that process's pid is returned by the getpid() function
    */
    pid_t pid = getpid(); 
    pid_t ppid = getppid();
    printf("Calling Process PID: %d\n", pid);

    // we get parent process pid because this program gets called by the parent process which is the shell using fork()
    printf("Parent Process PID: %d\n", ppid); 
    return 0;
}