#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <errno.h>

#define BUF_SIZE 256
#define MAX_PATH_LEN 256

#include "parser.h"
#include "syscalls_info.h"
#include "mem_reader.h"


typedef struct arg {
    char type;
    FlagType flag;
} Arg;

void _parse_flag(char* buffer, size_t maxlen, unsigned long long value, FlagType ft) {
    int total = 0;
    char* flags[16];
    int i = 0;

    switch (ft)
    {
    case OPEN:
        if      ((value & O_ACCMODE) == 0)  flags[i++] = "O_RDONLY";
        else if ((value & O_ACCMODE) == 1)  flags[i++] = "O_WRONLY";
        else if ((value & O_ACCMODE) == 2)  flags[i++] = "O_RDWR";

        if ((value & O_APPEND) != 0)        flags[i++] = "O_APPEND";
        if ((value & O_DIRECTORY) != 0)     flags[i++] = "O_DIRECTORY";
        if ((value & O_CREAT) != 0)         flags[i++] = "O_CREAT";
        if ((value & O_EXCL) != 0)          flags[i++] = "O_EXCL";
        if ((value & O_TRUNC) != 0)         flags[i++] = "O_TRUNC";
        if ((value & O_NONBLOCK) != 0)      flags[i++] = "O_NONBLOCK";
        if ((value & O_CLOEXEC) != 0)       flags[i++] = "O_CLOEXEC";
        if ((value & O_NOFOLLOW) != 0)      flags[i++] = "O_NOFOLLOW";
        break;
    case MAP:
        if ((value & MAP_SHARED) != 0)      flags[i++] = "MAP_SHARED";
        if ((value & MAP_PRIVATE) != 0)     flags[i++] = "MAP_PRIVATE";
        if ((value & MAP_ANONYMOUS) != 0)   flags[i++] = "MAP_ANONYMOUS";
        if ((value & MAP_FIXED) != 0)       flags[i++] = "MAP_FIXED";
        if ((value & MAP_NORESERVE) != 0)   flags[i++] = "MAP_NORESERVE";
        break;
    case PROT:
        if ((value & PROT_READ) != 0)       flags[i++] = "PROT_READ";
        if ((value & PROT_WRITE) != 0)      flags[i++] = "PROT_WRITE";
        if ((value & PROT_EXEC) != 0)       flags[i++] = "PROT_EXEC";
        if ((value & PROT_NONE) != 0)       flags[i++] = "PROT_NONE";
        break;

    default:
        break;
    }

    for (int j = 0; j < i; j++) {
        if (j != 0)
            total += snprintf(buffer+total, maxlen-total, "|");
        total += snprintf(buffer+total, maxlen-total, "%s", flags[j]);
    }
}

void _parse_arg(int pid, char type, unsigned long long value, char* buffer, size_t maxlen, char ft) {
    char* str = NULL;
    char path[MAX_PATH_LEN] = {0};
    ssize_t total = 0;
    ssize_t read = 0;

    switch (type)
    {
    case 'i':
        if ((long)value < 0 && (long)value > (long)-4096) {
            str = strerror(-value);
            snprintf(buffer, maxlen, "-1 (%s)", str);
        }
        else
            snprintf(buffer, maxlen, "%d", (int)value);
        break;
    case 'p':
        if (value == 0)
            snprintf(buffer, maxlen, "%s", "NULL");
        else
            snprintf(buffer, maxlen, "%p", (void*)value);
        break;
    case 's':
        snprintf(buffer, maxlen, "%zu", (unsigned long)value);
        break;
    case 'z':
        snprintf(buffer, maxlen, "%zu", (unsigned long)value);
        break;
    case 'o':
        snprintf(buffer, maxlen, "%ld", (long)value);
        break;
    case 'a':
        if ((int)value == AT_FDCWD)
            snprintf(buffer, maxlen, "AT_FDCWD");
        else 
            snprintf(buffer, maxlen, "%d", (int)value);
        break;
    case 'm':
        snprintf(buffer, maxlen, "%llo", value);
        break;
    case 't':
        snprintf(buffer, maxlen, "struct");
        break;
    case 'c':
        // Читаем память процесса
        if (value == 0)
            strcpy(path, "NULL");
        else while (total < MAX_PATH_LEN-1) {
            read = mem_read(pid, (char*)value+total, path, MAX_PATH_LEN-1-total);
            if (read == 0) break;
            if (read < 0) {
                if (errno == EFAULT)
                    continue;
                else
                    break;
            }
            total += read;
        }
        //Обрезаем строку, если та слишком длинная
        if (strlen(path) >= MAX_PATH_LEN-1 && MAX_PATH_LEN >= 6) {
            path[MAX_PATH_LEN-6] = '\0';
            snprintf(buffer, maxlen, "\"%s...\"", path);
        }
        else
            snprintf(buffer, maxlen, "\"%s\"", path);
        break;
    case 'g':
        str = strsignal((int)value);
        snprintf(buffer, maxlen, "%s", str);
        break;
    case 'f':
        _parse_flag(buffer, maxlen, value, ft);
        break;
    case 'v':
        break;
    default:
        snprintf(buffer, maxlen, "%llu", value);
    }
}

