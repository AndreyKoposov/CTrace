#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <stdlib.h>
#include <fcntl.h>

#include "parser.h"
#include "syscalls_info.h"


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
        if ((value & O_APPEND) != 0)        flags[i++] = "O_APPEND";
        if ((value & O_NONBLOCK) != 0)      flags[i++] = "O_NONBLOCK";
        if ((value & O_CLOEXEC) != 0)       flags[i++] = "O_CLOEXEC";
        if ((value & O_NOFOLLOW) != 0)      flags[i++] = "O_NOFOLLOW";

    default:
        break;
    }

    for (int j = 0; j < i; j++) {
        if (j != 0)
            total += snprintf(buffer+total, maxlen-total, "|");
        total += snprintf(buffer+total, maxlen-total, "%s", flags[j]);
    }
}

void _parse_arg(char type, unsigned long long value, char* buffer, size_t maxlen, FlagType f) {
    char* str;

    switch (type)
    {
    case 'i':
        if ((long)value < 0) {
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
        snprintf(buffer, maxlen, "%d", (int)value);
        break;
    case 'm':
        snprintf(buffer, maxlen, "%llo", value);
        break;
    case 'g':
        str = strsignal((int)value);
        snprintf(buffer, maxlen, "%s", str);
        free(str);
        break;
    case 'f':
        _parse_flag(buffer, maxlen, value, f);
        break;
    
    default:
        snprintf(buffer, maxlen, "%llu", value);
    }
}

void parser_print_syscall(struct user_regs_struct* regs) {
    int syscall_idx = regs->orig_rax;

    Syscall syscall = syscalls[syscall_idx];

    char buffer[6][64] = {0};
    char ret[64] = {0};

    // rdi, rsi, rdx, r10, r8, r9
    if (strlen(syscall.args) >= 1)
        _parse_arg(syscall.args[0], regs->rdi, buffer[0], 64, syscall.flag);
    if (strlen(syscall.args) >= 2)
        _parse_arg(syscall.args[1], regs->rsi, buffer[1], 64, syscall.flag);
    if (strlen(syscall.args) >= 3)
        _parse_arg(syscall.args[2], regs->rdx, buffer[2], 64, syscall.flag);
    if (strlen(syscall.args) >= 4)
        _parse_arg(syscall.args[3], regs->r10, buffer[3], 64, syscall.flag);
    if (strlen(syscall.args) >= 5)
        _parse_arg(syscall.args[4], regs->r8, buffer[4], 64, syscall.flag);
    if (strlen(syscall.args) >= 6)
        _parse_arg(syscall.args[5], regs->r9, buffer[5], 64, syscall.flag);

    _parse_arg(syscall.ret, regs->rax, ret, 64, syscall.flag);

    char result[128];
    int total = 0;

    if (strlen(syscall.name) > 0)
        total += snprintf(result+total, 128-total, "%s(", syscall.name);
    else
        total += snprintf(result+total, 128-total, "syscall_%d(", (int)regs->orig_rax);

    for (int i = 0; i < 6; i++) {
        if (strlen(buffer[i]) > 0) {
            total += snprintf(result+total, 128-total, "%s, ", buffer[i]);
        }
    }
    total += snprintf(result+total, 128-total, ") = %s\n", ret);

    fprintf(stderr, "%s", result);
}