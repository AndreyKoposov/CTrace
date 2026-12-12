#ifndef MEM_READER_H
#define MEM_READER_H

#include <stdlib.h>


ssize_t mem_read(int pid, void* remote_addr, char* buffer, size_t len);


#endif