void _get_args(char* string, Arg args[], size_t* len) {
    int counter = 0;
    char type = 0;
    size_t str_len = strlen(string);

    for (size_t i = 0; i < str_len; i++) {
        FlagType ft = {0};
        if (string[i] == 'f') {
            if (string[i+1] == 'M') ft = MAP;
            if (string[i+1] == 'P') ft = PROT;
            if (string[i+1] == 'O') ft = OPEN;
            if (string[i+1] == 'A') ft = AT;
            type = string[i++];
        }
        else {
            type = string[i];
            ft = NONE;
        }

        args[counter].type = type;
        args[counter].flag = ft;

        counter++;
    }

    *len = counter;
}

void parser_print_syscall(int pid, struct user_regs_struct* regs, bool has_ret) {
    if (regs->orig_rax >= 468) return;

    Syscall syscall = syscalls[regs->orig_rax];

    char buffer[6][BUF_SIZE] = {0};
    char ret[BUF_SIZE] = {0};

    Arg args[6] = {0};
    size_t len = 0;

    _get_args(syscall.args, args, &len);

    // rdi
    if (len >= 1)
        _parse_arg(pid, args[0].type, regs->rdi, buffer[0], BUF_SIZE, args[0].flag);
    // rsi
    if (len >= 2)
        _parse_arg(pid, args[1].type, regs->rsi, buffer[1], BUF_SIZE, args[1].flag);
    // rdx
    if (len >= 3)
        _parse_arg(pid, args[2].type, regs->rdx, buffer[2], BUF_SIZE, args[2].flag);
    // r10
    if (len >= 4)
        _parse_arg(pid, args[3].type, regs->r10, buffer[3], BUF_SIZE, args[3].flag);
    // r8
    if (len >= 5)
        _parse_arg(pid, args[4].type, regs->r8, buffer[4], BUF_SIZE, args[4].flag);
    // r9
    if (len >= 6)
        _parse_arg(pid, args[5].type, regs->r9, buffer[5], BUF_SIZE, args[5].flag);

    if (has_ret)
        _parse_arg(pid, syscall.ret, regs->rax, ret, BUF_SIZE, NONE);
    else 
        snprintf(ret, BUF_SIZE, "?");

    char result[BUF_SIZE];
    int total = 0;

    if (strlen(syscall.name) > 0)
        total += snprintf(result+total, BUF_SIZE-total, "%s(", syscall.name);
    else
        total += snprintf(result+total, BUF_SIZE-total, "syscall_%d(", (int)regs->orig_rax);

    for (int i = 0; i < 6; i++) {
        if (strlen(buffer[i]) > 0) {
            if (i != 0) 
                total += snprintf(result+total, BUF_SIZE-total, ", ");
            total += snprintf(result+total, BUF_SIZE-total, "%s", buffer[i]);
        }
    }
    total += snprintf(result+total, BUF_SIZE-total, ") = %s\n\n", ret);

    fprintf(stderr, "%s", result);
}