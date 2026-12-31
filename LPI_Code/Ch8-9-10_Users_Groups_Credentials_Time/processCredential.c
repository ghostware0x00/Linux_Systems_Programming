/*
    program that displays the current process's credentials like ruid, euid, gid ... etc ... using system calls
*/
#define _GNU_SOURCE // is a feature test macro that tells c library to expose non standard linux specific functions
#include <stdio.h> // for printf()
#include <unistd.h> // for uid_t gid_t getgroups() malloc()
#include <stdlib.h> // for EXIT_FAILURE 
#include <stdint.h> // for uintmax_t
#include <grp.h> // for getgrgid() 
#include <errno.h> // foi error handling
#include <string.h> // for strerror(errno)


void error_message(){
    printf("error code %d: %s\n", errno, strerror(errno));
    exit(EXIT_FAILURE);
}



int main(){
    /*
        functions needed to be used are:
        int getresuid(uid_t *ruid, uid_t *euid, uid_t *suid)
        int getresgid(gid_t *rgid, gid_t *egid, gid_t *sgid)
        uid_t setfsuid(uid_t fsuid)
        gid_t setfsgid(gid_t fsgid)
        int getgroups(int size, gid_t list[])
    */
    uid_t ruid, euid, suid;
    gid_t rgid, egid, sgid;
    gid_t *groupList = NULL;
    if(getresuid(&ruid, &euid, &suid) == -1){ // used to get the current real userid, effective userid, and saved set-user id
        error_message();
    }
    if(getresgid(&rgid, &egid, &sgid) == -1){ // used to get the current real groupid, effective groupid and saved set-group id
        error_message();
    }
    int ngroups = getgroups(0, NULL); // gives the total groups the current process is associated with
    if(ngroups == -1){
        error_message();
    }
    groupList = malloc(ngroups * sizeof(gid_t));
    if(groupList == NULL){
        error_message();
    }
    if(getgroups(ngroups, groupList) == -1){
        error_message();
    }
    // uid_t and gid_t are opaque types and vary from system to system based on their architecture like 32 bit or 64 bit systems so to main consistency and prevent type mismatch, they are typecast to (uintmax_t) type ... which is max size of integer
    printf("Real User ID: %ju\nEffective User ID: %ju\nSaved User Set ID: %ju\n", (uintmax_t)ruid, (uintmax_t)euid, (uintmax_t)suid); // uintmax_t is 8 byte max value without sign. %ju => j = length modifier and u = unsigned decimal. this is for uintmax_t
    printf("Real Group ID: %ju\nEffective Group ID: %ju\nSaved Group Set ID: %ju\n", (uintmax_t)rgid, (uintmax_t)egid, (uintmax_t)sgid);
    printf("total groups: %d\n", ngroups);
    for(int i=0; i<ngroups; i++){
        /*
            getgrgid() searches the system's group's database(typically /etc/group) for a matching numeric group ID and returns a pointer to struct group.
        */
        struct group *grp = getgrgid(groupList[i]); 
        if(grp == NULL){
            continue;
        }
        printf("%ju(%s)\n", (uintmax_t)groupList[i], grp->gr_name);
    }
    free(groupList);
    return 0;
}