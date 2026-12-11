#include <fcntl.h>
#include <unistd.h>


int main() {
    int fd = open("/etc/hostname", 0);
    close(fd);

    return 0;
}