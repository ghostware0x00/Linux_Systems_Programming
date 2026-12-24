/*
    implement the ioctl command to get terminal size
*/
#include <sys/ioctl.h> // used for ioctl() function
#include <fcntl.h> // get file access mode constants
#include <stdio.h> // used for printf() function
#include <unistd.h> // used for close() function
#include <errno.h> // error handling
#include <string.h> // convert errors to human readble string

int main(){
    struct winsize ws; // data structure which receives the terminal size when ioctl queries to /dev/tty
    int fd = open("/dev/tty", O_RDONLY); // getting file descriptor for ioctl
    /*
        we are ioctl() function present inside the <sys/ioctl.h> to make query to the /dev/tty 
        /dev/tty is a character device which handles endless stream of unbuffered data ... like terminal inputs (keystrokes) arrive one after the other
        and also the output, we don't know the size. thats why its unbuffered and handled by a character device named /dev/tty
    */
    int query = ioctl(fd, TIOCGWINSZ, &ws); // TIOCGWINSZ is the request to the /dev/tty to get the terminal size
    if(query == -1){
        printf("ioctl failed with errno: %d : %s", errno, strerror(errno));
        close(fd);
        return 1;
    }
    printf("terminal dimensions(Rows x Columns): %d x %d\n", ws.ws_row, ws.ws_col);
    close(fd);
    return 0;
}