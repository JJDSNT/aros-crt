/* z1.library used by a program and by a thread of it: a file written and read back; one that the program opened is
 * read by the library, through the library's posixc. MIT licence. */
#include <pthread.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <zlib.h>
static int bad; static void check(const char *t, int ok) { printf("%s %s\n", ok ? "ok" : "NOT", t); fflush(stdout); bad += !ok; }
static int round_trip(const char *name)
{
    char b[4096], r[4096]; int i, ok = 1; gzFile f = gzopen(name, "wb"); if (!f) return 0;
    for (i = 0; i < 4096; i++) b[i] = i * 7 / 3;
    for (i = 0; i < 16; i++) ok &= gzwrite(f, b, 4096) == 4096;
    ok &= gzclose(f) == Z_OK; if (!(f = gzopen(name, "rb"))) return 0;
    for (i = 0; i < 16; i++) ok &= gzread(f, r, 4096) == 4096 && !memcmp(b, r, 4096);
    return ok & (gzclose(f) == Z_OK);
}
static void *work(void *a) { return (void *)(long)round_trip("SYS:out/t.gz"); }
int main(void)
{
    pthread_t t; void *r = NULL; int d; gzFile f; char b[16];
    check("Z1 written and read back", round_trip("SYS:out/m.gz"));
    pthread_create(&t, NULL, work, NULL); pthread_join(t, &r); check("Z2 the same in a thread", r != NULL);
    d = open("SYS:out/m.gz", O_RDONLY); f = d >= 0 ? gzdopen(d, "rb") : NULL;
    check("Z3 a descriptor of the program is read by the library", f && gzread(f, b, 16) == 16 && b[3] == 7); if (f) gzclose(f);
    return bad ? 10 : 0;
}
