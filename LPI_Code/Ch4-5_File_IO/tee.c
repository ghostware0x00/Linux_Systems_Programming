/*
    implementing the tee command
    command reads standard input and writes it simultaneously to both standard output (your terminal screen) and one or more files.
    example: ls -l | ./my_tee file.txt
    in the above example ls -l output piped to my tee binary and then it will be displayed in stdout + stored in the file.txt
*/

#include <unistd.h> // for read(), write() system calls
#include <fcntl.h> // for open() syscall
#include <sys/stat.h> // for giving user, group, and other permissions
#include <stdlib.h> // for malloc
#include <stdbool.h> // for bool
#include <errno.h> // for error messages
#include <string.h> // for strerror() to convert error messages to human readable string


void errorMessage(){
    const char* errMsg = strerror(errno);
    write(STDERR_FILENO, errMsg, strlen(errMsg));
    write(STDERR_FILENO, "\n", 1);
}


// function to ensure data is full written in chunks 
bool write_all(int fd, const char* buff, size_t count){
    size_t total_written = 0;
    while(total_written < count){
        ssize_t bW = write(fd, buff + total_written, count - total_written);
        if(bW == -1){
            errorMessage();
            return false;
        }
        total_written = total_written + (size_t)bW;
    }
    return true;
}



bool readwrite_piped_data(char* argv){
    /*
        since we are reading from the piped output of another command
        we need to read the data from STDIN. file descriptor for STDIN = 0
    */
    size_t capacity = 1024, bytes_read = 0;
    ssize_t bR = 0;
    char* buff = malloc(capacity);
    while((bR = read(STDIN_FILENO, buff + bytes_read, capacity - bytes_read)) > 0){
        /*
            there is no gurantee that read() will be able to read the entire stdin data stream in one go
            so we are reading it in chunks and storing inside the buffer variable
        */
        bytes_read = bytes_read + (size_t)bR;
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
    if(bR == -1){
        errorMessage();
        free(buff);
        return false;
    }
    mode_t filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
    int dest_fd = open(argv, O_CREAT | O_WRONLY | O_TRUNC, filePerms);
    if(dest_fd == -1){
        errorMessage();
        free(buff);
        return false;
    }
    bool ok = write_all(dest_fd, buff, bytes_read) && write_all(STDOUT_FILENO, buff, bytes_read);  // writing (piped data in file + stdout)
    free(buff);
    close(dest_fd);
    return ok;
}



int main(int argc, char* argv[]){
    if(argc != 2){
        const char errMsg[] = "[!] Usage: <command> | ./tee <output_filename>\n";
        write(STDOUT_FILENO, errMsg, sizeof(errMsg)-1);
        return 1;
    }
    if(!readwrite_piped_data(argv[1])){
        const char errMsg[] = "[!] failed to read or write piped data\n";
        write(STDOUT_FILENO, errMsg, sizeof(errMsg)-1);
        return 2;
    }
    return 0;
}