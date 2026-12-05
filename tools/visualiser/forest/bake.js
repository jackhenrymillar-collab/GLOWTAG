// Bakes every fixed shape of the forest (mushrooms, trees, plants, cabins ...) into one binary file the app
// reads at start-up, by running the mockup's own shape code (05_mesh.js) under node. Run: node bake.js <out file>
const fs = require('fs'), path = require('path'), zlib = require('zlib');
const rd = f => fs.readFileSync(path.join(__dirname, f), 'utf8');
let mesh05 = rd('05_mesh.js');
const swap = (a, b) => { if (!mesh05.includes(a)) throw new Error('not found: ' + a); mesh05 = mesh05.replace(a, b); };
// keep what the chunk code asks a tree for: its trunk line and the flare of its foot
swap('const flare=(amt,nl,ph)=>(y,an)=>1+amt*Math.exp(-Math.max(0,y+.2)*1.9)*(.35+.9*Math.pow(.5+.5*Math.cos(an*nl+ph+Math.sin(an*2)*.7),2));',
     'const flare=(amt,nl,ph)=>Object.assign((y,an)=>1+amt*Math.exp(-Math.max(0,y+.2)*1.9)*(.35+.9*Math.pow(.5+.5*Math.cos(an*nl+ph+Math.sin(an*2)*.7),2)),{P:[amt,nl,ph]});');
swap('const m=mb.build();m.H=H;m.trunk=', 'const m=mb.build();m.H=H;m.TP=TP;m.FL=FL.P;m.trunk=');
swap('const m=mb.build();m.len=len;m.pt=', 'const m=mb.build();m.len=len;m.TP=pts;m.pt=');
const gl = new Proxy({}, { get: () => () => ({}) });
const mesh = (v, i) => ({ v: v instanceof Float32Array ? v : new Float32Array(v), i });
const src = rd('01_math.js') + '\n' + rd('02_world.js') + '\n' + mesh05 + '\n' + rd('06_chunks.js') + '\nmakeMeshes();return {MESH,TYPES};';
const { MESH, TYPES } = new Function('gl', 'mesh', 'setInst', src)(gl, mesh, () => {});
const parts = [], u32 = n => { const b = Buffer.alloc(4); b.writeUInt32LE(n >>> 0); return b; }, f32 = a => Buffer.from(new Float32Array(a).buffer);
const names = TYPES.filter(n => MESH[n]);
for (const n of Object.keys(MESH)) if (!names.includes(n)) names.push(n);
parts.push(Buffer.from('FMSH'), u32(names.length));
let verts = 0, tris = 0;
for (const n of names) {
  const m = MESH[n], nv = m.v.length / 12, wide = nv > 65535;
  const tp = m.TP ? m.TP.flatMap(q => [q.p[0], q.p[1], q.p[2], q.r]) : [];
  parts.push(u32(n.length), Buffer.from(n), u32(TYPES.includes(n) ? 1 : 0), u32(nv), u32(m.i.length), u32(wide ? 1 : 0),
    f32([m.R || 0, m.ys || 0, m.H || 0, ...(m.FL || [0, 0, 0])]), u32(tp.length / 4), f32(tp), Buffer.from(m.v.buffer, m.v.byteOffset, m.v.byteLength),
    Buffer.from((wide ? new Uint32Array(m.i) : new Uint16Array(m.i)).buffer));
  verts += nv; tris += m.i.length / 3;
}
const raw = Buffer.concat(parts), out = zlib.gzipSync(raw, { level: 9 });
fs.writeFileSync(process.argv[2] || 'forest-meshes.bin', out);
console.log(names.length + ' shapes, ' + verts + ' corners, ' + tris + ' triangles, ' + raw.length + ' bytes, ' + out.length + ' packed');

