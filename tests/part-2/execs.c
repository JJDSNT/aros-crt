/* Original project material, MIT licence. usage: execs PROGRAM ARG    execl(): posixc.library runs the program with RunCommand() in our task, and unloads it itself */
#include <stdio.h>
#include <unistd.h>
int main(int argc, char **argv) { if (argc < 3) return 5; execl(argv[1], argv[1], argv[2], (char *)NULL); perror("execl"); return 20; }
