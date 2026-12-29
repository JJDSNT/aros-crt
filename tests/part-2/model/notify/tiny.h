#ifndef TINY_H
#define TINY_H
typedef void *APTR; typedef int BOOL;
#define TRUE 1
#define FALSE 0
struct MinNode { struct MinNode *mln_Succ, *mln_Pred; }; struct MinList { struct MinNode *mlh_Head, *mlh_Tail, *mlh_TailPred; };
#endif
