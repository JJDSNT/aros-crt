/* Original project material, MIT licence. A MODEL, no code for AROS and no decision for it: identity, participation and news of ends, WITHOUT any account of resources.
 *   life  something that begins, ends once, and is held until nobody uses it: a run of a program, a loaded library, a participation
 *   part  a participation: this task, within this life. It has a life of its own; a task has a stack of them
 *   ear   somebody who wants to hear of an end. He brings the room for it; nothing here allocates, frees or fails for want of memory
 * Two moments: LM_ENDS (it ends; everything is still there) and LM_GONE (nobody uses it any more). Nothing here knows of memory, libraries, files, keys or users. */
#ifndef LIFE_H
#define LIFE_H
#include <exec/lists.h>
#include <exec/nodes.h>
struct OwnerPlace; struct Life; struct Ear;
typedef void (*EarFunc)(struct Ear *, ULONG moment, ULONG how);
struct Ear { struct MinNode e_Node; struct Life *e_Life; EarFunc e_Function; ULONG *e_Code; UBYTE e_Flags, e_State; };  /* e_Code: not 0 while e_Function may be called */
#define EF_ONCE   1       /* LM_ENDS only; not touched after that call */
#define EF_LAST   2       /* told after the others */
#define EF_RESUME 4       /* if the task that tells it is removed in the call, it is told again: must bear that, also twice at a time */
#define ES_OUT 0
#define ES_WAITS 1
#define ES_IN 2
#define ES_TOLD 3
#ifdef LIFE_CLIENT                                      /* what a client of this layer may know: that is all form C is compiled with */
struct Life { UQUAD lf_Private1; ULONG lf_Private2; UBYTE lf_Private3[2]; struct MinList lf_Private4[2]; void (*lf_Room)(struct OwnerPlace *, struct Life *); };
#else
struct Life { UQUAD lf_Number; ULONG lf_Holds; UBYTE lf_State, lf_Loose; struct MinList lf_Waits, lf_Told; void (*lf_Room)(struct OwnerPlace *, struct Life *); };
#endif
/* lf_Loose: nobody is responsible, the last hold is the end. lf_Room: gives the room back; the last call for this life */
#define LS_OPEN 0
#define LS_ENDING 1
#ifdef LIFE_CLIENT
struct Part { struct Life p_Life; struct Life *p_In; APTR p_Private1; struct MinNode p_Private2; APTR p_Private3; ULONG p_Private4; UBYTE p_Private5; };
#else
struct Part { struct Life p_Life; struct Life *p_In; struct Part *p_Below; struct MinNode p_Node; struct Task *p_Task; ULONG p_TaskID; UBYTE p_Responsible; };
#endif
#define LM_ENDS 1
#define LM_GONE 2
#define LM_LOST 3      /* the last hold went and nobody had brought the end: this ear will hear nothing any more. Found by form C: who keeps an index of his own has to be told */
#define HOW_OWN 0
#define HOW_FOREIGN 1
void life_Begin(struct OwnerPlace *, struct Life *, BOOL loose);
void life_Hold(struct OwnerPlace *, struct Life *);
void life_Drop(struct OwnerPlace *, struct Life *);
void life_End(struct OwnerPlace *, struct Life *, ULONG how);
BOOL life_Listen(struct OwnerPlace *, struct Life *, struct Ear *);
BOOL life_Deaf(struct OwnerPlace *, struct Ear *);      /* TRUE: it will not be told, the room is yours */
BOOL life_DeafLocked(struct Ear *);                     /* for who has the lock already */
BOOL part_Begin(struct OwnerPlace *, struct Task *, struct Part *, struct Life *in, BOOL join);    /* FALSE: that life is ending, or is loose */
struct Life *part_Leave(struct OwnerPlace *, struct Task *, struct Part *, BOOL keep);  /* keep: do not end the life, return it with this hold; NULL if nobody holds or hears it, so that nobody knows it */
void part_TaskGone(struct OwnerPlace *, struct Task *, ULONG id);
#endif
