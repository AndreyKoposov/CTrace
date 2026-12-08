#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <signal.h>
#include <errno.h>
#include <stdio.h>
#include <sys/user.h>


void start_tracee(char* path) {
    if (ptrace(PTRACE_TRACEME) == -1) {
        perror("ptrace");
        _exit(EXIT_FAILURE);
    }
    
    char* args[] = {path, NULL};
    char* envp[] = {NULL};

    if (execve(path, args, envp) == -1) {
        perror("execve");
        _exit(EXIT_FAILURE);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) return -1;

    int pid = fork();
    if (pid == 0) 
        start_tracee(argv[1]);

    int wstatus;
    if (waitpid(pid, &wstatus, 0) == -1) {
        perror("waitpid");
        return -1;
    }

    if (ptrace(PTRACE_SETOPTIONS, pid, NULL, PTRACE_O_EXITKILL)) {
        perror("ptrace");
        return -1;
    }

    if (WIFSTOPPED(wstatus))
        printf("START TRACING\n");
    else
        return -1;

    int sig;
    int in_sys_call = 0;
    while (1) {
        if (ptrace(PTRACE_SYSCALL, pid, NULL, 0) == -1) {
            perror("ptrace");
            return -1;
        }

        if (waitpid(pid, &wstatus, 0) == -1) {
            if (errno == EINTR) continue;
            else return -1;
        }

        if (WIFSTOPPED(wstatus))
            sig = WSTOPSIG(wstatus);
        else if (WIFEXITED(wstatus))
            return 0;
        else if (WIFSIGNALED(wstatus))
            return -1;
        else if (WCOREDUMP(wstatus))
            return -1;

        struct user_regs_struct regs;
        ptrace(PTRACE_GETREGS, pid, 0, &regs);
        printf("SIGNAL: %d - syscall %lld\n", sig, (long long)regs.rax);
        in_sys_call = !in_sys_call;
    }
}