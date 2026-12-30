#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]){

    char* line = NULL;
    size_t size = 0;
    char* args[100];
    char paths[200];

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

        int p = fork();

        if(p < 0){

            perror("Fork failed\n");

        }else if(p == 0){

            snprintf(paths, 200, "/bin/%s", args[0]);

            if (access(paths, X_OK) == 0){
                execv(paths, args);

            }
            printf(stderr, "An error has occurred\n");
            exit(1);

        }else{

            wait(NULL);
        }
    }
    free(line);
    return 0;
}