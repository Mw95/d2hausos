#!/usr/bin/env python3
"""arextract.py LIB SYMBOL OUT.obj : write the archive member of LIB that defines SYMBOL (first linker member) to
OUT.obj."""
import struct, sys
lib, sym, out = sys.argv[1], sys.argv[2].encode(), sys.argv[3]
d = open(lib, 'rb').read()
assert d[:8] == b'!<arch>\n'
size = int(d[8 + 48:8 + 58]); body = d[68:68 + size]
n = struct.unpack('>I', body[:4])[0]
offs = struct.unpack('>%dI' % n, body[4:4 + 4 * n]); names = body[4 + 4 * n:].split(b'\0')[:n]
off = offs[names.index(sym)]
sz = int(d[off + 48:off + 58])
open(out, 'wb').write(d[off + 60:off + 60 + sz])
