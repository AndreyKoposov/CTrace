#include <fcntl.h>
#include <unistd.h>


int main() {
    int fd = open("/etc/hostname", O_RDONLY);
    close(fd);

    return 0;
}