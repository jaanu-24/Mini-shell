/*                                                                                       COMMON.C                                                                                                     */


#include "main.h"

char *internal_cmd[] = {"cd", "pwd", "fg", "bg", "jobs", NULL};
short int cmd_ind;

int check_command_type(char *input)
{
    char cmd[100];
    sscanf(input, "%s", cmd); // Extract command from input

    if (!strcmp(cmd, "echo"))
    {
        return ECHO;
    }

    for (int i = 0; internal_cmd[i] != NULL; i++)
    {
        if (!strcmp(cmd, internal_cmd[i]))
        {
            cmd_ind = i;
            return INTERNAL;
        }
    }

    return EXTERNAL;
}
