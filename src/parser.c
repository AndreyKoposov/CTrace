#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <stdlib.h>

#include "parser.h"
#include "syscalls_info.h"


void _parse_arg(char type, unsigned long long value, char* buffer, size_t maxlen) {
    switch (type)
    {
    case 'i':
        snprintf(buffer, maxlen, "%d", (int)value);
        break;
    case 'p':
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
        snprintf(buffer, maxlen, "%o", value);
        break;
    case 'g':
        char* str = strsignal((int)value);
        if (!str)
            return -1;
        snprintf(buffer, maxlen, "%s", str);
        free(str);
        break;
    
    default:
        snprintf(buffer, maxlen, "%llu", value);
    }
}

void parser_print_syscall(struct user_regs_struct* regs) {
    int syscall_idx = regs->orig_rax;

    Syscall syscall = syscalls[syscall_idx];

    char buffer[6][64] = {0};
    char ret[16] = {0};

    // rdi, rsi, rdx, r10, r8, r9
    if (strlen(syscall.args) >= 1)
        _parse_arg(syscall.args[0], regs->rdi, buffer[0], 64);
    if (strlen(syscall.args) >= 2)
        _parse_arg(syscall.args[1], regs->rsi, buffer[1], 64);
    if (strlen(syscall.args) >= 3)
        _parse_arg(syscall.args[2], regs->rdx, buffer[2], 64);
    if (strlen(syscall.args) >= 4)
        _parse_arg(syscall.args[3], regs->r10, buffer[3], 64);
    if (strlen(syscall.args) >= 5)
        _parse_arg(syscall.args[4], regs->r8, buffer[4], 64);
    if (strlen(syscall.args) >= 6)
        _parse_arg(syscall.args[5], regs->r9, buffer[5], 64);

    _parse_arg(syscall.ret, regs->rax, ret, 16);

    char result[128];
    int total = 0;

    total += snprintf(result+total, 128-total, "%s(", syscall.name);
    for (int i = 0; i < 6; i++) {
        if (strlen(buffer[i]) > 0) {
            total += snprintf(result+total, 128-total, "%s, ", buffer[i]);
        }
    }
    total += snprintf(result+total, 128-total, ") = %s\n", ret);
}