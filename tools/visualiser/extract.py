#!/usr/bin/env python3
"""Turns the approved visualiser mockup (mockup.html) into what the app compiles in:
the picture shaders and the list of settings with their defaults.
Run from the repository root:  python3 tools/visualiser/extract.py"""
import re, pathlib
root = pathlib.Path(__file__).resolve().parents[2]
html = (root / 'tools/visualiser/mockup.html').read_text()
out = root / 'Source/UI'

names = ['VS', 'HEAD', 'INK_STEP', 'INK_SHOW', 'TRAIL', 'COPY', 'LIQ', 'SAND', 'BL_STEP', 'BL_SHOW', 'KAL', 'LOTUS', 'PIC_STEP', 'PIC_SHOW', 'TV_SRC', 'TV_SHOW', 'WK_VEL', 'WK_JAC', 'WK_PROJ', 'WK_DYE', 'WK_SHOW', 'WK_TRAIL']
src = {}
for n in ['PICLIB', 'WKLIB'] + names:
    # a shader may start with shared pieces: HEAD, then (for the picture mode) PICLIB or (for inkwell) WKLIB
    m = re.search(r'const %s=(HEAD\+)?(PICLIB\+|WKLIB\+)?`(.*?)`;' % n, html, re.S)
    assert m, n
    src[n] = m.group(3)
    if m.group(2):
        src[n] = src[m.group(2)[:-1] + '_'] + src[n]
    if n in ('PICLIB', 'WKLIB'):
        src[n + '_'] = src[n]
head = src['HEAD'].replace('#version 300 es', '#version 330 core')
lines = ['// Made by tools/visualiser/extract.py from the mockup. Do not edit by hand.', 'namespace VisShaders', '{']
for n in names:
    if n == 'HEAD':
        continue
    body = src[n]
    if n == 'VS':
        body = body.replace('#version 300 es', '#version 330 core').replace('in vec2 p;', 'layout(location=0) in vec2 p;')
    else:
        body = head + body
    assert ')GLSL"' not in body
    lines.append('static const char* const %s = R"GLSL(%s)GLSL";' % (n, body))
lines.append('}')
(out / 'VisualiserShaders.inc').write_text('\n'.join(lines) + '\n')

p = re.search(r'const P=\{(.*?)\n\};', html, re.S).group(1)
# later modes add their faders at the end (Object.assign(P,{...})), so saved automation keeps pointing at the right control
for more in re.findall(r'Object\.assign\(P,\{(.*?)\}\);', html, re.S):
    p += ',' + more
params = re.findall(r"(\w+):\[([-.\d]+),'([^']+)','(\w+)'\]", p)
# and some defaults are set again afterwards ({const D={...};for(const k in D)if(P[k])P[k][0]=D[k]})
for d in re.findall(r'\{const D=\{(.*?)\};for\(const k in D\)if\(P\[k\]\)P\[k\]\[0\]=D\[k\]\}', html):
    over = dict(re.findall(r'(\w+):([-.\d]+)', d))
    params = [(k, over.get(k, dv), lab, fmt) for k, dv, lab, fmt in params]
w = re.search(r"const S=\{.*?w:\{(.*?)\}", html, re.S).group(1)
for more in re.findall(r'Object\.assign\(S\.w,\{(.*?)\}\);', html):
    w += ',' + more
words = re.findall(r'(\w+):(\d+)', w)
lines = ['// Made by tools/visualiser/extract.py from the mockup. Do not edit by hand.',
         '// X (name, default, label, format): the faders.   Y (name, default): the word choices.',
         '#define VIS_FADERS(X) \\']
lines += ['    X (%s, %sf, "%s", %s) \\' % (k, d if '.' in d else d + '.0', lab, fmt) for k, d, lab, fmt in params]
# Forest's faders and choices come from its own mockup (tools/visualiser/forest, baked into ForestTables.inc). They go
# at the end, in the forest's own order, each name with f_ in front (the forest has a "stars" and a "hue" too).
forest = re.findall(r'^ X\((\w+), ([-.\d]+)f, "([^"]+)", "(\w+)", "(\w+)"\)', (out / 'Forest/ForestTables.inc').read_text(), re.M)
assert forest, 'forest faders'
lines += ['    X (f_%s, %sf, "%s", %s) \\' % (k, d, lab, 'hue' if k == 'hue' else 'pct') for k, d, lab, card, pic in forest]
forestWords = [('flook', 0), ('fform', 0), ('fcap', 0), ('ftree', 0), ('fwater', 0), ('fplace', 0), ('fqual', 0), ('fshape', 0),
               ('fpulse1', 0), ('fpulse2', 0), ('fpulse3', 0), ('fpulse4', 0), ('fpulse5', 0), ('fwith1', 0), ('fwith2', 3), ('fwith3', 0), ('fwith4', 4), ('fpgeo', 0), ('fleafsh', 0)]
