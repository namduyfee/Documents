#include <stdio.h>

#include <unistd.h>

int main(void)
{
    int pid;
    pid = fork();
    if(0 == pid) {
        execl("/home/namduy/Documents/Linux_Project/Process/fork/exam/child",(char*)NULL);
    }
    else if(0 < pid) {
        int status;
        wait(&status);
        printf("status child process : %d\n", status);
    }
    return 0;
}






