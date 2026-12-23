/*
    implementing the tee command
    command reads standard input and writes it simultaneously to both standard output (your terminal screen) and one or more files.
    example: ls -l | ./my_tee file.txt
    in the above example ls -l output piped to my tee binary and then it will be displayed in stdout + stored in the file.txt
*/

#include <unistd.h> // for read(), write(), open() system calls
#include <stdlib.h> // for malloc
#include <errno.h> // for error messages
#include <string.h> // for strerror() to convert error messages to human readable string


void errorMessage(){
    const char* errMsg = strerror(errno);
    write(STDERR_FILENO, errMsg, strlen(errMsg));
    write(STDERR_FILENO, "\n", 1);
}


bool readwrite_piped_data(){
    /*
        since we are reading from the piped output of another command
        we need to read the data from STDIN. file descriptor for STDIN = 0
    */
    size_t capacity = 1024, bytes_read = 0;
    char* buff = malloc(capacity);
    while((bytes_read = read(STDIN_FILENO, buff + bytes_read, capacity - bytes_read)) > 0){
        /*
            there is no gurantee that read() will be able to read the entire stdin data stream in one go
            so we are reading it in chunks and storing inside the buffer variable
        */
        if(bytes_read == capacity){ // if buffer is full then reallocate space and increase buffer size  * 2
            capacity = capacity * 2;
            char* temp_buff = realloc(buff, capacity);
            if(temp_buff == NULL){
                errorMessage();
                free(buff);
                return false;
            }
            buff = temp_buff; // reallocation of buff size
        }
    }
    /*
        TODO: write the piped data stored in buffer to another new file
    */
}



int main(int argc, char* argv[]){
    if(argc != 2){
        const char errMsg[] = "[!] Usage: tee <output_filename>\n";
        write(STDOUT_FILENO, errMsg, sizeof(errMsg)-1);
        return 1;
    }
    if(readwrite_piped_data()){
        const char errMsg[] = "[!] failed to read piped data\n";
        write(STDOUT_FILENO, errMsg, sizeof(errMsg)-1);
        return 2;
    }
    return 0;
}