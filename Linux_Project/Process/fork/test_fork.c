
#include <stdio.h>

#include <unistd.h>
int tem = 10;

int main()

{
    int pid;
    printf("start\n");
    pid = fork();
    if(0 != pid) {
        printf("i am parent, pid : %d, tem : %d\n", getpid(), tem);
        tem = 1;
    }
    else if(-1 == pid)
        printf("error\n");
    else {
        sleep(2);
        printf("i am child, pid : %d, tem : %d\n", getpid(), tem);
    }
    return 0;

}





