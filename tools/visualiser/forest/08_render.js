let ORD=null,ORDN=0;function drawOrder(){if(!ORD||ORDN!==TYPES.length){ORDN=TYPES.length;const pr=t=>/^t\d/.test(t)||(/^m\d$/.test(t))||t.startsWith('rock')||t==='log'||t==='stump'||t==='arch'||t==='plank'||t.startsWith('cabin')||t==='bridge'||t==='pier'||t==='hollow'?0:t[0]==='g'||SMALLP[t]||t==='flower'?2:1;ORD=TYPES.slice().sort((a,b)=>pr(a)-pr(b))}return ORD}
const SMALLP={hosta:1,foxglove:1,cattail:1,horsetail:1,cushion:1,bramble:1,fiddle:1,twig:1,cone:1,leafpile:1,proot:1,paver:1,paver2:1,string:1,string2:1,hlamp:1,tubel:1};
// ---------------------------------------------------------------- the renderer: surfaces first, then light, water, mist, and the camera finish
let PR=null,RT=null,shTex,fSh,shM=m4.ortho(-1,1,-1,1,0,1),frame=0,prevVP=null,histI=0,shFrame=0;
const SHN=2048;
function makePrograms(){PR={obj:prog(OBJ_VS,OBJ_FS,ATTR),ter:prog(OBJ_VS,TER_FS,ATTR),sh:prog(OBJ_VS,SHADOW_FS,ATTR),light:prog(FSV,LIGHT_FS),pl:prog(PL_VS,PL_FS,['lA','lB']),water:prog(WATER_VS,WATER_FS,['aP']),atmo:prog(FSV,ATMO_FS),
  part:prog(PART_VS,PART_FS),sheet:prog(OBJ_VS,SHEET_FS,ATTR),taa:prog(FSV,TAA_FS),shaft:prog(FSV,SHAFT_FS),blur:prog(FSV,BLUR_FS),down:prog(FSV,DOWN_FS),up:prog(FSV,UP_FS),post:prog(FSV,POST_FS)};
 shTex=tex2d(SHN,SHN,gl.DEPTH_COMPONENT24,gl.DEPTH_COMPONENT,gl.UNSIGNED_INT,gl.LINEAR);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_COMPARE_MODE,gl.COMPARE_REF_TO_TEXTURE);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_COMPARE_FUNC,gl.LEQUAL);fSh=fbo([],shTex)}
function makeTargets(w,h){if(RT){for(const t of RT.tex)gl.deleteTexture(t);for(const f of RT.fb)gl.deleteFramebuffer(f)}
 const R={w,h,tex:[],fb:[]},T=t=>{R.tex.push(t);return t},F=f=>{R.fb.push(f);return f};
 R.g0=T(tex2d(w,h,gl.RGBA8,gl.RGBA,gl.UNSIGNED_BYTE,gl.NEAREST));R.g1=T(hdrTex(w,h,gl.NEAREST));R.g2=T(hdrTex(w,h,gl.NEAREST));R.gD=T(depthTex(w,h));R.fG=F(fbo([R.g0,R.g1,R.g2],R.gD));
 R.lit=T(hdrTex(w,h));R.fLit=F(fbo([R.lit]));R.lit2=T(hdrTex(w,h));R.fLit2=F(fbo([R.lit2]));R.scene=T(hdrTex(w,h));R.fScene=F(fbo([R.scene]));
 {const sw=Math.max(2,w>>1),sh2=Math.max(2,h>>1);R.sA=T(hdrTex(sw,sh2));R.fSA=F(fbo([R.sA]));R.sB=T(hdrTex(sw,sh2));R.fSB=F(fbo([R.sB]))}R.hist=[T(hdrTex(w,h)),T(hdrTex(w,h))];R.fHist=[F(fbo([R.hist[0]])),F(fbo([R.hist[1]]))];
 R.down=[];R.fDown=[];R.up=[];R.fUp=[];let mw=w,mh=h;for(let i=0;i<6;i++){mw=Math.max(2,mw>>1);mh=Math.max(2,mh>>1);R.down.push(T(hdrTex(mw,mh)));R.fDown.push(F(fbo([R.down[i]])));R.up.push(T(hdrTex(mw,mh)));R.fUp.push(F(fbo([R.up[i]])))}
 RT=R;prevVP=null}
