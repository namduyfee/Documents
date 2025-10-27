#include <stdio.h>

#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>

int main()

{
    int fd = open("newfile1.txt", O_CREAT | O_RDWR, 0644);

    if(fd == -1) {
        printf("error\n");
    }
    printf("File 'newfile.txt' created successfully \n"
            "File descriptor: %d\n", fd);
    char* tmp = (char*)calloc(20, sizeof(char));
    memset(tmp, 'A', 7);
//    char* tmp_r = (char*)calloc(20, sizeof(char));
//    memset(tmp_r, 'B', 5);
    write(fd, tmp, 5);
//    char* r = (char*)calloc(20, sizeof(char));
    off_t count = lseek(fd, 3, SEEK_SET);
//    read(fd, r, 10);
    printf("%ld\n", count);

    char t;
    read(fd, &t, 1);
    printf("%c\n", t);
    close(fd);
}


