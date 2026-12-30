# Edits the generated start code of a library that has a base for each client. MIT licence.   usage: form.py FILE_start.c own|shared
#   own       what is opened for a copy is opened in the library's name, with the declaration that lddemon makes at loading
#   shared    the root base opens, also with norootrellibs; a copy opens and closes nothing, it has the root's by being a copy. docs/one-crt-for-a-module.md
import sys
p, form = sys.argv[1:3]; t = open(p).read()
def once(a, b):
    global t
    assert t.count(a) == 1, (a, t.count(a)); t = t.replace(a, b)
CLOSE = '    set_close_rellibraries(LIBBASE);\n    __aros_setoffsettable((char *)dupbase->oldbase);'
OPEN = 'if (!(set_open_rellibraries(newlib)'
if form == 'shared':
    if t.count('    SETNAME(LIBS),\n    NULL,\n    SETNAME(INIT),'): once('    SETNAME(LIBS),\n    NULL,\n    SETNAME(INIT),', '    SETNAME(LIBS),\n    SETNAME(RELLIBS),\n    SETNAME(INIT),')
    once(OPEN + '\n              && set_call_libfuncs', 'if (!(set_call_libfuncs')
    once(CLOSE, '    __aros_setoffsettable((char *)dupbase->oldbase);')
else:
    own = '''
#include <resources/task.h>
/* In the library's own name, as lddemon does while it loads it */
static int own_rellibs(LIBBASETYPEPTR root, APTR base, int open)
{
    struct TaskWords saved; int ok = 1; IPTR former = CurrentTaskRun();
    KeepTaskWords(&saved); BeginTaskRun(TASKRES_MODULERUN(GM_SEGLIST_FIELD(root)));
    if (open) ok = set_open_rellibraries(base); else set_close_rellibraries(base);
    BeginTaskRun(former); PutBackTaskWords(&saved); return ok;
}
'''
    k = 'AROS_LH1 (LIBBASETYPEPTR, GM_UNIQUENAME(OpenLib),'
    once(k, own + k); once(OPEN, 'if (!(own_rellibs(LIBBASE, newlib, 1)')
    once(CLOSE, '    own_rellibs(rootbase, LIBBASE, 0);\n    __aros_setoffsettable((char *)dupbase->oldbase);')
open(p, 'w').write(t)
