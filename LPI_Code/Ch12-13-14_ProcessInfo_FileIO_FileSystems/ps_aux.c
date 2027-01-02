/*
    implemting the ps aux command 
*/
#include <stdio.h> // for printf()
#include <stdlib.h> // for exit()
#include <fcntl.h> // for open()
#include <unistd.h> // for read()
#include <signal.h> // for kill()
#include <dirent.h> // for opendir() readdir()
#include <errno.h> // for errno()
#include <string.h> // for strerror()


void error_message(){
    printf("error code %d: %s\n", errno, strerror(errno));
    exit(EXIT_FAILURE);
}



bool procValidityCheck(pid_t pid){ // check whether a process pid is valid/invalid or inaccessible
    int killSig = kill(pid, 0); // 0 doesn't actually send any signal but can be used to check whether a process is active or not
    if((killSig == -1) && (errno == EINVAL || errno == ESRCH)){ 
        /* 
            EINTVAL means invalid pid number
            EPERM means the calling process lacks permissions to signal the target pid process but if you are non root user signaling root processes will return -1 so its not part of the if checking and hence removed. and also EPERM doesnt mean process isnt running ... it is running
            ESRCH means the target pid process doesn't exist
        */
        return false;
    }
    return true;
}


pid_t getPidMax(){ // function to get the pid_max value by reading the /proc/sys/kernel/pid_max
    const char* pidMaxPath = "/proc/sys/kernel/pid_max";
    int fd = open(pidMaxPath, O_RDONLY);
    if(fd == -1){
        error_message();
    }
    char buf[32];
    ssize_t bytesRead = read(fd, buf, sizeof(buf));
    if(bytesRead == -1){
        error_message();
    }
    close(fd);
    buf[bytesRead] = '\0';
    char* endptr;
    errno = 0; // restting errno to prevent the if checking bug
    long pidMax = strtol(buf, &endptr, 10);
    if(errno != 0 || endptr == buf || !(*endptr == '\0' || *endptr == '\n')){ // /proc paths end with newline(\n)
        printf("[!] failed to get pid_max\n");
        exit(EXIT_FAILURE);
    }
    return (pid_t)pidMax;
}


void procStatTrav(pid_t pidMax){ // process status traversal
    for(pid_t i=1; i<pidMax; i++){
        if(procValidityCheck(i)){
            printf("valid pid => %ju\n", (__uintmax_t)i);
        }
    }
}




int main(){
    pid_t pidMax = getPidMax();
    procStatTrav(pidMax);
    return 0;
}


/*

TODO: 
the true bool pids 
i can create a func and send that ith val there and snprintf to make the path /proc/pid/status and parse from there???

*/