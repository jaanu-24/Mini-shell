/*                                                                              EXECUTE_EXTERNAL_COMMAND.C                                                                                            */


#include "main.h"

extern int exit_value;
extern int bg_process[100], bg_count;

int execute_external_command(char *input)
{
    int bg = 0;
    if (input[strlen(input) - 1] == '&')
    {
        bg = 1;
        input[strlen(input) - 1] = '\0';
    }

    int pid = fork();

    if (pid == 0)
    {
        char *cmd[100];
        int i = 0;
        char *token = strtok(input, " ");

        while (token != NULL)
        {
            cmd[i++] = token;
            token = strtok(NULL, " ");
        }
        cmd[i] = NULL;

        if (execvp(cmd[0], cmd) == -1)
        {
            perror("execvp");
            exit(errno);
        }
    }
    else if (pid > 0)
    {
        if (bg)
        {
            bg_process[bg_count++] = pid;
            printf("Background process started with PID: %d\n", pid);
        }
        else
        {
            int status;
            if (waitpid(pid, &status, WUNTRACED) == -1)
            {
                perror("waitpid");
                return -1;
            }

            if (WIFEXITED(status))
            {
                printf("Child %d terminated normally with code %d\n", pid, (exit_value = WEXITSTATUS(status)));
            }
            else if (WIFSIGNALED(status))
            {
                printf("Child %d terminated by signal %d\n", pid, (exit_value = WTERMSIG(status)));
            }
            else if (WIFSTOPPED(status))
            {
                printf("Child %d stopped by signal %d\n", pid, (exit_value = WSTOPSIG(status)));
                exit_value += 128;
            }
        }
    }
    else
    {
        perror("fork");
    }
    return 0;
}

