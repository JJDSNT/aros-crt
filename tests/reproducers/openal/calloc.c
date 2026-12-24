/* A library's calloc() made of its own malloc() and memset(), as in contrib's
 * openal_library.c. GCC may turn the body into a call to calloc(). */
#include <stddef.h>
#include <string.h>
void *malloc(size_t size);
void *calloc(size_t count, size_t size)
{
    void *mem;
    if ((mem = malloc(count * size)))
        memset(mem, 0, count * size);
    return mem;
}
