#!/usr/bin/env python3
"""bin2inc.py IN.bin TYPE OUT.inc : write a table extracted by tools/prop/extract.py as a C initializer list
(the values only, comma-separated, 16 per line) for `#include` inside the array's braces.
TYPE: i8 (signed char), u8 (BYTE), u32 (DWORD)."""
import struct, sys
if len(sys.argv) != 4:
    raise SystemExit(__doc__)
src, typ, out = sys.argv[1:]
fmt, width = {'i8': ('b', 1), 'u8': ('B', 1), 'u32': ('I', 4)}[typ]
d = open(src, 'rb').read()
v = struct.unpack('<%d%s' % (len(d) // width, fmt), d)
with open(out, 'w') as f:
    for i in range(0, len(v), 16):
        f.write('\t' + ', '.join(str(x) for x in v[i:i + 16]) + ',\n')
