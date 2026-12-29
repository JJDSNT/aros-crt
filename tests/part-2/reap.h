/* Original project material, MIT licence. What reap.c and removed.c share */
struct Shared { struct Task *volatile remover, *volatile victim; char *volatile given; };
