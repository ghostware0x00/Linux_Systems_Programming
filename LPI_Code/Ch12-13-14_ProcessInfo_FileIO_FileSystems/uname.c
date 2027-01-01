/*
    implementing the uname command in linux
*/
#define _GNU_SOURCE // used to expose non standard GNU macros like .__domainname with underscores
#include <stdio.h> // for printf()
#include <sys/utsname.h> // for uname()
#include <errno.h> // for errno()
#include <string.h> // for strerror()

int main(){
    /*
        uname() syscall retrieves identification details about the current operating system, kernel ... etc ...
        arguments of uname() :-
        <---------------------->
        int uname(struct utsname *buf);
        RETURNS 0 if success
        RETURNS -1 if fails
    */
    struct utsname sysInfo;
    if(uname(&sysInfo) == -1){
        printf("error code %d: %s\n", errno, strerror(errno));
        return 1;
    }
    printf("System Name: %s\n", sysInfo.sysname);
    printf("System Version: %s\n", sysInfo.version);
    printf("Release: %s\n", sysInfo.release);
    printf("Machine: %s\n", sysInfo.machine);
    printf("Nodename: %s\n", sysInfo.nodename);
    printf("Domain_Name: %s\n", sysInfo.domainname);
    return 0;
}