#include <fcntl.h> 
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>

void errorMessage(){
    const char* errMsg = strerror(errno);
    write(STDERR_FILENO, errMsg, strlen(errMsg));
    write(STDERR_FILENO, "\n", 1);
}

int main(int argc, char* argv[]){
    if(argc != 2){
        const char errMsg[] = "[!] Usage: dupfd <filename>\n";
        write(STDOUT_FILENO, errMsg, sizeof(errMsg)-1);
        return 1;
    }
    int accessMode = O_CREAT | O_EXCL;
    mode_t filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH;
    int fd = open(argv[1], accessMode, filePerms);
    if(fd == -1){
        errorMessage();
        return 2;
    }
    /*
        dup() function is used to create another new file descriptor of an already opened file
        this new file descriptor is created using the existing file descriptor pointing to the file
    */ 
    int new_fd = dup(fd);
    if(new_fd == -1){
        errorMessage();
        return 3;
    }
    const char success[] = "[+] duplicate file descriptor created\n";
    write(STDOUT_FILENO, success, sizeof(success)-1);
    return 0;
}