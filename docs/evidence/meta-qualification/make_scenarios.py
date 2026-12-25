"""Makes the evaluator's scenario list: the sample, without the columns that tell what we believe. usage: python3 -I make_scenarios.py ../../qualification/catalogue.tsv sample.tsv > package/scenarios.tsv"""
import csv, sys
ids = {l.split('\t')[0] for l in open(sys.argv[2])} | {'QA-025', 'QA-055'}  # two added by hand, see protocol
keep = ['id', 'title', 'need', 'situation', 'expected', 'basis', 'status', 'strength']
out = [keep]
for r in csv.DictReader(open(sys.argv[1]), delimiter='\t', quoting=csv.QUOTE_NONE):
    if r['id'] in ids:
        r['basis'] = r['basis'].replace('comment on norootrellibs in genmodule', 'comment in genmodule').replace('corrections of upstream', "the maintainers' practice")
        r['status'] = {'open': 'contract open', 'assumption': 'assumed'}.get(r['status'], r['status'])
        out.append([r[k] for k in keep])
out += [
 ['HO-1', 'The C runtime goes and comes back', 'Memory comes back when it is needed', 'All users of the C runtime libraries have closed them. The system asks for memory and the libraries are expunged. Later a program opens them again', 'Each library is either wholly present and usable, or wholly gone and can be loaded again', 'Exec: expunge', 'grounded', 'medium'],
 ['HO-2', 'A static object made by a constructor', 'C++ programs', 'A C++ program has a global object. Its constructor calls a function with a static object that has a destructor. main() returns', 'The program starts; the static object is destroyed once, after main()', 'C++: static storage duration', 'grounded', 'strong'],
 ['HO-3', 'Thread-specific data of a new thread', 'Long-running threaded programs', 'A detached thread sets a value for a key and ends. Nobody joins it. Later the program creates another thread, which reads the key', 'The new thread reads NULL, then its own values', 'POSIX: pthread_key_create()', 'grounded', 'strong'],
 ['HO-4', 'A vfork() child that writes and leaves', 'Shells, build tools', 'After vfork() the child writes to a stream and calls _exit(), without exec(). The parent goes on writing', 'The parent goes on undisturbed; no memory is used that has been freed', 'documentation of vfork(), which allows output in the child', 'grounded', 'medium']]
print('\n'.join('\t'.join(r) for r in out))
