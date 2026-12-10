#ifndef SYSCALLS_H
#define SYSCALLS_H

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

typedef struct syscall_info {
    char name[23];
    char args[8];
    char ret;
} Syscall;

Syscall syscalls[468] = {
    /*  0*/ {"read", "sfps", 'z'},
    /*  1*/ {"write", "sfps", 'z'},
    /*  2*/ {"open", "pfm", 'i'},
    /*  3*/ {"close", "i", 'i'},
    /*  4*/ {"stat", "pp", 'i'},
    /*  5*/ {"fstat", "ip", 'i'},
    /*  6*/ {"lstat", "pp", 'i'},
    /*  7*/ {"poll", "pti", 'i'},
    /*  8*/ {"lseek", "ioi", 'o'},
    /*  9*/ {"mmap", "spsifio", 'p'},
    /* 10*/ {"mprotect", "spsi", 'i'},
    /* 11*/ {"munmap", "spsifio", 'p'},
    /* 12*/ {"brk", "p", 'i'},

    /* 16*/ {"ioctl", "ii", 'i'},
    /* 17*/ {"pread", "sips", 'z'},
    /* 18*/ {"pwrite", "sips", 'z'},
    /* 19*/ {"readv", "ipi", 'z'},
    /* 20*/ {"writev", "ipi", 'z'},
    /* 21*/ {"access", "pi", 'i'},
    /* 22*/ {"pipe", "p", 'i'},
    /* 23*/ {"select", "ipppp", 'i'},
};


#endif