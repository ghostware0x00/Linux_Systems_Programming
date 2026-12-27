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


pid_t is_pid_valid(char* pid_string){
    char* endptr = NULL;
    long int pid = strtol(pid_string, &endptr, 10); // converts the string to long 
    if(endptr == pid_string || *endptr != '\0' || errno == ERANGE){ // endptr holds the memory address of the first character it couldn't convert
        /*
            at the end of the string there will be '\0'  
            if there isnt there its not a valid string
            also if endptr = pid_string means then the starting address itself violates the condition i.e. not valid pid_t
        */
        return 0;
    }
    if(pid <= 0 || pid > INT_MAX){
        return 0;
    }
    return (pid_t)pid;
}


void inspect_memory_maps(pid_t pid, char* target_path){
    /*
        memory mappings fields structure
        +-----------------------------------------------------------------------------------------------------+
        |       address range       | perms |  offset  |  dev  |  inode  |         pathname (optional)        |
        +---------------------------+-------+----------+-------+---------+------------------------------------+
        | 55a8c2e01000-55a8c2e05000 | r-xp  | 00001000 | 08:01 | 1310742 | /usr/bin/sleep                     |
        +---------------------------+-------+----------+-------+---------+------------------------------------+
        p = private, x = execute, w = write, r = read
    */
    char maps_path[64];
    snprintf(maps_path, sizeof(maps_path), "/proc/%d/maps", pid); // forms the /proc/PID/maps string
    FILE *fp = fopen(maps_path, "r");
    if(fp == NULL){
        printf("error code %d: %s\n", errno, strerror(errno));
        exit(EXIT_FAILURE);
    }
    char line[512];
    printf("<------------------ Memory Mappings for PID: %d (%s) ------------------>\n", pid, target_path);
    printf("%-16s %-35s %-6s %-10s %s\n-", "SEGMENT_HINT", "ADDRESS_RANGE", "PERMS", "INODE", "PATHNAME");
    while(fgets(line, sizeof(line), fp) != NULL){ // fgets reads until it hits a newline
        char addr_range[64], perms[8], offset[16], dev[16], pathname[256];
        break;
    }
}



int main(int argc, char* argv[]){
    if(argc != 3){
        printf("[!] Usage: ./virMemMap <PID> <binary_path>\n");
        exit(EXIT_FAILURE);
    }
    char *endptr = NULL;
    pid_t pid = is_pid_valid(argv[1]);
    if(pid == 0){
        printf("Invalid PID\n");
        exit(EXIT_FAILURE);
    }
    printf("[+] valid PID: %s\n", argv[1]);
    inspect_memory_maps(pid, argv[2]);
    return 0;
}


/*
    TODO: instead of taking binary name ... find the target path of the binary
    resolve binary path or target.exe path using readlink() to check the /proc/pid/exe
*/