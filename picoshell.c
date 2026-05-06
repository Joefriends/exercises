

#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>
#include <stdio.h>

int    picoshell(char **cmds[])
{
    pid_t pid;
    int fd[2];
    
    int last_fd = -1;
    int i = 0;


    while(cmds[i])
    {
        if (cmds[i + 1])
        {
            if (pipe(fd) == -1)
                return 1;
        }
        else
        {
            fd[0] = -1;
            fd[1] = -1;
        }

        pid = fork();

        if (pid < 0)
        {
            if (fd[0] != -1)
                close(fd[0]);
            if (fd[1] != -1)
                close(fd[1]);
            if (last_fd != -1)
                close(last_fd);
            return 1;
        }

        if (pid == 0)
        {
            if (last_fd != -1)
            {
                if(dup2(last_fd, STDIN_FILENO) == -1)
                {
                    exit(1);
                }
                close(last_fd);
            }
            if (fd[1] != -1)
            {
                if(dup2(fd[1], STDOUT_FILENO) == -1)
                {
                    exit(1);
                }
                close(fd[0]);
                close(fd[1]);
            }
            execvp(cmds[i][0], cmds[i]);
            exit (1);
        
        }
        else
        {
            if (last_fd != -1)
                close(last_fd);
            if (fd[1] != -1)
                close(fd[1]);
            last_fd = fd[0];
            
        }
        i++;

        

    }

    while(wait(NULL) > 0)
        {
            ;
        }

        return (0);



}