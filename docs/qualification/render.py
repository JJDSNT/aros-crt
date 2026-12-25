#!/usr/bin/env python3
"""Check catalogue.tsv and trace.tsv, and write catalogue.md from them.

catalogue.tsv is the source; edit it, not the Markdown. This tool runs no test.
"""
import collections, os, re, sys

os.chdir(os.path.dirname(os.path.abspath(__file__)))

ROLE = {'fault': 'known or predicted fault must be gone', 'keep': 'legitimate behaviour must stay',
        'workaround': 'consumer works without its workaround', 'bound': 'outside the contract; must not harm others',
        'decide': 'need is real, expectation is not settled'}
STATUS = {'text': 'given by a text', 'derived': 'derived from our conditions; needs the owner\'s approval',
          'baseline': 'present behaviour is the measure', 'open': 'not determined'}
LEVEL = {'test': 'an upstream test checks it', 'part': 'a test checks part of it',
         'internal': 'a test checks it by internals', 'probe': 'only our experiments', 'none': 'nothing'}
EVID = {'exp': 'experiment', 'src': 'source read', 'text': 'upstream\'s correction or a text',
        'issue': 'upstream report', 'inf': 'inference'}


def table(name):
    rows = [l.rstrip('\n').split('\t') for l in open(name, encoding='utf-8')]
    for n, r in enumerate(rows, 1):
        if len(r) != len(rows[0]):
            sys.exit('%s:%d: %d fields, expected %d' % (name, n, len(r), len(rows[0])))
    return [dict(zip(rows[0], r)) for r in rows[1:]]


def main():
    cat, trace = table('catalogue.tsv'), table('trace.tsv')
    text = open('questions.md', encoding='utf-8').read()
    asked = set(re.findall(r'^\| \*\*(AQ-\d\d)\*\*', text, re.M))
    ids, bad, used = [r['id'] for r in cat], [], set()
    if len(set(ids)) != len(ids):
        bad.append('an id is used twice')
    for r in cat:
        q = r['questions'].split()
        used |= set(q)
        for key, known in (('role', ROLE), ('status', STATUS), ('level', LEVEL), ('evidence', EVID)):
            if r[key] not in known:
                bad.append('%s: unknown %s %r' % (r['id'], key, r[key]))
        if set(q) - asked:
            bad.append('%s: unknown question' % r['id'])
        if r['status'] == 'open' and not q:
            bad.append('%s: open, but names no question' % r['id'])
    if asked - used:
        bad.append('questions without a scenario: %s' % sorted(asked - used))
    seen = set()
    for t in trace:
        s = t['scenarios'].split()
        seen |= set(s)
        if set(s) - set(ids):
            bad.append('%s: unknown scenario' % t['item'])
        if not s and not t['reason']:
            bad.append('%s: neither scenario nor reason' % t['item'])
    if set(ids) - seen:
        bad.append('scenarios without a source: %s' % sorted(set(ids) - seen))
    if bad:
        sys.exit('\n'.join(bad))

    o = ['# Catalogue of qualification scenarios', '',
         '> Written by `render.py` from [catalogue.tsv](catalogue.tsv). Do not edit. '
         'Purpose, rules and findings: [architectural qualification](../qualification-suite.md). '
         'Questions: [AQ](questions.md).', '',
         'Numbers carry no meaning, tags are open, and a scenario may have several. '
         'Nothing here has been run as qualification.', '', '## Counts', '']
    for key, known in (('role', ROLE), ('status', STATUS), ('level', LEVEL)):
        c = collections.Counter(r[key] for r in cat)
        o += ['| %s | Meaning | Scenarios |' % {'role': 'Role', 'status': 'Expectation', 'level': 'Coverage'}[key],
              '| --- | --- | --- |']
        o += ['| `%s` | %s | %d |' % (k, v, c[k]) for k, v in known.items()] + ['']
    o += ['Role against coverage:', '', '| | ' + ' | '.join('`%s`' % l for l in LEVEL) + ' |', '| --- ' * (len(LEVEL) + 1) + '|']
    for k in ROLE:
        o.append('| `%s` | ' % k + ' | '.join(str(sum(r['role'] == k and r['level'] == l for r in cat)) for l in LEVEL) + ' |')
    tags = collections.defaultdict(list)
    for r in cat:
        for t in r['tags'].split(','):
            tags[t].append('[%s](#%s)' % (r['id'][3:], r['id'].lower()))
    o += ['', '## By tag', '', '| Tag | Scenarios |', '| --- | --- |']
    o += ['| `%s` | %s |' % (t, ' '.join(tags[t])) for t in sorted(tags)]
    o += ['', '## Scenarios', '']
    for r in cat:
        o += ['### %s' % r['id'], '', '**%s**' % r['title'], '', '| | |', '| --- | --- |',
              '| Role, tags | `%s`; %s |' % (r['role'], ', '.join(r['tags'].split(','))),
              '| Origin | %s (%s) |' % (r['origin'], EVID[r['evidence']]),
              '| Need | %s |' % r['need'],
              '| Conditions | %s |' % (r['conditions'].replace(',', ', ') if r['conditions'] != '-' else 'none; rule of the project'),
              '| Situation | %s |' % r['situation'],
              '| Expected | %s |' % r['expected'],
              '| Basis | `%s`: %s |' % (r['status'], r['basis']),
              '| Open | %s |' % (r['questions'].replace(' ', ', ') or '-'),
              '| Coverage | `%s`%s |' % (r['level'], ': ' + r['coverage'] if r['coverage'] else ''), '']
    open('catalogue.md', 'w', encoding='utf-8').write('\n'.join(o).rstrip() + '\n')
    print(len(cat), 'scenarios,', len(asked), 'questions,', len(trace), 'traced items')


main()
