#ifndef SYSCALLS_INFO_H
#define SYSCALLS_INFO_H


/*
i = int
f = flags // MAP=M, PROT=P, OPEN=O, AT=A, CLONE=C
p - pointer
s = size_t
z = ssize_t
o = off_t
a = at_fd
m = mode
g = sig
e = enum
t = struct
c = string
v = void
*/

typedef enum syscall_flags {
    NONE, OPEN, PROT, MAP, AT, CLONE
} FlagType;

typedef struct syscall_info {
    char name[21];
    char args[10];
    char ret;
} Syscall;

static const Syscall syscalls[468] = {
   [  0] = {"read", "ics", 'z'},
   [  1] = {"write", "ics", 'z'},
   [  2] = {"open", "cfOm", 'i'},
   [  3] = {"close", "i", 'i'},
   [  4] = {"stat", "cp", 'i'},
   [  5] = {"fstat", "ip", 'i'},
   [  6] = {"lstat", "cp", 'i'},
   [  7] = {"poll", "pti", 'i'},
   [  8] = {"lseek", "ioi", 'o'},
   [  9] = {"mmap", "psfPfMio", 'p'},
   [ 10] = {"mprotect", "psfP", 'i'},
   [ 11] = {"munmap", "ps", 'p'},
   [ 12] = {"brk", "p", 'i'},

   [ 16] = {"ioctl", "ii", 'i'},
   [ 17] = {"pread", "ipso", 'z'},
   [ 18] = {"pwrite", "ipso", 'z'},
   [ 19] = {"readv", "ipi", 'z'},
   [ 20] = {"writev", "ipi", 'z'},
   [ 21] = {"access", "ci", 'i'},
   [ 22] = {"pipe", "p", 'i'},
   [ 23] = {"select", "ipppp", 'i'},

   [231] = {"exit_group", "i", 'v'},

   [257] = {"openat", "acfOm", 'i'},

   [262] = {"fstatat", "ippfA", 'i'},
};

#endif