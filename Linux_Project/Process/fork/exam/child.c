#include <stdio.h>

#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>

int main(void)
{
    int f = open("/home/namduy/Documents/Linux_Project/Process/fork/exam/file.txt", O_CREAT | O_RDWR, 0644);
    ssize_t size = write(f, "hello world", 11);
    close(f);
    if(size != -1)
        exit(0);
    else
        exit(1);
}

