/*                                                                                   MAIN.C                                                                                                           */


#include "main.h"

/* 
 * PROMPT : Customizable using Environmental Variable PS1.
 * Execute EXTERNAL Command
 * INTERNAL Command Execution
 * SPECIAL Variable - echo $$ -> PID OF SHELL, $? -> EXIT VALUE OF LAST CMD EXECUTED, $SHELL -> PATH OF SHELL, echo with any string
 *
 */


int exit_value;
int bg_process[100], bg_count = 0;

void sigchld_handler(int signum)
{
    int status;
    pid_t pid;
    while ((pid = waitpid(-1, &status, WNOHANG)) > 0)
    {
        printf("Background process %d terminated with exit code %d\n", pid, WEXITSTATUS(status));
        for (int i = 0; i < bg_count; i++)
        {
            if (bg_process[i] == pid)
            {
                for (int j = i; j < bg_count - 1; j++)
                {
                    bg_process[j] = bg_process[j + 1];
                }
                bg_count--;
                break;
            }
        }
    }
}

void sigint_handler(int signum)
{
    printf("\nCaught SIGINT. Use 'exit' to quit.\n");
    fflush(stdout);
}

void sigtstp_handler(int signum)
{
    printf("\nCaught SIGTSTP. Use 'bg' to resume or 'fg' to bring to foreground.\n");
    fflush(stdout);
}

int echo(char *input)
{
    if (!strcmp(input + 5, "$$")) // Handle PID
    {
        printf("%d\n", getpid());
    }
    else if (!strcmp(input + 5, "$SHELL")) // Handle $SHELL
    {
        printf("%s/Minishell\n", get_current_dir_name());
    }
    else if (!strcmp(input + 5, "$?")) // Handle last exit value
    {
        printf("%d\n", exit_value);
    }
    else
    {
        printf("%s\n", input + 5);
    }
    return 0;
}

int main()
{
    char user_input[50], prompt[50] = "Minishell$ ";
    short int ret;

    signal(SIGCHLD, sigchld_handler);
    signal(SIGINT, sigint_handler);
    signal(SIGTSTP, sigtstp_handler);

    while (1)
    {
        printf("%s", prompt);
        if (!fgets(user_input, sizeof(user_input), stdin))
            continue;

        user_input[strlen(user_input) - 1] = '\0';

        if (strlen(user_input) == 0)
            continue;

        if (!strcmp(user_input, "exit"))
        {
            exit(EXIT_SUCCESS);
        }
        else if (!strncmp(user_input, "PS1=", 4))
        {
            strcpy(prompt, user_input + 4);
            strcat(prompt, " "); // Ensure space after prompt
        }
        else if ((ret = check_command_type(user_input)) == ECHO)
        {
            echo(user_input);
        }
        else if (ret == EXTERNAL)
        {
            execute_external_command(user_input);
        }
        else if (ret == INTERNAL)
        {
            execute_internal_command(user_input);
        }
        else
        {
            printf("Command not found: %s\n", user_input);
        }
    }
}
