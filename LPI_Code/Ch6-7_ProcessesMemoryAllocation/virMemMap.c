/*
    Process Memory Map Inspector: Write a program that prints the runtime addresses of its own text, data, BSS, heap, and stack segments, then parses /proc/self/maps.
*/

#include <stdio.h> // printf(), snprintf() 
#include <stdlib.h> // for strtol()
#include <unistd.h> // for readlink()
#include <limits.h> // for INT_MAX, PATH_MAX C/POSIX macro constants
#include <sys/types.h> // for pid_t
#include <errno.h> // error handling
#include <string.h> // convert error code to human readable string using strerror()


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


void get_binary_path(pid_t pid, char* buff, size_t size){
    char exe_link[64];
    /*
        snprintf() is used for string concatenation and string formatting
        arg1 => buff to store the data
        arg2 => size of the buffer
        arg3 ... argn => data to append + variables
    */
    snprintf(exe_link, sizeof(exe_link), "/proc/%d/exe", pid); // proc/<PID>/exe is a kernel maintained symbolic link that points directy to the actual binary executable file running for a given process PID.
    ssize_t len = readlink(exe_link, buff, size-1); // size - 1 done to reserve space for the null terminator '\0'
    if(len != -1){
        exe_link[len] = '\0'; // readlink() doesn't add the null terminator at the end of the string so we need to add it manually
    }
    else{
        // fallback condition incase we couldnt find the target_exe link
        snprintf(buff, size, "[unknown]");
    }
}




void inspect_memory_maps(pid_t pid){
    /*
        memory mappings fields structure
        +-----------------------------------------------------------------------------------------------------+
        |       address range       | perms |  offset  |  dev  |  inode  |         pathname (optional)        |
        +---------------------------+-------+----------+-------+---------+------------------------------------+
        | 55a8c2e01000-55a8c2e05000 | r-xp  | 00001000 | 08:01 | 1310742 | /usr/bin/sleep                     |
        +---------------------------+-------+----------+-------+---------+------------------------------------+
        p = private, x = execute, w = write, r = read
    */
    char maps_path[64], target_exe[PATH_MAX];
    snprintf(maps_path, sizeof(maps_path), "/proc/%d/maps", pid); // forms the /proc/PID/maps string
    get_binary_path(pid, target_exe, PATH_MAX);
    FILE *fp = fopen(maps_path, "r");
    if(fp == NULL){
        printf("error code %d: %s\n", errno, strerror(errno));
        exit(EXIT_FAILURE);
    }
    char line[512];
    printf("+------------------ Memory Mappings for PID: %d (%s) ------------------+\n", pid, target_exe);
    printf("%-35s %-6s %-10s %-8s %-10s %s\n", "ADDRESS RANGE", "PERMS", "OFFSET", "DEV", "INODE", "PATHNAME");
    printf("-----------------------------------------------------------------------------------------\n");
    while(fgets(line, sizeof(line), fp) != NULL){ // fgets reads until it hits a newline
        char addr_range[64], perms[8], offset[16], dev[16], pathname[256]="anonymous";
        /*
            sscanf() is used to parse formatted data
            arg1 => char* containing the text you want to parse
            arg2 => format string
            arg3 => variables, pointers in the formatted string
        */
        unsigned long int inode = 0;
        int fields = sscanf(line, "%63s %7s %15s %15s %lu %255[^\n]", addr_range, perms, offset, dev, &inode, pathname); // %255[^\n] => tells sscanf() to read 255 characters(including spaces) until newline is hit
        if(fields < 5){
            continue;
        }
        /*
            remove trailing whitespaces
        */
        char* clear_path = pathname;
        while(*clear_path == ' '){
            clear_path++;
        }
        printf("%-35s %-6s %-10s %-8s %-10lu %s\n", addr_range, perms, offset, dev, inode, clear_path);
    }
    fclose(fp);
}



int main(int argc, char* argv[]){
    if(argc != 2){
        printf("[!] Usage: ./virMemMap <PID>\n");
        exit(EXIT_FAILURE);
    }
    char *endptr = NULL;
    pid_t pid = is_pid_valid(argv[1]);
    if(pid == 0){
        printf("Invalid PID\n");
        exit(EXIT_FAILURE);
    }
    printf("[+] valid PID: %s\n", argv[1]);
    inspect_memory_maps(pid);
    return 0;
}


/*
    TODO: instead of taking binary name ... find the target path of the binary
    resolve binary path or target.exe path using readlink() to check the /proc/pid/exe
*/