/* Original project material, MIT licence. P1, QA-100: does pthread_sigmask() exist? */
#define LOG "SYS:out/p1.log"
#include "note.h"
#include <errno.h>
#include <pthread.h>
#include <signal.h>
int main(void)
{
    sigset_t s, old;
    int r;
    sigemptyset(&s); sigaddset(&s, SIGUSR1); sigemptyset(&old);
    errno = 0; r = pthread_sigmask(SIG_BLOCK, &s, NULL); note(F("block %p errno %p\n"), r, errno);
    errno = 0; r = pthread_sigmask(SIG_BLOCK, NULL, &old); note(F("ask %p errno %p blocked %p\n"), r, errno, sigismember(&old, SIGUSR1));
    return 0;
}
