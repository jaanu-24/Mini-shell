/*                                                                             EXECUTE_INTERNAL_COMMAND.C                                                                                             */


#include "main.h"

extern short int cmd_ind;
extern int bg_process[100], bg_count;
extern int exit_value;

char *get_current_dir_name()
 {
     char *buffer = getcwd(NULL, 0);
     if (!buffer)
     {
         perror("getcwd");
         return "";
     }
     return buffer;
 }

int execute_internal_command(char *input)
{
    switch (cmd_ind)
    {
        case 0: // cd
            if (chdir(input + 3) == -1)
            {
                perror("cd");
            }
            break;

        case 1: // pwd
            printf("%s\n", get_current_dir_name());
            break;

        case 2: // fg
            if (bg_count > 0)
            {
                int pid = bg_process[--bg_count];
                printf("Bringing process %d to foreground\n", pid);
                int status;
                waitpid(pid, &status, 0);
                if (WIFEXITED(status))
                {
                    exit_value = WEXITSTATUS(status);
                }
                else if (WIFSIGNALED(status))
                {
                    exit_value = WTERMSIG(status);
                }
                else if (WIFSTOPPED(status))
                {
                    exit_value = WSTOPSIG(status) + 128;
                }
            }
            else
            {
                printf("No background processes to bring to foreground\n");
            }
            break;

        case 3: // bg
            if (bg_count > 0)
            {
                int pid = bg_process[bg_count - 1];
                printf("Resuming background process %d\n", pid);
                if (kill(pid, SIGCONT) == -1)
                {
                    perror("bg");
                }
            }
            else
            {
                printf("No stopped background processes to resume\n");
            }
            break;

        case 4: // jobs
            if (bg_count > 0)
            {
                printf("Active background processes:\n");
                for (int i = 0; i < bg_count; i++)
                {
                    printf("[%d] PID: %d\n", i + 1, bg_process[i]);
                }
            }
            else
            {
                printf("No active background processes\n");
            }
            break;

        default:
            printf("Unsupported internal command\n");
    }
    return 0;
}

