#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>

// Được định nghĩa trong linker script
extern char _end;
static char *heap_end = 0;

// Cấp phát động (cho malloc, heap_4.c)
caddr_t _sbrk(int incr)
{
    if (heap_end == 0)
        heap_end = &_end;

    char *prev_heap_end = heap_end;
    heap_end += incr;

    return (caddr_t)prev_heap_end;
}

// Các syscall stub khác (tránh lỗi link)
int _close(int file) { return -1; }
int _fstat(int file, struct stat *st) { st->st_mode = S_IFCHR; return 0; }
int _isatty(int file) { return 1; }
int _lseek(int file, int ptr, int dir) { return 0; }
int _read(int file, char *ptr, int len) { return 0; }

// Cho printf (tạm thời không xuất ra đâu cả)
int _write(int file, char *ptr, int len)
{
    // Nếu bạn đã có hàm USART1_SendChar(c) thì có thể loop gửi từng ký tự ở đây
    return len;
}
