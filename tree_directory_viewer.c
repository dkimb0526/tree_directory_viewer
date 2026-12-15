#include <stdio.h>
#include <dirent.h>

int walk(const char *path){
    DIR *dir = opendir(path);

    if (dir){
        //printf("%s\n", dir);
        
        struct dirent *entry = readdir(dir);
        while (entry != NULL){
            printf("%s\n", (*entry).d_name);
            entry = readdir(dir);

        }
        
        closedir(dir);
    }
    else{
        perror("opendir");
        return 1;
    }
    return 0;
}

int main (int argc, char **argv){

    //storing the address of first char

    const char *path = ".";

    if (argc > 1) {
        path = argv[1];
    }

    int err = walk(path);

    return err;
}