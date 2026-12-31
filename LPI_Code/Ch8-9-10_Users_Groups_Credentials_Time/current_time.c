#include <stdio.h> // for printf()
#include <stdlib.h> // for exit() and macro constant EXIT_FAILURE
#include <sys/time.h> // gettimeofday()
#include <errno.h> // for errno
#include <string.h> // for strerror()


void error_message(){
    printf("error code %d: %s\n", errno, strerror(errno));
    exit(EXIT_FAILURE);
}



int main(){
    /*
        getimeofday() function is used to retreive the current system time present(in seconds and microseconds) since unix epoch time i.e january 1st 1970 and stores in struct timeval
        arguments required by getimeoftoday() :-
        <--------------------------------------->
        int getimeoftoday(struct timeval *tv, struct timezone *tz);
        • tv (struct timeval *). A pointer to a timeval structure where the current time is written. It contains two members:
            • time_t tv_sec: Whole seconds elapsed since the Unix Epoch.
            • suseconds_t tv_usec: Additional microseconds (0 to 999,999).
        • tz (struct timezone *). A legacy pointer for timezone data that is obsolete and ignored on modern Linux systems (glibc/musl). Always pass NULL for this argument.
        RETURNS 0 if successful else RETURNS -1 if fails
    */
    struct timeval tv;
    if(gettimeofday(&tv, NULL) == -1){
        error_message();
    }
    printf("Current Time in seconds according to(UNIX_EPOCH): %ld\n", (long int)tv.tv_sec);
    return 0;
}