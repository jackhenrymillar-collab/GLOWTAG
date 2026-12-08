#!/bin/bash
cd "$(dirname "$0")"
python3 - <<'P'
import re
css=open('css.txt').read()
css=re.sub(r'rgba\(74,222,128,[.\d]+\)','var(--thg)',css).replace('#9fe8b9','var(--th)')
css=css.replace('--thg:var(--thg);','')
head='''<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>GLOWTAG Forest 3D</title>
<link rel="preconnect" href="https://fonts.googleapis.com"><link rel="preconnect" href="https://fonts.gstatic.com" crossorigin>
<link href="https://fonts.googleapis.com/css2?family=Cormorant+Garamond:wght@500;600&family=Manrope:wght@400;600&family=Sedgwick+Ave+Display&display=swap" rel="stylesheet">
'''
app=open('09_app.js').read().replace('/*OLD_DRAW*/',open('old_draw.js').read()).replace('/*OLD_THEME*/',open('old_theme.js').read()).replace('/*OLD_PICKS*/',open('old_picks.js').read())
js='\n'.join(open(f).read() for f in ['01_math.js','02_world.js','03_gl.js','04_tex.js','05_mesh.js','06_chunks.js','07_shaders.js','08_render.js'])+'\n'+app
body=open('page.html').read().replace('/*JS*/',js)
open('forest3d.html','w').write(head+css+open('extra.css').read()+open('extra3d.css').read()+body)
P
