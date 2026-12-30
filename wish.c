#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]){

    char* line = NULL;
    size_t size = 0;
    char* args[100];

    while(1){

        printf("wish> ");

        if(getline(&line, &size, stdin) == -1){

            break;
        }

        if(strcmp(line, "exit\n") == 0){
            break;
        }

        int count = 0;
        int index = 1;
        args[0] = strtok(line, " \t\n");

        while(args[count] != NULL){

            args[index] = strtok(NULL, " \t\n");

            index++;
            count++;
        }

        printf("User entered: %s\n", args[0]);
    }
    free(line);
    return 0;
}