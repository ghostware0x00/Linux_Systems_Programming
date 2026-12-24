#include <stdio.h> // used for printf()
#include <stdlib.h> // contains the mkstemp() function used for creating temporary files
#include <unistd.h> // used for close() functions
#include <errno.h> // used for error handling
#include <string.h> // used for convering error status codes to human readable string/text


int main(){
    /*
        program to create a temporary file
        this temporary file gets created and we can perform read and write operations on it
        unlinking() removes the name of the file or filename from the directory (doesn't delete it)
        until you close() the temp_file's descriptor
    */
    // the filename template should have 6 => X written
    char filename_template[] = "./temp_fileXXXXXX"; // since we are pointing to a direct string so char* would have made this read-only 
    // char [] = "./temp_fileXXXXXX" is writable memory and thats why its used cuz mkstemp() is going to modify the last 6 letters of the temp_filename
    int fd = mkstemp(filename_template);
    if(fd == -1){
        printf("open() failed with errno: %d: %s\n", errno, strerror(errno));
        return 1;
    }
    printf("generated name of the temporary file: %s\n", filename_template);
    unlink(filename_template); // remove or unlink the filename from the directory's entry
    if(close(fd) == -1){ // close the temporary file descriptor
        printf("close() failed with errno: %d: %s\n", errno, strerror(errno));
        return 2;
    }
    return 0;
}