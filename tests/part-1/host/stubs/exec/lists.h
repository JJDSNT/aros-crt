#ifndef EXEC_LISTS_H
#define EXEC_LISTS_H
#include <exec/nodes.h>
struct MinList { struct MinNode *mlh_Head, *mlh_Tail, *mlh_TailPred; };
#endif
