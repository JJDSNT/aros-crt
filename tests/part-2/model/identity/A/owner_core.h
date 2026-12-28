/* A: the account is ONE ear of a life, with a list and a lock of its own */
struct TaskOwner; struct OwnerClient;
#include "core_head.h"
#ifndef OWNER_A
#define OWNER_A
struct Account { struct Ear ac_Ear; struct MinList ac_Clients, ac_Ended; UBYTE ac_Closed; };
struct TaskOwner { struct Life to_Life; struct Account to_Account; UBYTE to_Kind; };
#endif
