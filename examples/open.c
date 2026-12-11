#include <fcntl.h>
#include <unistd.h>


int main() {
    int fd = open("/etc/hostname", O_APPEND|O_RDWR|O_DIRECTORY);
    close(fd);

    return 0;
}