// The shaders, as the mockup builds them (04_tex.js and 07_shaders.js), written out for the app
{
  const s47 = rd('04_tex.js') + '\n' + rd('07_shaders.js');
  const names = ['FSV', ...new Set([...s47.matchAll(/^const ([A-Z][A-Z_0-9]*)=/gm)].map(m => m[1]))];
  const FSV = 'void main(){vec2 p=vec2(gl_VertexID&1,gl_VertexID>>1)*2.;gl_Position=vec4(p*2.-1.,0,1);}';
  const all = new Function('gl', 'FSV', 'ANISO', s47 + '\nreturn {' + names.join(',') + '};')(gl, FSV, null);
  let o = '// Made by tools/visualiser/forest/bake.js from the forest mockup. Do not edit by hand.\nnamespace ForestShaders\n{\n';
  for (const n of names) {
    if (typeof all[n] !== 'string') continue;
    const text = '#version 330 core\n' + all[n];
    if (text.includes(')GLSL"')) throw new Error('raw string end inside ' + n);
    // split long shaders: some compilers cap one string literal at 64 KB
    const lines = text.split('\n'); let chunk = '', lits = [];
    for (const l of lines) { if (chunk.length + l.length > 12000) { lits.push(chunk); chunk = ''; } chunk += l + '\n'; }
    lits.push(chunk);
    o += 'static const char* const ' + n + ' =\n' + lits.map(c => 'R"GLSL(' + c + ')GLSL"').join('\n') + ';\n\n';
  }
  o += '}\n';
  const dest = path.join(__dirname, '../../../Source/UI/Forest/ForestShaders.inc');
  fs.writeFileSync(dest, o);
  console.log('shaders: ' + names.filter(n => typeof all[n] === 'string').join(' '));
}

// The controls, looks and forms (09_app.js), as tables for the app
{
  const app = rd('09_app.js');
  const cut = (a, b) => { const i = app.indexOf(a), j = app.indexOf(b, i); if (i < 0 || j < 0) throw new Error('not found: ' + a); return app.slice(i, j); };
  const P = new Function(cut('const P={', 'const V={}') + ';return P;')();
  const { LOOKS, FORMS, QLV } = new Function(cut('const LOOKS=[', 'let look=0') + cut('const QLV=', 'const QL=') + ';return {LOOKS,FORMS,QLV};')();
  const keys = Object.keys(P), fl = v => { const s = String(+(+v).toFixed(6)); return (/[.e]/.test(s) ? s : s + '.0') + 'f'; };
  const cards = { 'c-emit': 'light', 'c-mglow': 'music', 'c-light': 'air', 'c-shape': 'growth', 'c-under': 'floor', 'c-water': 'water', 'c-gplant': 'glow', 'c-place': 'places', 'c-pulse': 'pulse', 'c-creat': 'life', 'c-spore': 'lens', 'c-motion': 'walk', 'c-music': 'music', 'c-colour': 'colour' };
  let o = '// Made by tools/visualiser/forest/bake.js from the forest mockup. Do not edit by hand.\n// X(key, default, label, card, drawing)\n#define FOREST_FADERS(X) \\\n';
  o += keys.map(k => { if (!cards[P[k][2]]) throw new Error('card ' + P[k][2]); return ` X(${k}, ${fl(P[k][0])}, "${P[k][1]}", "${cards[P[k][2]]}", "${P[k][3]}")`; }).join(' \\\n') + '\n\n';
  o += '#ifdef FOREST_TABLES\n';
  const v3 = a => '{ ' + a.map(fl).join(', ') + ' }';
  o += 'static const LookDef LOOKS[] = {\n' + LOOKS.map(L => { const e = L.e; return ` { "${L.name}", "${L.note}", ${v3(e.moon)}, ${fl(e.mk)}, ${e.low ? 'true' : 'false'}, ${v3(e.skyA)}, ${v3(e.skyB)}, ${v3(e.ambS)}, ${v3(e.ambG)}, ${v3(e.fog)}, ${v3(e.fog2)}, ${v3(e.shaft)}, ${fl(e.capDark)}, ${fl(e.exp)}, ${fl(e.hue)}, ${fl(e.neon || 0)}, ${fl(e.spotK || 1)} }`; }).join(',\n') + ' };\n';
  o += 'static const float LOOK_V[][' + keys.length + '] = {\n' + LOOKS.map(L => ' { ' + keys.map(k => fl(L.v && k in L.v ? L.v[k] : P[k][0])).join(', ') + ' }').join(',\n') + ' };\n';
  o += 'static const FormDef FORMS[] = {\n' + FORMS.map(F => ` { "${F.name}", "${F.note}", ${v3(F.f)} }`).join(',\n') + ' };\n';
  o += 'static const Quality QLV[] = {\n' + QLV.map(q => ` { ${fl(q.s)}, ${q.taa}, ${q.shadow}, ${q.shEvery}, ${fl(q.ao)}, ${fl(q.pom)}, ${fl(q.steps)}, ${fl(q.ssr)}, ${fl(q.shaftSteps)} }`).join(',\n') + ' };\n#endif\n';
  fs.writeFileSync(path.join(__dirname, '../../../Source/UI/Forest/ForestTables.inc'), o);
  console.log(keys.length + ' faders, ' + LOOKS.length + ' looks, ' + FORMS.length + ' forms');
}
