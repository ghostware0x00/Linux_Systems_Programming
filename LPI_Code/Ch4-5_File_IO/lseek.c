#include <unistd.h> // provides the write(), lseek() function
#include <fcntl.h> // provides the open() function and the file access modes
#include <errno.h> // helps to handle os errors
#include <string.h> // for strerror()
#include <stdlib.h> // for strtol()

void errorMessage(){
    const char* errMsg = strerror(errno);
    write(STDERR_FILENO, errMsg, strlen(errMsg));
    write(STDERR_FILENO, "\n", 1);
}


int main(int argc, char* argv[]){
    if(argc != 4){
        const char errMsg[] = "[!] Usage: lseek <filename> <offset> <characters_to_write>\n";
        write(STDOUT_FILENO, errMsg, sizeof(errMsg)-1);
        return 1;
    }
    int src_fd = open(argv[1], O_RDWR);
    if(src_fd == -1){
        errorMessage();
        return 2;
    }
    /*
        lseek() system call changes the position of the file pointer so that we can decide where we want to perform our read/write operations
        arguments required by lseek():-
        <------------------------------->
        off_t lseek(int fd, off_t offset, int whence);
        • fd (File Descriptor): The integer file descriptor returned by a previous open() call.
        • offset (Byte Count): A signed integer (off_t) specifying the number of bytes to move. Positive values move forward toward the end of the file; negative values move backward toward the beginning.
        • whence (Reference Point): A constant defining the starting point from which offset is calculated:
            • SEEK_SET: Sets the offset to offset bytes from the beginning of the file (offset must be >= 0).
            • SEEK_CUR: Moves the offset relative to its current location (current_offset + offset). Passing 0 returns the current position without moving it.
            • SEEK_END: Sets the offset relative to the end of the file (file_size + offset). Passing 0 moves you to the very end so your next write() appends data.
    */
    char* endptr;
    off_t offset = strtol(argv[2], &endptr, 10); // convert the argv[2] to base 10 integer 
    if(lseek(src_fd, offset, SEEK_CUR) == -1){
        errorMessage();
        close(src_fd);
        return 3;
    }
    ssize_t numWritten = write(src_fd, argv[3], strlen(argv[3]));
    if(numWritten == -1){
        errorMessage();
        return 4;
    }
    return 0;
}