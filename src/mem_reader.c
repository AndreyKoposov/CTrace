#define _GNU_SOURCE

#include <sys/uio.h>
#include <string.h>

#include "mem_reader.h"


ssize_t mem_read(int pid, void* remote_addr, char* buffer, size_t len) {
    struct iovec local = {0};
    local.iov_base = buffer;
    local.iov_len = len;

    struct iovec remote = {0};
    remote.iov_base = remote_addr;
    remote.iov_len = len;

    struct iovec localv[1] = {local};
    struct iovec remotev[1] = {remote};

    return process_vm_readv(pid, localv, 1, remotev, 1, 0);
}