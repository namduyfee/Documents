#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>


int main()

{
    int fd = open("newfile1.txt", O_CREAT | O_RDONLY);
    if(fd == -1) {
        printf("error\n");
    }
    char* c = (char*)calloc(100, sizeof(char));
    lseek(fd, 0, SEEK_END);
    int rd = read(fd, c, 10);
    printf("called read(% d, c, 10). returned that"
            "%d bytes were read.\n", fd, rd);
    printf("%d\n", c[0]);
    close(fd);

}

