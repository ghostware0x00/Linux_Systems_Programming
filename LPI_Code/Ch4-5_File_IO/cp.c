/*
    implementing a basic cp utility 
    this program copies data of a file and writes to another file
    this program is just a basic idea of the actual official cp program
*/

#include <fcntl.h> // required for setting access modes to file access. like providing read, write access and also provides open()
#include <sys/stat.h> // required for setting permissions for user, group and others during file access
#include <unistd.h> // provides write(), read(), close()
#include <errno.h> // for handling errors 
#include <string.h> // convert the error status code of os to a human readable msg
#define BUFF_SIZE 4096

void errorMessage(){
    const char* errMsg = strerror(errno);
    write(STDERR_FILENO, errMsg, strlen(errMsg));
    write(STDOUT_FILENO, "\n", 1);
}



int main(int argc, char* argv[]){
    if(argc != 3){
        const char errMsg[] = "[!] Usage: cp <source_filename> <destination_filename>\n";
        write(STDERR_FILENO, errMsg, sizeof(errMsg)-1);
        return 1;
    }
    /*
        arguments required for open() function:-
        <---------------------------------------->
        int open(const char *pathname, int flags);

        arg1: file pathname
        arg2: required access mode like read(O_RDONLY), write(O_WRONLY), create(O_CREAT) 
        arg3: file permissions mode for users, groups and others
              there are 2 parts (permissions(rwx) + for who(user/group/others))
              File Permission Constants
            <------------------------------------------>
              +--------------+-----------+-----------+-------------+----------------+
              | Who          | Read (R)  | Write (W) | Execute (X) | Shortcut (RWX) |
              +--------------+-----------+-----------+-------------+----------------+
              | User (USR)   | S_IRUSR   | S_IWUSR   | S_IXUSR     | S_IRWXU        |
              | Group (GRP)  | S_IRGRP   | S_IWGRP   | S_IXGRP     | S_IRWXG        |
              | Others (OTH) | S_IROTH   | S_IWOTH   | S_IXOTH     | S_IRWXO        |
              +--------------+-----------+-----------+-------------+----------------+
    */
    int src_fd = open(argv[1], O_RDONLY); // opening an exisiting file
    if(src_fd == -1){
        errorMessage();
        return 2;
    }
    int openFlags = O_CREAT | O_WRONLY | O_TRUNC; // create if file doesn't exits(O_CREAT) or make file size to 0(O_TRUNC) and then write to it(O_WRONLY)
    mode_t filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH; // rw-rw-rw (read and write) permissions for user, group and others
    int dest_fd = open(argv[2], openFlags, filePerms);
    if(dest_fd == -1){
        errorMessage();
        close(src_fd);
        return 3;
    }
    /*
        we need to transfer the data until we hit end of file error
    */
    ssize_t numRead = 0; // number of bytes read 
    char buff[BUFF_SIZE];
    /*
        read() function is used to read data from a file
        arguments required by read():-
        <------------------------------>
        ssize_t read(int fd, void *buf, size_t count);
        • fd (src_fd): Which open file to read from.
        • buf: A pointer to your array in user-space RAM where the kernel will copy the bytes.
        • count (BUF_SIZE): The maximum number of bytes you want to read in this single call (so it never overflows buf).
    */
    while((numRead = read(src_fd, buff, BUFF_SIZE)) > 0){
        if(write(dest_fd, buff, numRead) != numRead){
            errorMessage();
            close(src_fd);
            close(dest_fd);
            return 4;
        }
    }
    if(numRead == -1){
        errorMessage();
        close(src_fd);
        return 5;
    }
    if(close(src_fd) == -1){
        errorMessage();
        close(dest_fd);
        return 6;
    }
    if(close(dest_fd) == -1){
        errorMessage();
        return 7;
    }
    return 0;
}