#include <stdio.h> // for printf()
#include <stdlib.h> // for exit() and macro constant EXIT_FAILURE
#include <stdint.h> // for uintmax_t
#include <sys/time.h> // for gettimeofday() 
#include <sys/times.h> // for times()
#include <unistd.h> // for sysconf()
#include <time.h> // for ctime() localtime()
#include <errno.h> // for errno
#include <string.h> // for strerror()


void error_message(){
    printf("error code %d: %s\n", errno, strerror(errno));
    exit(EXIT_FAILURE);
}


void display_timeParts(struct tm **ltPtr){
    printf("Local date and Time using localtime(): %04d-%02d-%02d:%02d-%02d-%02d\n", 
        (*ltPtr)->tm_year + 1900, // since epoch time is considered from 1970 ... so 1900 is considered as offset and  adding 1900 makes it the current year 
        (*ltPtr)->tm_mon + 1, // because month is stored as index from (0 - 11)
        (*ltPtr)->tm_mday,
        (*ltPtr)->tm_hour,
        (*ltPtr)->tm_min,
        (*ltPtr)->tm_sec
    );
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
    printf("Current Time in seconds according to(UNIX_EPOCH) using getimeofday(): %ju\n", (uintmax_t)tv.tv_sec);
    /*
        time() function is used to return the current calendar time in seconds as per the UNIX Eponch
        arguments required by time() :-
        <------------------------------>
        arg1: time_t variable_address
        RETURNS -1 if failed else RETURNS if successful
    */
    time_t now;
    if(time(&now) == (time_t)-1){
        error_message();
    } 
    printf("Current Time in seconds according to(UNIX_EPOCH) using time(): %ju\n", (uintmax_t)now);
    /*
        ctime() function is used to convert the UNIX Epoch time in seconds into a human readable format
        arguments required by ctime() :-
        <------------------------------->
        char ctime(const time_t *timep)
        RETURNS char* if sucessful pointing to a statically allocated byte string
        RETURNS NULL if fails
    */
    char* readableTime;
    if((readableTime = ctime(&now)) == NULL){ 
        error_message();
    }
    printf("Current Time in Human Readable Format using ctime(): %s", readableTime); // ctime() automatcally appends a newline so "\n" intentionally not added here
    /*
        localtime() converts time_t Epoch into a broken down struct tm
        arguments required by localtime() :-
        <----------------------------------->
        struct tm *localtime(const time_t *timer);
        arg1 => A required pointer to a time_t
        RETURNS a pointer to struct tm if successful
        RETURNS NULL if fails
    */
    struct tm *lt = localtime(&now);
    /*
        Below is the structure of struc tm :-
        <------------------------------------>
        * struct tm {
        *     int tm_sec;    // Seconds [0, 60] (up to 60 for leap seconds)
        *     int tm_min;    // Minutes [0, 59]
        *     int tm_hour;   // Hours since midnight [0, 23]
        *     int tm_mday;   // Day of the month [1, 31]
        *     int tm_mon;    // Months since January [0, 11] (add 1 for 1-12)
        *     int tm_year;   // Years since 1900 (add 1900 for calendar year)
        *     int tm_wday;   // Days since Sunday [0, 6]
        *     int tm_yday;   // Days since January 1 [0, 365]
        *     int tm_isdst;  // Daylight Saving Time flag (>0: yes, 0: no, <0: unknown)
        * };
    */
    if(lt == NULL){
        error_message();
    }
    display_timeParts(&lt);
    struct tms start_tms, end_tms;
    /*
        struct tms {
            clock_t tms_utime;  // User CPU time of the calling process 
            clock_t tms_stime;  // System (kernel) CPU time of the calling process 
            clock_t tms_cutime; // User CPU time of all waited-for terminated children 
            clock_t tms_cstime; // System CPU time of all waited-for terminated children
        };
    */
    long ticks_per_sec = sysconf(_SC_CLK_TCK); // _SC_CLK_TCK returns the number of kernel clock clicks per second. Its the frequency at which the linux kernel interrupts the cpu to perform certain task.
    clock_t start_wall, end_wall;
    /*
        tines() syscall is used to retrieve the CPU times
        clock_t times(struct tms *tms);
        RETURNS -1 if fails else success
    */
    if((start_wall = times(&start_tms)) == (clock_t)-1){ // before snapshot
        error_message();
    }
    /* the loop is just to burn cpu time so that we have some time consumed by the user mode otherwise time() value would be in nanoseconds*/
    for(volatile long i=0; i<50000000000L; i++){}
    if((end_wall = times(&end_tms)) == (clock_t)-1){ // after snapshot
        error_message();
    }
    /*
        the start_wall and end_wall is subtracted here because times() does not return how long the program ran, instead it returns a running counter of clock clicks since a certain point. So subtracting that value after the loop ends gives the actual number of clock ticks(A clock tick is a single, fixed-interval "heartbeat" interrupt sent by a hardware timer chip to wake up the Linux kernel so it can track time and manage running programs)
    */
    printf("Real Time: %.3f\n", (double)(end_wall - start_wall) / ticks_per_sec);
    printf("User Time: %.3f\n", (double)(end_tms.tms_utime - start_tms.tms_utime) / ticks_per_sec); // user mode time
    printf("System Time: %.3f\n", (double)(end_tms.tms_stime - start_tms.tms_stime) / ticks_per_sec); // kernel time
    return 0;
}