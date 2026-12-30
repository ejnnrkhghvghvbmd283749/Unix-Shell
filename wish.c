#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(int argc, char *argv[]){

    char* line = NULL;
    size_t size = 0;
    char* args[100];
    char* args2[100];
    char paths[200];

    char* pp[100] = {"/bin"};

    char* file;
    FILE* read = stdin;

    if(argc == 2){
        if((read = fopen(argv[1], "r") ) == NULL){
            printf(stderr, "An error has occurred\n");
            exit(1);
        }

    }
    if(argc > 2){
        printf(stderr, "An error has occurred\n");
        exit(1);
    }

    while(1){

        if(input == stdin){
            printf("wish> ");
        }

        if(getline(&line, &size, input) == -1){

            break;
        }

        if(strcmp(line, "exit\n") == 0){
            if(args[1] == NULL){
                break;
            }else{
                fprintf(stderr, "An error has occurred\n");
            }
        }

        int count = 0;
        int index = 1;
        args[0] = strtok(line, " \t\n");

        while(args[count] != NULL){

            args[index] = strtok(NULL, " \t\n");

            index++;
            count++;
        }

        if(strcmp(args[0], "cd") == 0){
            if(args[1] == NULL){
                fprintf(stderr, "An error has occurred\n");
            }else if(args[2] != NULL){
                fprintf(stderr, "An error has occurred\n");
            }else{
                if(chdir(args[1]) == -1){
                    fprintf(stderr, "An error has occurred\n");
                }
            }
        }

        if(strcmp(args[0], "path") == 0){
            int j = 0;
            for(int i = 0; i < 100; i++){
                if(args[i + 1] != NULL){

                    pp[i] = args[i + 1];

                }else{
                    j = i;
                    break;
                }
            }
            pp[j] = NULL;
        }

        int j = 0;
        int redirection = -1;
        while(args[j] != NULL){

            if(strcmp(args[j], ">") == 0){

                redirection = j;
                break;
            }
            j++;
        }

        if(redirection != -1){
            if(args[redirection + 1] != NULL && args[redirection + 2] == NULL){
                file = args[redirection + 1];
                args[redirection] = NULL;
            }else{
                fprintf(stderr, "An error has occurred\n");
            }
        }

        int parallell = -1;
        int s;

        while(args[s] != NULL){

            if(strcmp(args[s], "&") == 0){

                parallell = s;
                break;
            }
            s++;
        }

        if(parallell != -1){
            if(parallell == 0 || args[parallell + 1] == NULL){
                fprintf(stderr, "An error has occurred\n");
            }
            args[parallell] = NULL;
        }

        int h = 0;
        int p = parallell + 1;
        while(args[p] != NULL){

            args[h] = args[p]
            h++;
            p++;
        }

        args2[h] = NULL;

        int p = fork();

        if(p < 0){

            perror("Fork failed\n");

        }else if(p == 0){

            int value;
            if(redirection != -1){
                value = open(file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
                if(value == -1){

                    fprintf(stderr, "An error has occurred\n");
                    exit(1);
                }

                if(dup2(value, STDOUT_FILENO) == -1){
                    fprintf(stderr, "An error has occurred\n");
                    exit(1);
                }

                if(dup2(value, STDERR_FILENO) == -1){
                    fprintf(stderr, "An error has occurred\n");
                    exit(1);
                }

                close(value);
            }

            int i = 0;
            while(pp[i] != NULL){

                snprintf(paths, 200, "%s/%s",pp[i], args[0]);

                if (access(paths, X_OK) == 0){

                    execv(paths, args);
                }

                i++;
            }

            fprintf(stderr, "An error has occurred\n");
            exit(1);

        }else{

            if(parallell != -1){

                int p2 = fork();

                if(p2 < 0){

                    fprintf(stderr, "An error has occurred\n");

                }else if(p2 == 0){

                    int i = 0;
                    while(pp[i] != NULL){

                        snprintf(paths, 200, "%s/%s",pp[i], args2[0]);

                        if (access(paths, X_OK) == 0){
                            execv(paths, args2);
                        }

                        i++;
                    }

                    fprintf(stderr, "An error has occurred\n");
                    exit(1);

                }else{
                    wait(NULL);
                    wait(NULL);
                }
            }else{

                wait(NULL);
            }
        }
    }
    if(input != stdin){
        fclose(input);
    }

    free(line);
    return 0;
}