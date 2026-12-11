#ifndef SYSCALLS_INFO_H
#define SYSCALLS_INFO_H


/*
i = int
f = flags
p - pointer
s = size_t
z = ssize_t
o = off_t
a = at_fd
m = mode
g = sig
e = enum
t = struct
*/

typedef enum syscall_flags {
    NONE, OPEN, PROT, MAP, AT, CLONE
} FlagType;

typedef struct syscall_info {
    char name[19];
    char args[8];
    char ret;
    FlagType flag;
} Syscall;

Syscall syscalls[468] = {
   [  0] = {"read", "ips", 'z', NONE},
   [  1] = {"write", "ips", 'z', NONE},
   [  2] = {"open", "pfm", 'i', OPEN},
   [  3] = {"close", "i", 'i', NONE},
   [  4] = {"stat", "pp", 'i', NONE},
   [  5] = {"fstat", "ip", 'i', NONE},
   [  6] = {"lstat", "pp", 'i', NONE},
   [  7] = {"poll", "pti", 'i', NONE},
   [  8] = {"lseek", "ioi", 'o', NONE},
   [  9] = {"mmap", "psifio", 'p', MAP},
   [ 10] = {"mprotect", "psi", 'i', NONE},
   [ 11] = {"munmap", "ps", 'p', MAP},
   [ 12] = {"brk", "p", 'i', NONE},

   [ 16] = {"ioctl", "ii", 'i', NONE},
   [ 17] = {"pread", "ipso", 'z', NONE},
   [ 18] = {"pwrite", "ipso", 'z', NONE},
   [ 19] = {"readv", "ipi", 'z', NONE},
   [ 20] = {"writev", "ipi", 'z', NONE},
   [ 21] = {"access", "pi", 'i', NONE},
   [ 22] = {"pipe", "p", 'i', NONE},
   [ 23] = {"select", "ipppp", 'i', NONE},

   [257] = {"openat", "ipfm", 'i', OPEN},

   [262] = {"fstatat", "ippf", 'i', AT},
};

#endif