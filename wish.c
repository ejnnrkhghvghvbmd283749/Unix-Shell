#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

//Reference: https://brennan.io/2015/01/16/write-a-shell-in-c/
//Reference: https://amolsingh.in/articles/building-a-tiny-unix-like-shell-in-c
//Reference: https://web.stanford.edu/~ouster/cs111-spring21/proj_shell/

int main(int argc, char *argv[]){

    char* line = NULL;
    size_t size = 0;
    char* args[100];
    char* args2[100];
    char paths[200];

    char* pp[100] = {"/bin"};

    char* file;
    FILE* read = stdin;

    //Checks number of given arguments including a file
    if(argc == 2){
        if((read = fopen(argv[1], "r") ) == NULL){
            fprintf(stderr, "An error has occurred\n");
            exit(1);
        }

    }else if(argc > 2){
        fprintf(stderr, "An error has occurred\n");
        exit(1);
    }

    while(1){

        //Shows prompt when it is in interactive mode
        if(read == stdin){
            printf("wish> ");
        }

        //Reads the command from the input
        if(getline(&line, &size, read) == -1){
            if(feof(read)){
                break;
            }else{
                fprintf(stderr, "An error has occurred\n");
                break;
            }
        }

        //Splits command into individual parts
        int i = 0;
        char *token = strtok(line, " \t\n");

        while(token != NULL){
            args[i++] = token;
            token = strtok(NULL, " \t\n");
        }

        args[i] = NULL;

       //Empty inouts are skipped
        if(args[0] == NULL){
            continue;
        }

        //Handles built-in exit command
        if(strcmp(args[0], "exit") == 0){
            if(args[1] == NULL){
                break;
            }else{
                fprintf(stderr, "An error has occurred\n");
                continue;
            }
        }

        //Handles built-in cd command
        if(strcmp(args[0], "cd") == 0){
            if(args[1] == NULL || args[2] != NULL){
                fprintf(stderr, "An error has occurred\n");
            }else if (chdir(args[1]) == -1){
                fprintf(stderr, "An error has occurred\n");

            }
            continue;
        }

        //Handles built-in path command
        if(strcmp(args[0], "path") == 0){
            int j = 0;
            for(int i = 0; i < 99; i++){
                if(args[i + 1] != NULL){

                    pp[i] = args[i + 1];

                }else{
                    j = i;
                    break;
                }
            }
            pp[j] = NULL;
            continue;
        }

        //Searches for redirection operator in the command
        int j = 0;
        int redirection = -1;
        while(args[j] != NULL){

            if(strcmp(args[j], ">") == 0){

                redirection = j;
                break;
            }
            j++;
        }

        //Get the file name using redirection index
        if(redirection != -1){
            if(args[redirection + 1] != NULL && args[redirection + 2] == NULL && redirection != 0){
                file = args[redirection + 1];
                args[redirection] = NULL;
            }else{
                fprintf(stderr, "An error has occurred\n");
                continue;
            }
        }
        //Find the index of the parallell execution operator
        int parallell = -1;
        int s = 0;

        while(args[s] != NULL){

            if(strcmp(args[s], "&") == 0){

                parallell = s;
                break;
            }
            s++;
        }

        //Split the received input into two separate commands
        if(parallell != -1){
            if(parallell == 0 || args[parallell + 1] == NULL){
                fprintf(stderr, "An error has occurred\n");
                continue;
            }
            args[parallell] = NULL;
            int h = 0;
            int po = parallell + 1;
            while(args[po] != NULL){

                args2[h] = args[po];
                h++;
                po++;
            }
            args2[h] = NULL;
        }

        //Create a child process to in order to execute the first command
        int p = fork();

        if(p < 0){

            fprintf(stderr, "An error has occurred\n");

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
            //Search the paths for the command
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
            //Create the seccod child process to execute the seccond command
            if(parallell != -1){

                int p2 = fork();

                if(p2 < 0){

                    fprintf(stderr, "An error has occurred\n");
                    wait(NULL);

                }else if(p2 == 0){
                    
                    ////Search the paths for the seccond command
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
                    //Wait for the process to finnish
                    wait(NULL);
                    wait(NULL);
                }
            }else{

                wait(NULL);
            }
        }
    }
    //Close the input file after reading commands
    if(read != stdin){
        if(fclose(read) == EOF){
            fprintf(stderr, "An error has occurred\n");
            exit(1);
        }
    }

    free(line);
    return 0;
}