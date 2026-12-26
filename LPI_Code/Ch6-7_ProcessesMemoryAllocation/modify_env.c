/*
    using the putenv() and setenv() function to modify the environment of the process
*/
#define _GNU_SOURCE
#include <unistd.h> // for environ()
#include <stdlib.h> // used for putenv() and setenv()
#include <stdio.h> // used for printf()
#include <errno.h> // error handling
#include <string.h> // convert error status code to human readable string

void errorMessage(){
    printf("errrno: %d: %s\n", errno, strerror(errno));
}


int main(){
    /*
        putenv() adds or modifies an environment variable in the current process
        arguments required by putenv() :-
        <-------------------------------->
        int putenv(char* string);
        returns 0 if successful else non-successful
    */
    if(putenv("SHELL=/bin/sh") != 0){ // we only change the shell env label not the actual shell cuz thats a different process altogether
        printf("error code: %d: %s\n", errno, strerror(errno));
        return 1;
    }
    printf("[+] shell env updated\n");
    /*
        setenv() function is used to update an environment variable in the calling process environment list.
        its the modern approach and works like putenv()
        arguments required by setenv() :-
        <-------------------------------->
        int setenv(const char *name, const char *value, int overwrite);
        • const char *name. The name of the environment variable (e.g., "MY_VAR"). It cannot be NULL, an empty string "", or contain an = character.
        • const char *value. The string value to assign to the variable (e.g., "/usr/local/bin").
        • int overwrite. A flag controlling behavior when name already exists:
            • Non-zero (e.g., 1). Overwrites the existing value with the new value.
            • Zero (0). Leaves the existing variable unchanged and still returns 0 (success).
        returns 0 if successful else non-successful
    */
    if(setenv("NEW_VAR", "wassup?!", 1) != 0){
        printf("error code: %d: %s\n", errno, strerror(errno));
        return 2;
    } 
    printf("[+] new env variable added\n");
    for(char **ep = environ; *ep!=NULL; ep++){
        puts(*ep);
    }
    return 0;
}