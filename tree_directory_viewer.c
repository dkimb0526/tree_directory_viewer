#include <stdio.h>
#include <dirent.h>
#define BLUE "\e[1;34m"
#define RESET "\e[0m"
#include <string.h>
void print_file(const char *name, int is_dir){

    if (is_dir){
        printf(BLUE "%s\n" RESET, name);
    }

    else {

        printf("%s\n", name);

    }

}

int walk(const char *path){
    DIR *dir = opendir(path);

    if (!dir){
        perror("opendir");
        return 1;
    }

    struct dirent *dp;

    while ((dp = readdir(dir)) != NULL){
        //storing starting address of first string from directory
        const char *name = dp -> d_name;
        //printf("%s\n", name);

        //ignore current directory or parent directory so u dont keep going
        if (strcmp(name, ".") == 0 || strcmp(name, "..") ==0){
            continue;
        }

        if (dp -> d_type == DT_DIR){
            //is dir
            print_file(name, 1);

            //walk to subtree
            size_t len = strlen(path) + strlen(name) + 2;
            char sub_path[len];
            //print the path while storing into my sub_path var
            snprintf(sub_path, len, "%s/%s", path, name);
            //call walk on it again
            walk(sub_path);

        }else{
            //is file
            print_file(name, 0);
        }

    }

    closedir(dir);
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