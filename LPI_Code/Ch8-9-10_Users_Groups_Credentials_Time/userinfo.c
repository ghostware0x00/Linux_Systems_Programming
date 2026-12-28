/*
    retrieving records from the password file.
*/

#include <pwd.h> // used for getpwnam() and getpwuid()
#include <stdio.h> // used for printf()
#include <errno.h> // used for error handling errno()
#include <string.h> // used for strerror()


int main(int argc, char* argv[]){
    if(argc != 2){
        printf("[!] Usage: ./userinfo <USERNAME>\n");
        return 1;
    }
    struct passwd *pwd;
    /*
        struct passwd structure
            struct passwd {
            char *pw_name;        ---> Login name (username) 
            char *pw_passwd;      ---> Encrypted password
            uid_t pw_uid;         ---> User ID
            gid_t pw_gid;         ---> Group ID
            char *pw_gecos;       ---> Comment (user information)
            char *pw_dir;         ---> Initital working (home) directory
            char *pw_shell;       ---> Login Shell
        };
    */
    pwd = getpwnam(argv[1]);
    /*
        getpwnam() function is used to retrieve information about the user
        arguments required by getpwnam() :-
        <---------------------------------->
        struct passwd *getpwnam(const char* name);
        arg1 => string for the username to retrieve information about
        returns a pointer if successful else returns NULL
    */
    if(pwd == NULL){
        if(errno == 0 || errno == ENOENT){
            printf("[!] user not found or couldn't retrieve information\n");
            return 2;
        }
        else{
            printf("error code %d: %s\n", errno, strerror(errno));
            return 3;
        }
    }
    printf("+---------------------------------+\n");
    printf("Displaying $%s user Information\n", argv[1]);
    printf("+---------------------------------+\n");
    printf("login username: %s\n", pwd->pw_name);
    printf("user password: %s\n", pwd->pw_passwd);
    printf("user UID: %lu\n", (unsigned long int)pwd->pw_uid);
    printf("user GID: %lu\n", (unsigned long int)pwd->pw_gid);
    printf("user home directory: %s\n", pwd->pw_dir);
    printf("user login shell: %s\n", pwd->pw_shell);
    return 0;
}