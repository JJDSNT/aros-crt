#define FIRST(l)        ((struct MinNode *)(l)->mlh_Head)
#define IS_NODE(n)      ((n)->mln_Succ != NULL)
#define PART(n)         ((struct Part *)((UBYTE *)(n) - offsetof(struct Part, p_Node)))
static inline void list_New(struct MinList *l) { l->mlh_Head = (struct MinNode *)&l->mlh_Tail; l->mlh_Tail = NULL; l->mlh_TailPred = (struct MinNode *)&l->mlh_Head; }
static inline void list_AddHead(struct MinList *l, struct MinNode *n) { n->mln_Succ = l->mlh_Head; n->mln_Pred = (struct MinNode *)&l->mlh_Head; l->mlh_Head->mln_Pred = n; l->mlh_Head = n; }
static inline void list_AddTail(struct MinList *l, struct MinNode *n) { n->mln_Succ = (struct MinNode *)&l->mlh_Tail; n->mln_Pred = l->mlh_TailPred; l->mlh_TailPred->mln_Succ = n; l->mlh_TailPred = n; }
static inline void list_Remove(struct MinNode *n) { n->mln_Pred->mln_Succ = n->mln_Succ; n->mln_Succ->mln_Pred = n->mln_Pred; }
