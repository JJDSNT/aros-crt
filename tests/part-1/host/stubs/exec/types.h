/* The few names of exec that owner_core.c needs, for the build machine. MIT licence. */
#ifndef EXEC_TYPES_H
#define EXEC_TYPES_H
#include <stddef.h>
#include <stdint.h>
typedef const char *CONST_STRPTR;
typedef void *APTR; typedef uintptr_t IPTR; typedef uint64_t UQUAD;
typedef uint32_t ULONG; typedef int32_t LONG; typedef uint16_t UWORD; typedef uint8_t UBYTE; typedef int BOOL;
#define TRUE 1
#define FALSE 0
#endif
