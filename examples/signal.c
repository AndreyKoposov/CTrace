#include <signal.h>
#include <unistd.h>


void handler(int sig) {
    (void)sig;
    printf("SIGNAL\n");
}

int main() {
    signal(SIGUSR1, handler);
    raise(SIGUSR1);
    return 0;
}