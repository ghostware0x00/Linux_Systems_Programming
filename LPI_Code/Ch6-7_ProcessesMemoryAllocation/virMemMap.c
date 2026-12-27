/*
    Process Memory Map Inspector: Write a program that prints the runtime addresses of its own text, data, BSS, heap, and stack segments, then parses /proc/self/maps.
*/

#include <stdio.h>
#include <limits.h> // for INT_MAX
#include <sys/types.h> // for pid_t
#include <stdlib.h> // for strtol()
#include <stdbool.h>
#include <errno.h>
#include <string.h>


/* 
    linker defined variables marking end of .text, .data, and .bss section
    extern is used because these variables are present outside the source(.c) file --> inside the linker script
*/
extern char etext, edata, end; 


bool is_pid_valid(char* pid_string){
    char* endptr = NULL;
    long int pid = strtol(pid_string, &endptr, 10); // converts the string to long 
    if(endptr == pid_string || *endptr != '\0' || errno == ERANGE){ // endptr holds the memory address of the first character it couldn't convert
        return false;
    }
    if(pid <= 0 || pid > INT_MAX){
        return false;
    }
    return true;
}



int main(int argc, char* argv[]){
    if(argc != 2){
        printf("[!] Usage: ./virMemMap <PID>\n");
        return 1;
    }
    char *endptr = NULL;
    if(!is_pid_valid(argv[1])){
        printf("Invalid PID\n");
        return 2;
    }
    return 0;
}