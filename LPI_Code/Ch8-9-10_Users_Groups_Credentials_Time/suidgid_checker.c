/*
    SUID Privilege Auditor: Write a scanner that walks /usr/bin to find SUID/SGID binaries and displays their real vs. effective user IDs.
*/

#include <stdio.h> // printf() snprintf()
#include <stdlib.h> // for exit()
#include <dirent.h> // for opendir() readir()
#include <sys/stat.h> // for lstat()
#include <errno.h> // for errno
#include <string.h> // for strerror()


void error_message(){
    printf("error code %d: %s\n", errno, strerror(errno));
    exit(EXIT_FAILURE);
}


void inspect_files(const char* target_dir){
    /*
        opendir() initializes and opens a directory stream corresponding to the directory name provided(here its target_dir)
        • On success: Returns a pointer to a DIR structure (a directory stream), positioned at the first entry in the directory.
        • On failure: Returns NULL
    */
    DIR* dirPtr = opendir(target_dir); 
    if(dirPtr == NULL){
        error_message();
    }
    struct dirent *entry; // defined in <dirent.h> that represents a single file, subdirectory, or symbolic link inside a directory(here the directory being the target_dir)
    /*
        readdir() reads entries like subdirectories, files, symbolic links from an open directory stream(DIR*)
        On success: Returns a pointer to a struct dirent representing the next entry in the directory.
    */
    char target_path[PATH_MAX];
    struct stat sb;
    while((entry = readdir(dirPtr)) != NULL){
        if(strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0){
            continue;
        }
        snprintf(target_path, sizeof(target_path), "%s/%s", target_dir, entry->d_name); // creating the filepath so that it can be inserted in lstat() for collecting file metadata
        /*
            lstat() function in C is used to read existing file metadata(file type, permissions, ownership, size, timestamps) ... etc ...
            the file's metadata is stored in a struct stat buffer
        */
        if(lstat(target_path, &sb) == -1 || !S_ISREG(sb.st_mode)){ // S_ISREG() is used to check whether a file is regular file or not. True means regular file and false means its a directory or symbolic file or something else.
            continue;
        } 
        /*
            the st_mode basic structure :-
            * Bit position:  15..12      11..9         8..6         5..3         2..0
            *              +---------+-----------+------------+------------+------------+
            *              |File Type|Special Bit|   Owner    |   Group    |   Others   |
            *              | (4 bits)|  (3 bits) |  (r w x)   |  (r w x)   |  (r w x)   |
            *              +---------+-----------+------------+------------+------------+
            * Example:        1000        100          111          101          101
            * (/usr/bin/chsh) (Reg File) (SUID)       (rwx)        (r-x)        (r-x)
            * Octal value:     0100000    04000        0700         0050         0005   = 0104755

            st_mode defines the lower 16 bit structure from (15th bit - 0th bit)
        */
        if((sb.st_mode & S_ISUID) || (sb.st_mode & S_ISGID)){
            printf("Found: %-20s | Path: %s\n", entry->d_name, target_path);
        }
    }
    closedir(dirPtr);
}



int main(int argc, char* argv[]){
    if(argc != 2){
        printf("[!] Usage: ./suidgid_checker <directory_path>\n");
        return 1;
    }
    inspect_files(argv[1]);
    return 0;
}