lines += ['', '#define VIS_CHOICES(Y) \\']
lines += ['    Y (%s, %s) \\' % (k, d) for k, d in words]
lines += ['    Y (%s, %d) \\' % (k, d) for k, d in forestWords]
lines += ['']
(out / 'VisualiserParams.inc').write_text('\n'.join(lines) + '\n')
print(len(params) + len(forest), 'faders,', len(words) + len(forestWords), 'choices')

# The picture buttons (look and form of each mode): the mockup's line drawings, worked out by
# running its own drawing code, so the app shows exactly the same pictures.
import json, subprocess, tempfile
helpers = [re.search(r'^const %s=.*$' % n, html, re.M).group(0) for n in ('ring', 'hexP', 'dots', 'rrPts', 'gR')]
icon = re.search(r'const ICON=\{.*?\n\};', html, re.S).group(0)
icon += '\n' + re.search(r'\{const wav=.*?\n  w_tendrils:.*?\n', html, re.S).group(0)
order = [[['smoke', 'oil', 'neon'], ['blot', 'petals', 'rays', 'tiles']],
         [['l_lamp', 'l_glass', 'l_neon'], ['l_drift', 'l_lava', 'l_orbit', 'l_mirror']],
         [['s_grains', 's_dust', 's_bulbs'], ['s_square', 's_round', 's_ripple']],
         [['b_glow', 'b_lines', 'b_relief'], ['b_coral', 'b_cells', 'b_maze']],
         [['k_glass', 'k_jewels', 'k_neon'], ['k_wheel', 'k_tiles', 'k_facets']],
         [['z_soft', 'z_glass', 'z_neon'], ['z_petals', 'z_scales', 'z_spikes']],
         [['p_smoke', 'p_oil', 'p_neon'], ['p_pours', 'p_beats', 'p_parts', 'p_melts']],
         [['v_tube', 'v_grille', 'v_mono'], ['v_scope', 'v_glitch', 'v_synth', 'v_feedback', 'v_scan', 'v_vhs', 'v_video']],
         [['w_velvet', 'w_tank', 'w_noir', 'w_silk', 'w_ember', 'w_picture'], ['w_drops', 'w_plumes', 'w_veils', 'w_rings', 'w_tendrils']]]
js = '\n'.join(helpers) + '\n' + icon + '\nconst order=%s;\nconsole.log(JSON.stringify(order.map(m=>m.map(r=>r.map(n=>ICON[n](0,0))))));' % json.dumps(order)
with tempfile.NamedTemporaryFile('w', suffix='.js', delete=False) as f:
    f.write(js)
icons = json.loads(subprocess.run(['node', f.name], capture_output=True, text=True, check=True).stdout)
lines = ['// Made by tools/visualiser/extract.py from the mockup. Do not edit by hand.',
         '// icons[mode][0 look, 1 form][choice]: lines around (0, 0), about 34 units across.',
         'static const std::vector<std::vector<juce::Point<float>>> icons[%d][2][7] = {' % len(order)]
for mode in icons:
    lines.append('  {')
    for row in mode:
        lines.append('    {')
        for pic in row:
            lines.append('      { ' + ', '.join('{ ' + ', '.join('{ %.2ff, %.2ff }' % (x, y) for x, y in pl) + ' }' for pl in pic) + ' },')
        lines.append('    },')
    lines.append('  },')
lines.append('};')
(out / 'VisualiserIcons.inc').write_text('\n'.join(lines) + '\n')
print(sum(len(r) for m in icons for r in m), 'picture buttons')

