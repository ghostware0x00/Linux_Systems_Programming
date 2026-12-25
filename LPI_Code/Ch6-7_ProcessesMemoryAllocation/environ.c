
/*
    __ (underscore) variables are variables reserved for the compiler and C library
    environ is present like char** __environ in the <unistd.h>.
    to use the non underscore version we use _GNU_SOURCE
*/
#define _GNU_SOURCE
#include <unistd.h> // used for the char** environ
#include <stdio.h> // used for puts() function

int main(){
    /*
        implementing environ to display the current process's environment list
        environ is the global variable in C(extern char** environ)
        that points array of null-terminated strings representating the current process's environment variables/


        dereferencing environ once gives the starting address of the KEY=VALUE string 
    */
    for(char** ep = environ; *ep!=NULL; ep++){
        puts(*ep); // writes null terminated string in the stdout and automatically appends a newline("\n") at the end
    }
    return 0;
}