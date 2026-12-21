#!/usr/bin/env python3
# objpatch.py RECIPE [OBJ]: applies a checked byte recipe (lib/*.objpatch) to one compiled object, in place;
# stops with exit 1 if the object is not the one the recipe was made from, or a byte or the result does not check.
import sys, os, struct, hashlib


def die(msg):
    sys.stderr.write('objpatch.py: %s: %s\n' % (RECIPE, msg)); sys.exit(1)


def masked(b):
    return hashlib.sha256(b[:4] + b'\0\0\0\0' + b[8:]).hexdigest()


def coff(b):
    _, nsec, _, symoff, nsym, opt, _ = struct.unpack_from('<HHIIIHH', b, 0)
    secs = [struct.unpack_from('<8sIIIIIIHHI', b, 20 + opt + 40 * i) for i in range(nsec)]
    strtab = symoff + 18 * nsym; syms = []; k = 0
    while k < nsym:
        o = symoff + 18 * k; n = b[o:o + 8]
        if n[:4] == b'\0\0\0\0':
            so = strtab + struct.unpack_from('<I', n, 4)[0]; n = b[so:b.index(b'\0', so)]
        val, sec, typ, sc, naux = struct.unpack_from('<IhHBB', b, o + 8)
        syms.append((o, n.rstrip(b'\0').decode('latin1'), val, sec, sc, naux)); k += 1 + naux
    return secs, syms


RECIPE = sys.argv[1]
base = os.path.dirname(os.path.abspath(RECIPE))
rec = {}; patches = []
for ln in open(RECIPE).read().splitlines():
    t = ln.split()
    if not t or t[0].startswith('#'): continue
    if t[0] == 'patch': patches.append((int(t[1], 16), bytes.fromhex(t[2]), bytes.fromhex(t[3])))
    else: rec[t[0]] = t[1]
for k in ('object', 'function', 'section', 'in', 'out'):
    if k not in rec: die('no `%s` line' % k)
obj = sys.argv[2] if len(sys.argv) > 2 else os.path.join(os.path.dirname(base), rec['object'])
b = bytearray(open(obj, 'rb').read())
if masked(b) == rec['out']: die('%s is already patched (stale object? build.sh compiles it first)' % obj)
if masked(b) != rec['in']: die('%s is not the object this recipe was made from (sha256 %s, recipe wants %s): the source or the toolchain changed; re-measure' % (obj, masked(b), rec['in']))
secs, syms = coff(b); N = int(rec['section'])
if not 1 <= N <= len(secs): die('section %d out of range' % N)
fs = [s for s in syms if s[1] == rec['function']]
if len(fs) != 1 or fs[0][3] != N or fs[0][2] != 0: die('%s is not at offset 0 of section %d' % (rec['function'], N))
_, _, _, rsz, rptr, relptr, _, nrel, _, _ = secs[N - 1]
ok = [(rptr, rptr + rsz), (relptr, relptr + 10 * nrel)]
for o, n, val, sec, sc, naux in syms:
    if sec == N: ok.append((o, o + 18 * (1 + naux)))
    if sc == 3 and naux and val == 0 and sec > 0 and n == secs[sec - 1][0].rstrip(b'\0').decode('latin1'):
        ln_, nr_, nl_, ck_, num, sel = struct.unpack_from('<IHHIHB', b, o + 18)
        if sel == 5 and num == N: ok.append((secs[sec - 1][4], secs[sec - 1][4] + secs[sec - 1][3]))
for off, bef, aft in patches:
    if len(bef) != len(aft): die('patch %#x: before / after lengths differ' % off)
    if not any(a <= off and off + len(bef) <= e for a, e in ok): die('patch %#x is outside %s' % (off, rec['function']))
    if bytes(b[off:off + len(bef)]) != bef: die('patch %#x: bytes %s, recipe expects %s' % (off, b[off:off + len(bef)].hex(), bef.hex()))
    b[off:off + len(bef)] = aft
if masked(b) != rec['out']: die('result is not the forced object (sha256 %s)' % masked(b))
tmp = obj + '.objpatch'; open(tmp, 'wb').write(b); os.replace(tmp, obj)
print('objpatch.py: %s: %s patched (%d runs, %d bytes)' % (obj, rec['function'], len(patches), sum(len(p[1]) for p in patches)))