# Inkwell's small drawings on its faders (TVG) and on its picture buttons (TVP), worked out the same way: the
# mockup's own drawing code is run with a pretend tube and lamp that write down what they were asked to draw.
# A fader's drawing changes with its value, so it is kept at 17 steps from 0 to 1.
steps = 16
glyphs = re.search(r'\{const Tq=.*?\}\}\)\}\n(?=/\* ---------- macros)', html, re.S).group(0)
pics = re.search(r'/\* the small pictures on the light, gobo, mirror and picture buttons \*/\n(Object\.assign\(TVP,\{.*?\]\]\}\);)', html, re.S).group(1)
glyphKeys = re.findall(r'^  (w\w+)\(c,x,y,v,col\)', glyphs, re.M)
picKeys = ['wtrail', 'wglow', 'wltype', 'wgobo', 'wmtype', 'wsrc', 'wpuse']
js = '\n'.join(helpers) + r'''
let T=0,rec=null;const TVG={},TVP={};
const tube=(c,p,col,o={})=>rec.push(['t',!!o.off,o.w||1,p]),bulb=(c,x,y,col,lv=1,r=4)=>rec.push(['b',x,y,lv,r]);
''' + glyphs + '\n' + pics + r'''
const out={g:{},p:{}};
for(const k of %s){out.g[k]=[];for(let i=0;i<=%d;i++){rec=[];TVG[k](null,0,0,i/%d,'#fff');out.g[k].push(rec)}}
for(const k of %s)out.p[k]=TVP[k].map(f=>f(0,0));
console.log(JSON.stringify(out));''' % (json.dumps(glyphKeys), steps, steps, json.dumps(picKeys))
with tempfile.NamedTemporaryFile('w', suffix='.js', delete=False) as f:
    f.write(js)
got = json.loads(subprocess.run(['node', f.name], capture_output=True, text=True, check=True).stdout)
# The forest's fader drawings come from its own mockup the same way (tools/visualiser/forest/glyphs.js) and join the same table
fg = json.loads(subprocess.run(['node', str(root / 'tools/visualiser/forest/glyphs.js')], capture_output=True, text=True, check=True).stdout)
inkGlyphCount = len(glyphKeys)
for k, frames in fg.items():
    glyphKeys.append('f_' + k); got['g']['f_' + k] = frames
num = lambda v: ('%.2f' % v).rstrip('0').rstrip('.') if abs(v - round(v)) > 1e-6 else str(int(round(v)))
data, index = [], []
for k in glyphKeys:
    offs = []
    for frame in got['g'][k]:
        offs.append(len(data))
        tubes = [r for r in frame if r[0] == 't']; lamps = [r for r in frame if r[0] == 'b']
        data.append(len(tubes))
        for _, off, wd, pts in tubes:
            data += [len(pts), 1 if off else 0, wd] + [c for pt in pts for c in pt]
        data.append(len(lamps))
        for _, x, y, lv, r in lamps:
            data += [x, y, lv, r]
    index.append('    { F::%s, { %s } },' % (k, ', '.join(map(str, offs))))
pdata, pindex = [], []
for k in picKeys:
    offs = []
    for pic in got['p'][k]:
        offs.append(len(pdata))
        pdata.append(len(pic))
        for line in pic:
            pdata += [len(line)] + [c for pt in line for c in pt]
    pindex.append('    { C::%s, %d, { %s } },' % (k, len(offs), ', '.join(map(str, offs))))
def rows(vals):
    s = [num(v) for v in vals]
    return ['    ' + ', '.join(s[i:i + 24]) + ',' for i in range(0, len(s), 24)]
lines = ['// Made by tools/visualiser/extract.py from the mockup. Do not edit by hand.',
         '// Inkwell\'s drawings. inkGlyphData, at each of %d steps of a fader\'s value: how many tubes, then for each its' % (steps + 1),
         '// point count, whether it is unlit, its width and its points; then how many lamps, and for each x, y, brightness, size.',
         '// inkPictureData, for each option of a choice: how many lines, then for each its point count and points. All round (0, 0).',
         'static constexpr int inkGlyphSteps = %d;' % steps,
         'struct InkGlyph { int key; int at[%d]; };' % (steps + 1),
         'struct InkPicture { int key; int count; int at[6]; };',
         'static const float inkGlyphData[] = {'] + rows(data) + ['};',
         'static const InkGlyph inkGlyphs[] = {'] + index + ['};',
         'static const float inkPictureData[] = {'] + rows(pdata) + ['};',
         'static const InkPicture inkPictures[] = {'] + pindex + ['};']
(out / 'VisualiserInkwell.inc').write_text('\n'.join(lines) + '\n')
print(inkGlyphCount, 'inkwell fader drawings,', len(fg), 'forest fader drawings,', sum(len(got['p'][k]) for k in picKeys), 'inkwell picture buttons')
