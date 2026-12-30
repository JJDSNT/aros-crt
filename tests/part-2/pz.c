/* Original project material, MIT licence. A client of png.library and z1.library as they are used. docs/shared-opening-client-state.md
 * usage: pz round [SEED] | half | leave | time SECONDS | twotimes | gz FILE | gzleave FILE | gzagain FILE | umask FILE | own FILE */
#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/stat.h>
#include <png.h>
#include <zlib.h>
#include <proto/exec.h>
#include <proto/dos.h>
#define W 200
#define H 100
struct buf { unsigned char *p; size_t len, at, room; };
static void put(png_structp s, png_bytep d, size_t n) { struct buf *b = png_get_io_ptr(s); if (b->len + n > b->room) png_error(s, "full"); memcpy(b->p + b->len, d, n); b->len += n; }
static void flush(png_structp s) { }
static void get(png_structp s, png_bytep d, size_t n) { struct buf *b = png_get_io_ptr(s); if (b->at + n > b->len) png_error(s, "short"); memcpy(d, b->p + b->at, n); b->at += n; }
static void quiet(png_structp s, png_const_charp m) { longjmp(png_jmpbuf(s), 1); }
static void warn(png_structp s, png_const_charp m) { }
static unsigned char dot(int seed, int x, int y) { return (unsigned char)(x * 7 + y * 13 + seed * (x ^ y)); }
static unsigned char row[W];
static int make(struct buf *b, int seed)
{
    png_structp s = png_create_write_struct(PNG_LIBPNG_VER_STRING, NULL, quiet, warn); png_infop i = png_create_info_struct(s); int x, y;
    b->p = malloc(b->room = 100000); b->len = b->at = 0;
    if (setjmp(png_jmpbuf(s))) return 1;
    png_set_write_fn(s, b, put, flush); png_set_IHDR(s, i, W, H, 8, PNG_COLOR_TYPE_GRAY, 0, 0, 0); png_write_info(s, i);
    for (y = 0; y < H; y++) { for (x = 0; x < W; x++) row[x] = dot(seed, x, y); png_write_row(s, row); }
    png_write_end(s, i); png_destroy_write_struct(&s, &i); return 0;
}
/* 0 right, 1 refused, 2 wrong. between: a command to run after half of it. leave: give nothing back */
static int check(struct buf *b, int seed, const char *between, int leave)
{
    png_structp s = png_create_read_struct(PNG_LIBPNG_VER_STRING, NULL, quiet, warn); png_infop i = png_create_info_struct(s); volatile int bad = 0; int x, y;
    b->at = 0; if (setjmp(png_jmpbuf(s))) { png_destroy_read_struct(&s, &i, NULL); return 1; }
    png_set_read_fn(s, b, get); png_read_info(s, i); if (png_get_image_width(s, i) != W) bad = 2;
    for (y = 0; y < H; y++) { if (y == H / 2) { if (leave) return bad; if (between) { fflush(stdout); SystemTagList(between, NULL); } }
        png_read_row(s, row, NULL); for (x = 0; x < W; x++) if (row[x] != dot(seed, x, y)) bad = 2; }
    png_read_end(s, NULL); png_destroy_read_struct(&s, &i, NULL); return bad;
}
int main(int argc, char **argv)
{
    const char *c = argv[1], *f = argc > 2 ? argv[2] : "T:pz.gz"; struct buf b; int k; char t[64]; gzFile g;
    if (!strcmp(c, "round")) { k = argc > 2 ? atoi(f) : 1; printf("written %d", make(&b, k)); printf(" read %d", check(&b, k, 0, 0)); b.p[b.len / 2] ^= 0x55; printf(" damaged %d (0 0 1 is right)\n", check(&b, k, 0, 0)); free(b.p); }
    else if (!strcmp(c, "half")) { make(&b, 3); k = check(&b, 3, "C:pz round 9", 0); printf("the interrupted one: %d (0 is right)\n", k); }
    else if (!strcmp(c, "leave")) { make(&b, 3); check(&b, 3, 0, 1); }
    else if (!strcmp(c, "time")) {
        int me = atoi(f), sec = 6; time_t at = me ? 1000000000 : 86400 * 200, end; png_time a, z; long n = 0, wrong = 0; end = time(NULL) + sec;
        png_convert_from_time_t(&a, at); if (a.year != (me ? 2001 : 1970)) { puts("the first is wrong"); return 5; }
        do { for (k = 0; k < 2000; k++, n++) { png_convert_from_time_t(&z, at); wrong += z.year != a.year || z.month != a.month || z.day != a.day || z.hour != a.hour || z.minute != a.minute || z.second != a.second; } } while (time(NULL) < end);
        printf("program %d: %ld of %ld times wrong\n", me, wrong, n); }
    else if (!strcmp(c, "twotimes")) { BPTR in = Open("NIL:", MODE_OLDFILE), out = Open("SYS:out/time1.txt", MODE_NEWFILE); struct TagItem a[] = { { SYS_Asynch, TRUE }, { SYS_Input, (IPTR)in }, { SYS_Output, (IPTR)out }, { TAG_DONE } };
        SystemTagList("C:pz time 1", a); SystemTagList("C:pz time 0", NULL); Delay(100); }
    else if (!strcmp(c, "gz")) { g = gzopen(f, "wb"); gzputs(g, "packed text\n"); printf("closed %d", gzclose(g)); memset(t, 0, 64); g = gzopen(f, "rb"); k = gzread(g, t, 63); gzclose(g); printf(" read %d %s", k, t); }
    else if (!strcmp(c, "gzleave")) { g = gzopen(f, "wb"); printf("opened %d\n", g != NULL); gzputs(g, "left open\n"); }
    else if (!strcmp(c, "gzagain")) { errno = 0; k = open(f, O_CREAT | O_TRUNC | O_WRONLY, 0666); printf("a new file in its place: %s, errno %d\n", k < 0 ? "REFUSED" : "made", errno); if (k >= 0) close(k); }
    else if (!strcmp(c, "umask")) { struct stat st; umask(077); g = gzopen(f, "wb"); gzclose(g); stat(f, &st); printf("umask 077, z1's file has mode %o\n", (unsigned)st.st_mode & 0777); }
    else if (!strcmp(c, "own")) { int fd = open(f, O_CREAT | O_TRUNC | O_RDWR, 0666); g = gzdopen(dup(fd), "wb"); k = g ? gzputs(g, "through a number\n") : -9; if (g) k = gzclose(g) ? -k : k; printf("z1 took %d, the file has %ld bytes\n", k, (long)lseek(fd, 0, SEEK_END)); close(fd); }
    return 0;
}