const halton=(i,b)=>{let f=1,r=0;while(i>0){f/=b;r+=f*(i%b);i=Math.floor(i/b)}return r};
function drawScene(D,shadow){setU({uTerrain:1});const cz=CAM.pos[2];for(const c of chunks.values()){if(shadow?(c.cz*CS>cz+68||c.cz*CS+CS<cz-20):c.cz*CS+CS<cz-3)continue;drawMesh(c.terrain)}
 setU({uTerrain:0});for(const t of TYPES){const g=t[0]==='g';if(shadow&&(g||t==='flower'||t==='pad'||t==='lily'||t==='bfly'||t==='moth'||t==='lantern'||t==='vine'||t==='dfly'||t==='bat'||t==='frog'||SMALLP[t]||(t[0]==='m'&&t.length===3&&t[2]==='L')||(t[0]==='b'&&t.length===2)||t[0]==='i'))continue;const dk=t[0]==='m'&&t.length===3&&t[2]==='L'?t.slice(0,2):t;const d=D[dk]!==undefined?D[dk]:1;setU({uDens:d<=0?-.5:d,uFar:g||t==='flower'?56:0});drawMesh(MESH[t])}}
function draw(){const w=cv.width,h=cv.height;if(!RT||RT.w!==w||RT.h!==h)makeTargets(w,h);const R=RT,Q=QL[quality],E=ENV();frame++;
 const taa=Q.taa&&!NOTAA;const jx=taa?(halton(frame%16+1,2)-.5)*2/w:0,jy=taa?(halton(frame%16+1,3)-.5)*2/h:0;
 // everything is drawn relative to a point near the camera (RO), so the sums stay exact however far the walk has gone
 const roZ=Math.round(CAM.pos[2]/64)*64,roMoved=roZ!==RO[2];if(roMoved){if(prevVP)for(let r=0;r<4;r++)prevVP[12+r]+=prevVP[8+r]*(roZ-RO[2]);RO=[0,0,roZ]}
 const fov=.95,proj=m4.persp(fov,w/h,.08,260,jx,jy),projU=m4.persp(fov,w/h,.08,260),view=m4.look(v3.sub(CAM.pos,RO),v3.sub(CAM.tgt,RO),CAM.up),VP=m4.mul(proj,view),VPu=m4.mul(projU,view),IVP=m4.inv(VP);
 const moonD=E.moonD;
 // moon shadow map
 if(Q.shadow&&(shFrame++%Q.shEvery===0||!prevVP||roMoved)){const c=[CAM.pos[0]+CAM.fwd[0]*24,CAM.pos[1],CAM.pos[2]+CAM.fwd[2]*24-RO[2]];const lv=m4.look(v3.add(c,v3.mul(moonD,90)),c,[0,1,0]),lp=m4.ortho(-40,40,-40,40,10,190);const lvp=m4.mul(lp,lv);
  shM=m4.mul(new Float32Array([.5,0,0,0,0,.5,0,0,0,0,.5,0,.5,.5,.5,1]),lvp);target(fSh);gl.enable(gl.DEPTH_TEST);gl.depthMask(true);gl.disable(gl.BLEND);gl.clear(gl.DEPTH_BUFFER_BIT);gl.enable(gl.POLYGON_OFFSET_FILL);gl.polygonOffset(2,4);
  use(PR.sh,{uZMax:74,uVP:lvp,uT:t,uSway:E.sway,uCam:CAM.pos,uC:texC,uFar:0});drawScene(E.dens,true);gl.disable(gl.POLYGON_OFFSET_FILL)}
 // surfaces
 target(R.fG);gl.enable(gl.DEPTH_TEST);gl.depthMask(true);gl.disable(gl.BLEND);gl.disable(gl.CULL_FACE);gl.clearColor(0,0,0,0);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
 const pal={uHue:E.hue,uSpread:E.spread,uSat:E.sat},wv={uWv:W.waves.flat(),uWaveAmt:E.waveAmt,uEmber:V.ember*1.6,uLantern:V.lantern*1.5,uFestY:CAM.ground,uMus:E.mus,uMusG:E.mus[3],uCreat:1,uGGrass:V.ggrass,uTwA:E.twA,uTwB:E.twB,uRoots:V.roots*1.6,uIvy:V.ivy,uVines:.4+V.vines,uVineCol:V.vinecol,uIvyD:V.ivyd*1.25,uT:t,uSk:W.sh.flat(),uPu:[.25+V.pbs*V.pbs*5,V.pbd*.92,V.pdim*.9,shockSpeed(V.pspd)*(.04+V.ptail*V.ptail*5.84)],uPM:[PMV.mush,PMV.plants,PMV.ivy,PMV.hang],uPE:PMV.ember,uBeat:W.beat,uStartle:W.startle||0};
 use(PR.obj,Object.assign({uShow:E.pond,uVP:VP,uCam:CAM.pos,uT:t,uSway:E.sway,uA:texA,uN:texN,uC:texC,uCapDark:E.capDark,uGill:V.gill*3,uRim:V.rim,uSpots:V.spots*E.spotK,uCapGlow:V.cap*2.2+E.capGlow,uMoss:V.moss,uFlowerGlow:E.flowerGlow,uDew:V.dew*1.4},pal,wv));
 setU({uTerrain:0,uDens:1,uFar:0,uFly:0});if(V.roots>0)for(const c of chunks.values()){if(c.roots&&c.cz*CS+CS>CAM.pos[2]-3)drawMesh(c.roots)}
 if(!GT.noobj)for(const ty of drawOrder()){const g=ty[0]==='g';const dk=ty[0]==='m'&&ty.length===3&&ty[2]==='L'?ty.slice(0,2):ty;const d=E.dens[dk]!==undefined?E.dens[dk]:1;setU({uDens:d<=0?-.5:d,uFar:g||ty==='flower'?56:SMALLP[ty]?75:0,uFly:ty==='bfly'?1:ty==='moth'?2:ty==='frog'?3:ty==='dfly'?4:ty==='bat'?5:0});drawMesh(MESH[ty])}
 use(PR.ter,Object.assign({uVP:VP,uCam:CAM.pos,uT:t,uA:texA,uN:texN,uRelief:V.relief,uPom:Q.pom,uMossAmt:V.moss},pal));setU({uTerrain:1});for(const c of chunks.values()){if(c.cz*CS+CS<CAM.pos[2]-3)continue;drawMesh(c.terrain)}
 const segs=[];for(let s=Math.floor((CAM.pos[2]-20)/SEG)-2;s<=Math.floor((CAM.pos[2]+116)/SEG)+2;s++){const ws=waterSeg(s);if(ws.on&&ws.box[3]>CAM.pos[2]-20&&ws.box[1]<CAM.pos[2]+116)segs.push(ws)}
 const WBu=new Float32Array(32),WLu=new Float32Array(32),near8=segs.slice().sort((p,q)=>Math.abs(p.zc-CAM.pos[2]-20)-Math.abs(q.zc-CAM.pos[2]-20)).slice(0,8);near8.forEach((ws,i)=>{WBu.set(ws.box,i*4);WLu[i*4]=ws.wl;WLu[i*4+1]=ws.clear?1.2:ws.murk?1.4:ws.big===4?1.2:ws.pond||ws.big?1:.7;WLu[i*4+2]=ws.clear?1:0});
 {const key=V.wmist>0?near8.map(w=>w.zc.toFixed(1)).join(','):wdKey;if(!wdTex){wdTex=gl.createTexture();gl.bindTexture(gl.TEXTURE_2D_ARRAY,wdTex);gl.texImage3D(gl.TEXTURE_2D_ARRAY,0,gl.R8,64,64,8,0,gl.RED,gl.UNSIGNED_BYTE,null);for(const p of[gl.TEXTURE_MIN_FILTER,gl.TEXTURE_MAG_FILTER])gl.texParameteri(gl.TEXTURE_2D_ARRAY,p,gl.LINEAR);for(const p of[gl.TEXTURE_WRAP_S,gl.TEXTURE_WRAP_T])gl.texParameteri(gl.TEXTURE_2D_ARRAY,p,gl.CLAMP_TO_EDGE)}
  if(key!==wdKey){wdKey=key;gl.bindTexture(gl.TEXTURE_2D_ARRAY,wdTex);gl.pixelStorei(gl.UNPACK_ALIGNMENT,1);near8.forEach((ws,i)=>{if(!ws.dtex){const a=new Uint8Array(4096),B=ws.box;for(let j=0;j<64;j++)for(let q=0;q<64;q++)a[j*64+q]=Math.max(0,Math.min(255,Math.round(ws.dist(B[0]+(q+.5)/64*(B[2]-B[0]),B[1]+(j+.5)/64*(B[3]-B[1]))*16+128)));ws.dtex=a}gl.texSubImage3D(gl.TEXTURE_2D_ARRAY,0,0,0,i,64,64,1,gl.RED,gl.UNSIGNED_BYTE,ws.dtex)})}}
 const WM={uWB:WBu,uWL:WLu,uWMist:V.wmist*1.6,uFest:E.fest*(1+E.show*1.8)};
 // light
 gl.disable(gl.DEPTH_TEST);gl.depthMask(false);const G={g0:R.g0,g1:R.g1,g2:R.g2,gD:R.gD,uIVP:IVP,uVPj:VP,uCam:CAM.pos,uRes:[w,h],uFrame:taa?frame%64:0};const SK={uSkyT:t,uSkyA:E.skyA,uSkyB:E.skyB,uMoonD:moonD,uMoonC:E.moonC,uStars:V.stars};
 target(R.fLit);use(PR.light,Object.assign({uSh:shTex,uShM:shM,uSkyC:E.ambSky,uGndC:E.ambGnd,uAO:Q.ao,uNeon:E.neon,uShTex:1.6/SHN},G,SK,pal));fsq();
 if(lightCount&&!(window.GT&&GT.nolights)){gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE);use(PR.pl,Object.assign({uFlowerGlow:E.flowerGlow,uV:view,uDens:E.lightDens,uReach:V.glow,uGlowAmt:E.glowAmt,uSteps:Q.steps,uFogGlow:V.fglow*(.3+V.fog*2),uFestP:Math.min(E.fest*(1+E.show),2),uLeafSh:1,uFogD:E.fogD,uMistY:CAM.ground,uHaloSh:Q.steps>5?6:Q.steps>0?4:Q.taa?3:0},G,pal,wv));gl.enable(gl.CULL_FACE);gl.cullFace(gl.BACK);gl.bindVertexArray(lightVAO);gl.drawArraysInstanced(gl.TRIANGLES,0,36,lightCount);gl.disable(gl.CULL_FACE);gl.disable(gl.BLEND)}
 // water: mirrors what is on screen, shows the floor beneath
 const npud=pudUpdate(CAM.pos[2]);if(segs.length||npud){gl.bindFramebuffer(gl.READ_FRAMEBUFFER,R.fLit);gl.bindFramebuffer(gl.DRAW_FRAMEBUFFER,R.fLit2);gl.blitFramebuffer(0,0,w,h,0,0,w,h,gl.COLOR_BUFFER_BIT,gl.NEAREST);
  target(R.fLit);gl.enable(gl.BLEND);gl.blendFunc(gl.SRC_ALPHA,gl.ONE_MINUS_SRC_ALPHA);const lz=lzFans(CAM.pos);use(PR.water,Object.assign({uVP:VP,uLzA:lz.a,uLzB:lz.b,uLzN:lz.n,uFestY:CAM.ground,uLantern:V.lantern*1.5,uShow:E.pond,uPondL:E.pond,uLit:R.lit2,uT:t,uRefl:V.refl,uRip:V.rip*2.2+.25,uSsr:Q.ssr,uWGlow:V.wglow*1.6,uCamZ:CAM.pos[2]},G,SK,pal));
  for(const ws of segs){if(!ws.vao){ws.vao=gl.createVertexArray();gl.bindVertexArray(ws.vao);const b=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,b);const B=ws.box,y=ws.wl;gl.bufferData(gl.ARRAY_BUFFER,new Float32Array([B[0],y,B[1],B[2],y,B[1],B[0],y,B[3],B[2],y,B[3]]),gl.STATIC_DRAW);gl.enableVertexAttribArray(0);gl.vertexAttribPointer(0,3,gl.FLOAT,false,0,0)}
   {const fw=(ws.fest||ws.flake)&&WP.pgeo!==0;setU({uCur:ws.cur,uGlowK:fw?0:ws.glow,uRip:(fw?.03:V.rip)*2.2+.25,uMurk:ws.clear?-1-(ws.shade||0)*.99:ws.murk||0,uFish:ws.flake?Math.max(V.fish,.7)*2.2:V.fish*(ws.big===4?1.6:ws.big?1.2:0),uFlat:(ws.fest||ws.flake)&&WP.pgeo!==0?1:0,uRefl:ws.big===4&&WP.pgeo!==0?1:V.refl});gl.bindVertexArray(ws.vao);gl.drawArrays(gl.TRIANGLE_STRIP,0,4)}}if(npud){setU({uCur:0,uGlowK:0,uRip:V.rip*2.2+.25,uMurk:.3,uFish:0,uFlat:0,uRefl:V.refl});gl.bindVertexArray(pudVAO);gl.drawArrays(gl.TRIANGLES,0,npud*6)}gl.disable(gl.BLEND)}
 // mist, god rays, sky
 const rays=(Q.shadow&&V.shafts>0)||V.wmist>0||E.fest>0;if(rays){const G2=Object.assign({},G,{uRes:[R.sA.w,R.sA.h]});target(R.fSA);{const lq=lzFans(CAM.pos);use(PR.shaft,Object.assign({uLzA:lq.a,uLzB:lq.b,uLzN:lq.n,uPondL:E.pond,uShow:E.pond,uSh:shTex,uShM:shM,uFogD:E.fogD,uMistD:E.mistD,uMistY:CAM.ground,uShSteps:Q.shaftSteps,uT:t,uShOn:Q.shadow&&V.shafts>0?1:0},G2,WM,{uWD:wdTex}));}fsq();
  target(R.fSB);use(PR.blur,{uS:R.sA,uDir:[1/R.sA.w,0]});fsq();target(R.fSA);use(PR.blur,{uS:R.sB,uDir:[0,1/R.sA.h]});fsq()}
 target(R.fScene);use(PR.atmo,Object.assign({uPondL:rays?E.pond:0,uPondH:E.pondH,uLzK:V.lantern*0,uLit:R.lit,uShaftT:R.sA,uSoft:R.up[3],uFogC:E.fogC,uFogC2:E.fogC2,uShaftC:E.shaftC,uFogD:E.fogD,uMistD:E.mistD,uMistY:CAM.ground,uShaft:rays&&Q.shadow?V.shafts*2:0,uWMist:rays?V.wmist*1.6:0,uFest:rays?E.fest*(1+E.show*1.8):0,uBack:Math.min(1,V.back+.4*E.tw)*1.6},G,SK,pal));fsq();
 // spores and fireflies
 gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE);gl.bindVertexArray(emptyVAO);use(PR.part,Object.assign({uVP:VP,uCam:CAM.pos,uT:t,gD:R.gD,uRes:[w,h],uPx:h/(2*Math.tan(fov/2)),uHi:M.hi,uHiAmt:E.hiAmt,uDrift:.3+V.sporedrift*3,uSize:.5+V.sporesz*2.2,uStartle:W.startle||0,uSwarm:0,uSoft:R.up[3]},pal));
 setU({uKind:0,uCount:Math.round(V.spores*V.spores*5200*(1-.7*E.vil))});gl.drawArrays(gl.POINTS,0,5200);setU({uKind:3,uCount:Math.round(V.leaves*260)});gl.drawArrays(gl.POINTS,0,260);setU({uKind:1,uCount:Math.round(V.flies*170*(1-.7*E.vil))});gl.drawArrays(gl.POINTS,0,170);for(const ws of segs){if(ws.zc>CAM.pos[2]+95)continue;setU({uKind:2,uCount:Math.round(V.fire*300*(1-.7*E.vil)),uWat:[ws.xc,ws.wl,ws.zc,ws.pond?Math.max(ws.rx,ws.rz)*1.1:7]});gl.drawArrays(gl.POINTS,0,300);if(ws.isd){setU({uSwarm:1,uCount:Math.round(V.fire*1100*(1-.7*E.vil)),uWat:[ws.xc,ws.wl,ws.zc,60]});gl.drawArrays(gl.POINTS,0,1100);setU({uSwarm:0})}}gl.disable(gl.BLEND);
 // steady the edges over time
 let src=R.scene;if(taa){const cur=histI,prev=1-histI;target(R.fHist[cur]);use(PR.taa,Object.assign({uCur:R.scene,uHist:R.hist[prev],uPrevVP:prevVP||VPu,uBlend:prevVP?.9:0},G));fsq();src=R.hist[cur];histI=prev}prevVP=VPu;
 // the laser sheets go on after the smoothing: smoothing a wide soft light makes it trail behind its own beams when the lasers swing
 if(MESH.flfan.count){if(taa){target(R.fScene);use(PR.taa,Object.assign({uCur:src,uHist:src,uPrevVP:VPu,uBlend:0},G));fsq();src=R.scene}else target(R.fScene);gl.enable(gl.BLEND);gl.blendFunc(gl.ONE,gl.ONE);use(PR.sheet,Object.assign({uShow:E.pond,uVP:VPu,uCam:CAM.pos,uT:t,uSway:E.sway,gD:R.gD,uRes:[w,h],uTerrain:0,uDens:1,uFar:0,uFly:0},pal,wv));drawMesh(MESH.flfan);gl.disable(gl.BLEND)}
 // glow and focus
 let s=src;for(let i=0;i<6;i++){target(R.fDown[i]);use(PR.down,{uS:s,uPx:[1/(s.w),1/(s.h)],uFirst:i===0?1:0});fsq();s=R.down[i]}
 let u=R.down[5];for(let i=4;i>=0;i--){target(R.fUp[i]);use(PR.up,{uS:u,uB:R.down[i],uPx:[1/R.up[i].w,1/R.up[i].h],uMixK:.62});fsq();u=R.up[i]}
 target(null);use(PR.post,{uS:src,uB1:R.down[0],uB2:R.down[1],uBl:R.up[0],gD:R.gD,uRes:[w,h],uBloom:V.bloom*.9*E.bloomK,uDof:V.dof,uFocus:5.5,uExp:E.exposure,uVig:.5,uGrain:.012,uT:t,uSharp:taa?.2:0});fsq()}

