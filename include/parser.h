#ifndef SYSCALLS_H
#define SYSCALLS_H

#include <sys/user.h>


void parser_print_syscall(struct user_regs_struct* regs, bool);


#endif