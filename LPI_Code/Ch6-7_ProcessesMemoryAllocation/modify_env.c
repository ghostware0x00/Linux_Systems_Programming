/*
    using the putenv() and setenv() function to modify the environment of the process
*/
#include <stdlib.h> // used for putenv() and setenv()
#include <errno.h>
#include <string.h>
#include <stdio.h>

void errorMessage(){
    printf("errrno: %d: %s\n", errno, strerror(errno));
}


int main(){
    /*
        putenv() adds or modifies an environment variable in the current process
        arguments required by putenv() :-
        <-------------------------------->
        int putenv(char* string);
        returns 0 is successful else non-successful
    */
}