// The small drawings on the forest's faders, for the app: runs the mockup's own drawing code (old_draw.js, which
// writes SVG) at 17 values of each fader and turns what it draws into neon tubes and lamps round (0, 0).
// Prints JSON: { key: [ frame, ... ] }, a frame being a list of ['t', unlit, width, points] and ['b', x, y, level, size].
const fs = require('fs'), path = require('path');
const rd = f => fs.readFileSync(path.join(__dirname, f), 'utf8');
const G = new Function(rd('old_draw.js') + ';return G;')();
// drawings the mockup did not have
G.mheight = v => { const h = 3 + v * 12, y = 21 - h; return `<path d="M3 21h28"/><path d="M10 ${y}C10 ${y - 6} 24 ${y - 6} 24 ${y}Z"/><path d="M15.5 ${y}V21M18.5 ${y}V21"/>`; };
G.drift = v => { const a = .3 + v * 5; let d = ''; const n = 3 + Math.round(a * 5); for (let i = 0; i <= n; i++) { const t = a * i / n - 1.57; d += (i ? 'L' : 'M') + (17 + 8 * Math.cos(t)).toFixed(1) + ' ' + (12 + 8 * Math.sin(t)).toFixed(1); } return `<path d="${d}"/><circle cx="${(17 + 8 * Math.cos(a - 1.57)).toFixed(1)}" cy="${(12 + 8 * Math.sin(a - 1.57)).toFixed(1)}" r="1.5" fill="currentColor" stroke="none"/>`; };
const P = new Function((() => { const a = rd('09_app.js'), i = a.indexOf('const P={'), j = a.indexOf('const V={}', i); return a.slice(i, j); })() + ';return P;')();
const attr = (s, n) => { const m = s.match(new RegExp('(?:^|\\s)' + n + '="([^"]*)"')); return m ? m[1] : null; };
function flat(d) {   // an SVG path as polylines
  const tok = d.match(/[a-zA-Z]|-?(?:\d+\.?\d*|\.\d+)(?:e-?\d+)?/g) || [], out = []; let i = 0, x = 0, y = 0, sx = 0, sy = 0, cur = null, cmd = '', px = 0, py = 0, last = '';
  const num = () => parseFloat(tok[i++]), to = (nx, ny) => { cur.push([nx, ny]); x = nx; y = ny; };
  const bez = (x1, y1, x2, y2, x3, y3) => { const x0 = x, y0 = y; for (let k = 1; k <= 10; k++) { const t = k / 10, u = 1 - t; cur.push([u * u * u * x0 + 3 * u * u * t * x1 + 3 * u * t * t * x2 + t * t * t * x3, u * u * u * y0 + 3 * u * u * t * y1 + 3 * u * t * t * y2 + t * t * t * y3]); } x = x3; y = y3; };
  while (i < tok.length) {
    if (/[a-zA-Z]/.test(tok[i])) cmd = tok[i++];
    const r = cmd === cmd.toLowerCase() && cmd !== 'z', ox = r ? x : 0, oy = r ? y : 0, c = cmd.toUpperCase();
    if (c === 'M') { x = ox + num(); y = oy + num(); sx = x; sy = y; cur = [[x, y]]; out.push(cur); cmd = r ? 'l' : 'L'; }
    else if (c === 'L') to(ox + num(), oy + num());
    else if (c === 'H') to(ox + num(), y);
    else if (c === 'V') to(x, oy + num());
    else if (c === 'C') { const a = [num(), num(), num(), num(), num(), num()]; px = ox + a[2]; py = oy + a[3]; bez(ox + a[0], oy + a[1], px, py, ox + a[4], oy + a[5]); }
    else if (c === 'S') { const a = [num(), num(), num(), num()], rx = /[CS]/.test(last) ? 2 * x - px : x, ry = /[CS]/.test(last) ? 2 * y - py : y; px = ox + a[0]; py = oy + a[1]; bez(rx, ry, px, py, ox + a[2], oy + a[3]); }
    else if (c === 'Q') { const a = [num(), num(), num(), num()]; px = ox + a[0]; py = oy + a[1]; const ex = ox + a[2], ey = oy + a[3]; bez(x + 2 / 3 * (px - x), y + 2 / 3 * (py - y), ex + 2 / 3 * (px - ex), ey + 2 / 3 * (py - ey), ex, ey); }
    else if (c === 'T') { const a = [num(), num()]; if (/[QT]/.test(last)) { px = 2 * x - px; py = 2 * y - py; } else { px = x; py = y; } const ex = ox + a[0], ey = oy + a[1]; bez(x + 2 / 3 * (px - x), y + 2 / 3 * (py - y), ex + 2 / 3 * (px - ex), ey + 2 / 3 * (py - ey), ex, ey); }
    else if (c === 'Z') { to(sx, sy); }
    else throw new Error('path command ' + cmd + ' in ' + d);
    last = c;
  }
  return out.filter(p => p.length > 1);
}
function frame(svg) {
  const rec = []; let dim = false;
  const R = v => Math.round(v * 100) / 100, pts = p => p.map(q => [R(q[0] - 17), R(q[1] - 12)]);
  for (const m of svg.matchAll(/<(\/?)(g|path|circle|ellipse)([^>]*)>/g)) {
    const [, close, tag, a] = m;
    if (tag === 'g') { dim = !close && parseFloat(attr(a, 'opacity') || '1') < .6; continue; }
    const op = parseFloat(attr(a, 'opacity') || '1'), off = dim || op < .5, w = Math.min(1.2, R(.55 * Math.sqrt(parseFloat(attr(a, 'stroke-width') || '1')))), fill = attr(a, 'fill') === 'currentColor', fo = parseFloat(attr(a, 'fill-opacity') || '1'), noStroke = attr(a, 'stroke') === 'none';
    if (tag === 'path') {
      const ls = flat(attr(a, 'd')); for (const p of ls) rec.push(['t', off, w, pts(p)]);
      if (fill) for (const p of ls) { let cx = 0, cy = 0; for (const q of p) { cx += q[0] / p.length; cy += q[1] / p.length; } const n = Math.round(fo * 3); for (let k = 1; k <= n; k++) { const s = 1 - k / (n + 1); rec.push(['t', false, .5, pts(p.map(q => [cx + (q[0] - cx) * s, cy + (q[1] - cy) * s]))]); } }
    } else {
      const cx = parseFloat(attr(a, 'cx')), cy = parseFloat(attr(a, 'cy')), rx = parseFloat(attr(a, tag === 'circle' ? 'r' : 'rx')), ry = tag === 'circle' ? rx : parseFloat(attr(a, 'ry'));
      const ring = (ax, ay) => { const p = [], n = ax > 4 ? 24 : 12; for (let k = 0; k <= n; k++) { const t = k / n * 6.28319; p.push([cx + Math.cos(t) * ax, cy + Math.sin(t) * ay]); } return pts(p); };
      if (fill && noStroke && rx <= 2.6) rec.push(['b', R(cx - 17), R(cy - 12), 1, R(1.4 + rx * 1.5)]);
      else if (fill) { const n = Math.round(fo * 4); for (let k = 1; k <= n; k++) rec.push(['t', false, .5, ring(rx * k / (n + 1), ry * k / (n + 1))]); if (!noStroke) rec.push(['t', off, w, ring(rx, ry)]); }
      else rec.push(['t', off, w, ring(rx, ry)]);
    }
  }
  return rec;
}
const out = {}, miss = [];
for (const k of Object.keys(P)) { const g = G[P[k][3]]; if (!g) { miss.push(k + ':' + P[k][3]); continue; } out[k] = []; for (let i = 0; i <= 16; i++) out[k].push(frame(g(i / 16))); }
if (miss.length) console.error('no drawing: ' + miss.join(' '));
console.log(JSON.stringify(out));
