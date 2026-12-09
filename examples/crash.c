#include <signal.h>


int main() {
    return raise(SIGSEGV);
}