// puddles are drawn as small sheets of the same water
let pudK0=-1e9,pudN=0,pudVAO=null,pudBuf=null,pudMap=null;
function pudUpdate(cz){const k0=Math.floor((cz-8)/7);if(k0===pudK0&&pudMap===pudCache)return pudN;pudK0=k0;pudMap=pudCache;const a=[];if(WP.pud>0)for(let k=k0;k<k0+11;k++){const p=puddle(k);if(!p)continue;const r=p.r*1.9,y=p.wl;a.push(p.x-r,y,p.z-r,p.x+r,y,p.z-r,p.x-r,y,p.z+r,p.x+r,y,p.z-r,p.x+r,y,p.z+r,p.x-r,y,p.z+r)}
 if(!pudVAO){pudVAO=gl.createVertexArray();pudBuf=gl.createBuffer();gl.bindVertexArray(pudVAO);gl.bindBuffer(gl.ARRAY_BUFFER,pudBuf);gl.enableVertexAttribArray(0);gl.vertexAttribPointer(0,3,gl.FLOAT,false,0,0)}
 gl.bindBuffer(gl.ARRAY_BUFFER,pudBuf);gl.bufferData(gl.ARRAY_BUFFER,new Float32Array(a),gl.DYNAMIC_DRAW);gl.bindVertexArray(null);pudN=a.length/18;return pudN}

let wdTex=null,wdKey='';

// the laser fans nearest the camera, for their mirror image in the water
function lzFans(cam){const L=[];for(const c of chunks.values()){const p=c.inst.flfan;if(!p)continue;for(let i=0;i<p.length;i+=12)L.push([(p[i]-cam[0])**2+(p[i+2]-cam[2])**2,p,i])}L.sort((x,y)=>x[0]-y[0]);const n=Math.min(12,L.length),a=new Float32Array(48),b=new Float32Array(48);for(let k=0;k<n;k++){const p=L[k][1],i=L[k][2];a.set([p[i],p[i+1],p[i+2],p[i+4]],k*4);b.set([p[i+6],p[i+8],p[i+9],0],k*4)}return{a,b,n}}
