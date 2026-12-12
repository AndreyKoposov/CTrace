#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <signal.h>
#include <errno.h>
#include <stdio.h>
#include <sys/user.h>
#include <stdbool.h>

#include "parser.h"


void start_tracee(char* path, char* envp[]) {
    // Аргументы tracee
    char* args[] = {path, NULL};

    // Даем разраешение на трассировку
    if (ptrace(PTRACE_TRACEME) == -1) {
        perror("ptrace");
        _exit(EXIT_FAILURE);
    }

    // Запускаем программу
    if (execve(path, args, envp) == -1) {
        perror("execve");
        _exit(EXIT_FAILURE);
    }
}

int start_tracer(int pid) {
    int sig = 0;
    int in_sys_call = 0;
    int wstatus = 0;
    struct user_regs_struct regs = {0};
    int status = 0;

    while (1) {
        // Просим дочерний процесс остановиться на следующем входе/выходе системного вызова
        if (ptrace(PTRACE_SYSCALL, pid, NULL, sig == SIGTRAP ? 0 : sig) == -1) {
            perror("ptrace");
            exit(EXIT_FAILURE);
        }

        // Сбрасываем сигнал
        sig = 0;

        // Ждем смены состояния дочернего процесса
        if (waitpid(pid, &wstatus, 0) == -1) {
            if (errno == EINTR) continue;
            perror("waitpid");
            status = -1;
            break;
        }

        // Процесс завершен
        if (WIFEXITED(wstatus)) {
            status = WEXITSTATUS(wstatus);
            break;
        }
        // Процесс получил сигнал
        if (WIFSIGNALED(wstatus)) {
            sig = WTERMSIG(wstatus);
            fprintf(stderr, "Process terminated with signal %d\n", sig);
            status = sig;
            break;
        }
        // Процесс не остановлен
        if (!WIFSTOPPED(wstatus))
            continue;

        // Определяем тип SIGTRAP'а
        if ((wstatus >> 8) == (SIGTRAP | PTRACE_EVENT_FORK << 8)) {
            fprintf(stderr, "FORK EVENT\n");
            continue;
        }

        // Определяем сигнал остановки
        sig = WSTOPSIG(wstatus);

        // Если сигнал не syscall-stop то печатаем его
        if (sig != SIGTRAP) {
            fprintf(stderr, "SIGNAL: %d\n", sig);
            continue;
        }

        // Читаем регистры
        if (ptrace(PTRACE_GETREGS, pid, 0, &regs) == -1) {
            perror("ptrace");
            continue;
        }
        
        // Отладочная информация
        if (in_sys_call)
            parser_print_syscall(pid, &regs, true);
        // Если в rax лежит -38 - значит это вход в syscall
        in_sys_call = regs.rax == -38ull ? 1 : 0;
    }

    // Если из последнего вызова не вышли - все равно печатаем
    if (in_sys_call)
        parser_print_syscall(pid, &regs, false);

    return status;
}

int main(int argc, char* argv[], char* envp[]) {
    // Парсим аргументы
    if (argc != 2) {
        fprintf(stderr, "Usage: ctrace <program>\n");
        return -1;
    }

    // Запускаем дочерний процесс
    int pid = fork();
    if (pid == -1)
        return -1;
    if (pid == 0) 
        start_tracee(argv[1], envp);

    // Ждем смены состояния дочернего процесса
    int wstatus;
    if (waitpid(pid, &wstatus, 0) == -1) {
        perror("waitpid");
        return -1;
    }

    // Проверяем статус на STOPPED
    if (WIFSTOPPED(wstatus) && WSTOPSIG(wstatus) == SIGTRAP)
        fprintf(stderr, "START TRACING\n");
    else
        return -1;

    // Посылаем KILL дочернему процессу при завершении tracer
    // Отслеживаем syscall-stop события
    if (ptrace(PTRACE_SETOPTIONS, pid, NULL, PTRACE_O_EXITKILL|PTRACE_O_TRACEFORK) == -1) {
        perror("ptrace");
        return -1;
    }

    // Главный цикл
    return start_tracer(pid);
}