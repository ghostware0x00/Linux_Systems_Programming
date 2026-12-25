/*
Raw Syscall Wrapper: Write a program that prints text and exits using syscall() directly (SYS_write, SYS_exit) instead of printf().
Objective: The objective of this project is to build a minimal Linux program that talks directly to the operating system kernel to print a message and terminate—completely bypassing the C standard library's (libc) high-level helper functions.
*/

#include <unistd.h> // in posix unistd.h STDOUT_FILENO = 1 defined and other stuff like ssize_t size_t 
#include <sys/syscall.h>
int main(){
    const char msg[] = "[+] talking directly to the Linux kernel\n";
    size_t len = sizeof(msg) - 1; // len - 1 because at the end '\0' is added to terminate the string and we dont want it to be calculate too ...
    /*
        write() syscall returns the number of bytes written so -1 is for checking whether it wrote any bytes or not
        arguments required
        <------------------->
        write(<file_descriptor>, <const char buffer variable>, <size of the number of characters to write>)
    */
    // ssize_t because it can be both negative(if failed) and positive(if succeded)
    ssize_t fd = syscall(SYS_write, STDOUT_FILENO, msg, len);
    if(fd == -1) // ssize_t is signed so it can be negative and positive
        return 1;
    close(fd); // we should always close system file descriptor when used. this is to prevent resource leaks and optimal use of kernel resources and os structures.

    /*
        exit program via exit() syscall
        arguments required
        arg1 = status code for exit
    */
    syscall(SYS_exit, 0); // system call to exit ... arg1 = status code for exit and here its 0
}