#!/usr/bin/python3 -W default

import json
import sys
import re
import signal
from collections import namedtuple

signal.signal(signal.SIGPIPE, signal.SIG_DFL)

Field = namedtuple('field', ('width', 'short', 'long'))

FIELDS = (
    Field( 3, 'f', 'flag'),
    Field( 2, '2', 'alpha_2'),
    Field( 3, '3', 'alpha_3'),
    Field( 3, 'u', 'numeric'),
    Field(20, 'n', 'name'),
    Field(32, 'o', 'official_name'),
)

def parse_args():
    import argparse
    p = argparse.ArgumentParser()
    longs = [field.long for field in FIELDS]
    p.add_argument('--source', default='/usr/share/iso-codes/json/iso_3166-1.json')
    p.add_argument('--show-fields', default=[], action='append', choices=longs)
    p.add_argument('--dump-fields', default=[], action='append', choices=longs)
    p.add_argument('-F', '--fontspec', default='monospace,Noto Color Emoji')
    p.add_argument('-l', '--lines', type=int, default=24)
    p.add_argument('-w', '--width', type=int, default=None)
    p.add_argument('-a', '--all', action='store_const', const=longs, dest='show_fields')
    for w, short, long in FIELDS:
        lopt = long.replace('_', '-')
        p.add_argument(f'--{lopt}', f'--show-{lopt}', action='append_const', const=long, dest='show_fields')
        p.add_argument(f'-{short}', f'--dump-{lopt}', action='append_const', const=long, dest='dump_fields')
    G = p.add_mutually_exclusive_group()
    G.add_argument('-m', '--menu', action='store_true')
    G.add_argument('rexs', nargs='*')
    x = p.parse_args()
    if not x.menu and not x.rexs:
        x.rexs = ['.']
    if not x.show_fields:
        x.show_fields = ['alpha_3', 'flag', 'name']
    if x.rexs:
        x.rexs = tuple(re.compile(rex, re.IGNORECASE) for rex in x.rexs)
    elif not x.width:
        x.width = len(x.show_fields) + sum(f.width for f in FIELDS if f.long in x.show_fields)
    if not x.dump_fields:
        x.dump_fields = x.show_fields
    return x
args = parse_args()

with open(args.source, 'rb') as fp:
    iso = json.load(fp)['3166-1']

def tsv(entry, fields):
    return '\t'.join([entry.get(field, '') for field in fields])

if args.rexs:
    ret = 1
    def match(entry, rex):
        for field in args.show_fields:
            if rex.search(entry.get(field, '')):
                return True
    for rex in args.rexs:
        for entry in iso:
            if match(entry, rex):
                print(tsv(entry, args.dump_fields))
                ret = 0
    sys.exit(ret)
else:
    cmd = ('fuzzel',
        f'--dmenu',
        f'--index',
        f'--tabs=1',
        f'--font={args.fontspec}',
        f'--width={args.width}',
        f'--lines={args.lines}',
    )
    import subprocess as sp
    menu = ''.join(tsv(e, args.show_fields) + '\n' for e in iso)
    exe = sp.run(cmd, input=menu, stdout=sp.PIPE, encoding='utf8')
    if exe.returncode:
        sys.exit(exe.returncode)
    out = tsv(iso[int(exe.stdout)], args.dump_fields)
    print(out)
    exe = sp.run(('wl-copy', '--type', 'text/plain;charset=utf-8'),
                 input=out, encoding='utf8')
    sys.exit(exe.returncode)
