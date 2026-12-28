/* C: the account knows only what life.h shows to a client (LIFE_CLIENT). Its own lock, and a list of its own in each owner. Each thing with users is an ear, as in B */
struct TaskOwner; struct OwnerClient; struct Task; struct OwnerPlace;
#include "core_head.h"
#ifndef OWNER_C
#define OWNER_C
struct TaskOwner { struct Life to_Life; UBYTE to_Kind; struct MinList to_Entered; };
#endif
