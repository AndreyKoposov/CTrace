#ifndef SYSCALLS_H
#define SYSCALLS_H

#include <sys/user.h>
#include <stdbool.h>


void parser_print_syscall(int pid, struct user_regs_struct* regs, bool);


#endif