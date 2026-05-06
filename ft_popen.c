#include <unistd.h>
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

int ft_popen(const char *file, char *const argv[], char type)
{

    int i = 0;

    int fd[2];

    pid_t pid;

    last_fd = -1;


    if (!file || !argv || !argv[0] || type != 'r' || type != 'w')
        return (-1);

    if (pipe(fd) == -1)
        return (-1);

    pid = fork();

    if (pid < 0)
    {
        close(fd[0]);
        close(fd[1]);
        return(-1);
    }
    if (pid == 0)
    {
        if (type == 'r')
        {
            if (dup2(fd[1], STDOUT_FILENO) == -1)
            {
                close(fd[0]);
                close(fd[1]);
                exit(1);
            }
        }
        else
        {
            if (dup2(fd[0], STDIN_FILENO) == -1)
            {
                close(fd[0]);
                close(fd[1]);
                exit(1);
            }

        }
        close(fd[0]);
        close(fd[1]);

        execvp(file, argv);
        exit(1);
        

    }
    else
    {

        if (type == r)
        {
            close(fd[1]);
            return (fd[0]);
        }
        else
        {
            close(fd[0]);
            return (fd[1]);
        }
    }

}