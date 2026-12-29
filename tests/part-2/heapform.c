/* Original project material, MIT licence. For the slice only: heapform b - from now on the child of vfork() uses the program's heap; heapform a - its own */
#include <exec/semaphores.h>
#include <proto/exec.h>
#include <string.h>
int main(int c, char **v)
{
    static const char name[] = "crt.slice.heap-b"; struct SignalSemaphore *s; int b = c > 1 && *v[1] == 'b';
    Forbid(); s = FindSemaphore(name); Permit();
    if (b && !s) { struct { struct SignalSemaphore s; char n[20]; } *m = AllocMem(sizeof(*m), MEMF_PUBLIC | MEMF_CLEAR); strcpy(m->n, name); m->s.ss_Link.ln_Name = m->n; AddSemaphore(&m->s); }
    if (!b && s) RemSemaphore(s);
    return 0;
}
