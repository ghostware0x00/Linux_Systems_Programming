/*
    brk() and sbrk() help in resizing the heap region. 
    The current limit of the heap memory is called the program break.
    changing the current heap memory by increasing/decreasing is done by brk() and sbrk().
    They help in changing the program break
*/

#include <unistd.h> // used for brk() and sbrk()
#include <stdio.h>
#include <errno.h>
#include <string.h>

int main(){
    /*
        brk(void *addr)
        • Argument (addr): A pointer specifying the exact virtual memory address where you want the new program break (end of the data segment) to be set.
        • Return Value: Returns 0 on success, or -1 on error (setting errno to ENOMEM).

        • sbrk(intptr_t increment)
            • Argument (increment): A signed integer (from <stdint.h>, usually pulled in via <unistd.h>) specifying how many bytes to add to or subtract from the current program break.
                • Positive (> 0): Increases the heap by increment bytes.
                • Negative (< 0): Decreases the heap by increment bytes.
                • Zero (0): Leaves the break unchanged and simply queries its current address.
            • Return Value: Returns a void * pointer to the previous program break on success (which acts as the starting address of your newly allocated block when increasing memory), or (void *) -1 on error.
    */
    
    void* initial_break; // getting the intital heap program break
    printf("Initial Program Break: %p\n", sbrk(0)); // printf() secretly calls malloc() cuz the stdout is empty at first so initial program break addr will not be equal to the restored one
    initial_break = sbrk(0);
    int *arr = (int*)sbrk(sizeof(int)); //allocating 4 bytes
    if(arr == (int*)-1){ // returns -1 when error and also we are typecasting because arr = int* and so we also need to make -1 to int* type
        printf("error code: %d: %s\n", errno, strerror(errno));
        return 1;
    }
    printf("New Break after sbrk() 4 bytes: %p\n", sbrk(0)); 
    arr[0] = 53;
    printf("Stored value in: arr[0]: %d\n", arr[0]);
    // reseting heap to its original program size 
    if(brk(initial_break) == -1){
        printf("error code: %d: %s\n", errno, strerror(errno));
        return 2;
    }
    printf("Program Break after brk() reset: %p\n", sbrk(0));
    return 0;
}