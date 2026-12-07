// ---------------------------------------------------------------- the forest in pieces of 16 x 16: a terrain mesh and everything that grows on it, each thing at its own spot
const CS=16,CR=56,TYPES=['m0','m1','m2','m3','m4','m5','m6','m7','t0a','t0b','t1a','t1b','t2a','t2b','t3a','t3b','t4a','t4b','t5a','t5b','t6a','t6b','fern','shrub','grass','grass2','grass3','grass4','grass5','grass6','rock','rock2','log','stump','pad','lily','flower','lantern','bfly','moth','vine','b0','b1','b2','b3','arch','canopy','canopy2','rock3','rock4','hosta','foxglove','cattail','horsetail','cushion','bramble','sapling','fiddle','bigleaf','twig','cone','leafpile','proot','boat','plank','stone','frog','dfly','bat','bough','bough2','cabin0','cabin1','cabin2','paver','paver2','lamppost','string','string2','hlamp','tubel','bridge','bridgeA','pier','tarch','tarch2','hollow','tvault','tvault2','rarch','rcol','rcol2','rblock','rwall','rootarch','rootarch2','bpost','lbox','garch','bench','gvine','gvine2','gvspan','gvspan2','topi0','topi1','topi2','hedge','rhod','rhod2','gstep','gwall','kerb','gclump','gclump2','solar','strs','strs2'];
const chunks=new Map();let MESH=null,lightBuf=null,lightVAO=null,lightCount=0,chunkGen=0;
const CAPK={v:0},TREEK={v:0};
const PLANTS=['hosta','foxglove','cattail','horsetail','cushion','bramble','sapling','fiddle','bigleaf'],PLANTK={grove:[2,1,0,1,2,1,2,1,1],'pine hollow':[0,0,0,1,3,2,1,1,0],clearing:[1,5,0,0,3,1,2,0,0],'fern gully':[3,0,0,3,2,0,0,5,3],'giant grove':[2,2,0,0,2,0,1,1,3],'boulder field':[0,1,0,1,4,3,2,0,0],swamp:[1,0,3,4,1,0,0,1,3],village:[2,3,0,0,2,1,2,0,1],pools:[3,1,2,2,2,0,1,3,3],'tree tunnel':[3,0,0,1,3,2,0,4,2],ruins:[2,3,0,0,3,2,1,1,1],'root tunnels':[3,0,0,1,3,1,0,4,2],springs:[3,1,3,3,2,0,0,3,3],gardens:[3,3,0,0,3,0,0,1,2]};
function makeMeshes(){MESH={bpost:bpostMesh(),lbox:lboxMesh(),garch:garchMesh(),bench:benchMesh(),gvine:gvineMesh(1),gvine2:gvineMesh(2),gvspan:gvspanMesh(1),gvspan2:gvspanMesh(2),topi0:topiMesh(0),topi1:topiMesh(1),topi2:topiMesh(2),hedge:hedgeMesh(),rhod:rhodMesh(1),rhod2:rhodMesh(2),gstep:gstepMesh(),gwall:gwallMesh(),kerb:kerbMesh(),gclump:gclumpMesh(1),gclump2:gclumpMesh(2),solar:solarMesh(),strs:stringMesh(0,6),strs2:stringMesh(1,6),rarch:ruinArchMesh(),rcol:ruinColMesh(0),rcol2:ruinColMesh(1),rblock:ruinBlockMesh(),rwall:ruinWallMesh(),rootarch:rootArchMesh(1),rootarch2:rootArchMesh(2),cabin0:cabinMesh(0),cabin1:cabinMesh(1),cabin2:cabinMesh(2),paver:paverMesh(1),paver2:paverMesh(2),lamppost:lamppostMesh(),string:stringMesh(0),string2:stringMesh(1),hlamp:hlampMesh(),tubel:tubelMesh(),bridge:bridgeMesh(),bridgeA:bridgeMesh(1),pier:pierMesh(),tarch:tarchMesh(1),tarch2:tarchMesh(2),tvault:tvaultMesh(1),tvault2:tvaultMesh(2),hollow:hollowMesh(),twig:twigMesh(1),cone:coneMesh(),leafpile:leafpileMesh(1),proot:prootMesh(),boat:boatMesh(),plank:plankMesh(),stone:stoneMesh(),frog:frogMesh(),dfly:wingMesh(2),bat:wingMesh(3),bough:boughMesh(1),bough2:boughMesh(2),m0:mushroomMesh(0),m1:mushroomMesh(1),m2:mushroomMesh(2),m3:mushroomMesh(3),m4:mushroomMesh(4),m5:mushroomMesh(5),m6:mushroomMesh(6),m7:mushroomMesh(7),fern:fernMesh(1),shrub:shrubMesh(1),grass:grassMesh(1,6),grass2:grassMesh(2,5,{heads:1}),grass3:grassMesh(3,4,{h0:1.5,h1:2.4,w0:.007,w1:.012,l0:.05,l1:.3,rad:.05,heads:2}),grass4:grassMesh(4,9,{h0:.22,h1:.48,w0:.014,w1:.024,l0:.3,l1:.9,rad:.14}),grass5:grassMesh(5,6,{h0:.9,h1:1.7,w0:.005,w1:.009,l0:.5,l1:1.1,rad:.07,heads:2}),grass6:grassMesh(6,3,{h0:1.1,h1:1.5,w0:.02,w1:.034,l0:.2,l1:.55,rad:.04}),rock:rockMesh(1),rock2:rockMesh(2),log:logMesh(1,false),stump:logMesh(2,true),pad:padMesh(),lily:lilyMesh(),flower:flowerMesh(),lantern:lanternMesh(),vine:vineMesh(),arch:archMesh(),canopy:canopyMesh(1),canopy2:canopyMesh(2),b0:bracketMesh(0),b1:bracketMesh(1),b2:bracketMesh(2),b3:bracketMesh(3),bfly:wingMesh(0),moth:wingMesh(1)};
 for(let k=0;k<8;k++){MESH['m'+k+'L']=mushroomMesh(k,1);MESH['m'+k+'L'].R=MESH['m'+k].R;if(!TYPES.includes('m'+k+'L'))TYPES.push('m'+k+'L')}PLANTS.forEach((n,i)=>{MESH[n]=plantMesh(i,1)});for(let k=0;k<7;k++){MESH['t'+k+'a']=treeMesh(k,1);MESH['t'+k+'b']=treeMesh(k,2);MESH['t'+k+'c']=treeMesh(k,3);MESH['t'+k+'d']=treeMesh(k,4);for(const v of'cd')if(!TYPES.includes('t'+k+v))TYPES.push('t'+k+v)}MESH.rock3=rockMesh(3,.42);MESH.rock4=rockMesh(4,1.75);for(let k=0;k<7;k++)for(const v of'abcd')for(let q=0;q<2;q++){const nm='i'+k+v+q;MESH[nm]=ivyMesh(MESH['t'+k+v],k*7+('abcd'.indexOf(v)+1)+q*3,(k+'abcd'.indexOf(v)+q)%3);if(!TYPES.includes(nm))TYPES.push(nm)}
 lightBuf=gl.createBuffer();lightVAO=gl.createVertexArray();gl.bindVertexArray(lightVAO);gl.bindBuffer(gl.ARRAY_BUFFER,lightBuf);for(let i=0;i<2;i++){gl.enableVertexAttribArray(i);gl.vertexAttribPointer(i,4,gl.FLOAT,false,32,i*16);gl.vertexAttribDivisor(i,1)}gl.bindVertexArray(null)}
function buildChunk(cx,cz){const x0=cx*CS,z0=cz*CS,N=CR+1,st=CS/CR,G=N+2;const hs=new Float32Array(G*G),wd=new Float32Array(G*G),wl=new Float32Array(G*G),hm=new Float32Array(G*G),pdl=new Float32Array(G*G);
 for(let j=0;j<G;j++)for(let i=0;i<G;i++){const k=j*G+i;hs[k]=height(x0+(i-1)*st,z0+(j-1)*st);wd[k]=H_wd;wl[k]=H_wl;hm[k]=H_m;pdl[k]=H_pd}
 const V=new Float32Array(N*N*12),I=[];const W=new Float32Array(N*N*4);
 for(let j=0;j<N;j++)for(let i=0;i<N;i++){const k=(j+1)*G+i+1,o=(j*N+i)*12,x=x0+i*st,z=z0+j*st;const nx=hs[k-1]-hs[k+1],nz=hs[k-G]-hs[k+G];const n=v3.norm([nx,2*st,nz]);
  const dp=Math.abs(x-path(z)),tr=(1-sstep(.15,1.1,dp+(vnoise(x*.7,z*.7,81)-.5)*1.1))*.8*sstep(.25,.6,vnoise(x*.13,z*.13,82)+.25);const d=wd[k],lush=d>0?1-sstep(.2,4.5,d):0,v1=fbm(x*.045,z*.045,60,2),v2=vnoise(x*.4,z*.4,61);
  let moss=sat(hm[k]*1.1+(v1-.5)*3.2+lush*.9+(v2-.5)*.7+.22+placeAt(x,z,v2).moss*.55)*(1-tr),soil=sat(tr+(d<.5?1-sstep(-.3,.5,d)*.6:0)+sat((.32-v1)*3)*.35),lit=Math.max(.02,1-moss-soil);if(d<0){moss*=sat(1+d*3);soil=1}
  let gs=1,gtr=0;{const gq=placeW(z,13);if(gq>0&&d>.3){gbedAt(x,z);const pm=1-sstep(1.08,1.33,dp),gg=Math.max(pm,GB_g),gm=GB_m*(1-gg),k2=1/(moss+soil+lit);moss=mix(moss*k2,(1-gg)*(1-gm),gq);soil=mix(soil*k2,gg,gq);lit=mix(lit*k2,gm,gq);gs=1+gq;gtr=Math.max(gg,gm)*gq}}
  const s=moss+soil+lit;const wet=Math.max(d<9?1-sstep(-.15,.9,d):0,pdl[k]);V.set([x,hs[k],z,n[0],n[1],n[2],d,wl[k]-hs[k],moss/s*gs,lit/s*gs,soil/s*gs,wet],o);W.set([moss/s,lush,d,Math.max(tr,pdl[k],gtr)],(j*N+i)*4)}
 for(let j=0;j<CR;j++)for(let i=0;i<CR;i++){const a=j*N+i;I.push(a,a+N,a+N+1,a,a+N+1,a+1)}
 const c={cx,cz,terrain:mesh(V,I),inst:{},lights:[]};setInst(c.terrain,new Float32Array(12),1);for(const t of TYPES)c.inst[t]=[];
 const hAt=(x,z)=>{const fx=clamp((x-x0)/st,0,CR-.001),fz=clamp((z-z0)/st,0,CR-.001),i=Math.floor(fx),j=Math.floor(fz),u=fx-i,v=fz-j,k=(j+1)*G+i+1;return mix(mix(hs[k],hs[k+1],u),mix(hs[k+G],hs[k+G+1],u),v)};
 const wAt=(x,z)=>{const i=clamp(Math.round((x-x0)/st),0,CR),j=clamp(Math.round((z-z0)/st),0,CR);return (j*N+i)*4};
 const R=rng(Math.floor(ih(cx,cz,999)*4e9)+1),rr=(a,b)=>a+(b-a)*R(),MH=WP.mh||1;   // MH: how tall mushrooms stand for their width
 let LR=0;const PCAT={hollow:['log',.6],rock3:['rock',.5],rock4:['rock',.5],hosta:['fern',.8],bigleaf:['fern',.8],fiddle:['fern',.8],horsetail:['fern',.8],cattail:['fern',.8],cushion:['grass',.8],bramble:['shrub',.8],sapling:['shrub',.8],foxglove:['flower',.6],fern:['fern',.56],shrub:['shrub',1],flower:['flower',.5],rock:['rock',.5],rock2:['rock',.5],log:['log',.6],stump:['log',.6]};
 const put=(t,x,y,z,sc,yaw,wsc,hue,glow,lean,rank,tint)=>{const sd=R();const pc=t[0]==='g'?['grass',1]:t[0]==='m'&&t.length===2?['mush',.65]:PCAT[t];if(pc){const pa=placeAt(x,z,sd);rank=Math.min(9,rank/(pa[pc[0]]*pc[1]));if(pa.n==='springs'){const d=sprD(x,z);if(d<5.5){const f=pc[0]==='grass'?Math.max(.3,sstep(.2,5.5,d)):sstep(.2,5.5,d);rank=f<.03?9:Math.min(9,rank/f)}}
  if(pa.n==='gardens'){if(pc[0]==='grass')sc*=.3;else rank=gthin(rank,x,z)}
  if(pa.n==='village'){if(VCL[pc[0]])rank=vthin(rank,x,z);else if(pc[0]==='grass')rank=Math.min(9,rank/Math.max(.3,Math.min(1,.3+.07*Math.abs(x-path(z)))))}}LR=rank;c.inst[t].push(x,y,z,sc,yaw,wsc,hue,glow,lean,sd,rank,tint);return sd};
 const trees=[];const LMS=[];{const L=landSpan();for(let i=Math.floor((z0-40)/L)-1;i<=Math.floor((z0+CS+40)/L)+1;i++){const lm=landmark(i);if(lm&&lm.z>z0-40&&lm.z<z0+CS+40)LMS.push(lm)}}const lmHit=(x,z,r)=>{for(const lm of LMS)if(Math.hypot(x-lm.x,z-lm.z)<r)return true;return false};
 const CB=[];for(let j=Math.floor((z0-32)/16);j<=Math.ceil((z0+CS+32)/16);j++){const cb=cabin(j);if(cb)CB.push(cb)}const PLn=placeLen(),isP=(z,id)=>placeId(Math.floor(z/PLn))===id,inC=(x,z)=>x>=x0&&x<x0+CS&&z>=z0&&z<z0+CS;
 const segD=(x,z,ax,az,bx,bz)=>{const dx=bx-ax,dz=bz-az,t=clamp(((x-ax)*dx+(z-az)*dz)/(dx*dx+dz*dz),0,1);return Math.hypot(x-ax-dx*t,z-az-dz*t)};
 // the village keeps the ground by its way and round its cabins open: growth thins out toward them and thickens further back
 const sprD=(x,z)=>{let d=99;const q=Math.floor(z/SEG);for(let s=q-1;s<=q+1;s++){const w=waterSeg(s);if(w.on&&w.spring)d=Math.min(d,w.dist(x,z))}return d};   // how far the nearest spring's rim is: growth keeps back from it
 const gthin=(rk,x,z)=>{const t=sat((Math.abs(x-path(z))-13)/9),f=t*t*(3-2*t)*1.3;return f<.03?9:Math.min(9,rk/f)},gard=(x,z)=>Math.abs(x-path(z))<16&&placeAt(x,z,.5).n==='gardens';
 const VCL={mush:1,fern:1,shrub:1,log:1,rock:1,flower:1},vthin=(rk,x,z)=>{const t=sat((Math.min(Math.abs(x-path(z)),vilD(x,z)+2.5)-4.5)/12.5),f=t*t*(3-2*t)*1.3;return f<.03?9:Math.min(9,rk/f)};
 const vilD=(x,z)=>{let d=99;for(const cb of CB)d=Math.min(d,Math.hypot(x-cb.x,z-cb.z)-4.7,segD(x,z,cb.dx,cb.dz,cb.px,cb.pz)-1);return d};
 // trees
 for(let j=0;j<5;j++)for(let i=0;i<5;i++){const x=x0+(i+rr(.1,.9))*3.2,z=z0+(j+rr(.1,.9))*3.2;const w=wAt(x,z);const reg=vnoise(x*.022,z*.022,70),r=R();
  const PL=placeAt(x,z,reg*3%1),tk=PL.tk;let kind=6,acc=0;for(let q=0;q<7;q++){acc+=tk[q];if(r<acc){kind=q;break}}if(R()<.05)kind=Math.floor(reg*70)%7;if(WP.tree)kind=WP.tree-1;const rad=kind===0?1.5:kind===6?1.1:.7;if(Math.abs(x-path(z))<1.5+rad||W[w+2]<.7+rad*.5||lmHit(x,z,7.5)||vilD(x,z)<1+rad){R();R();R();continue}
  let ok=true;for(const t of trees)if(Math.hypot(t[0]-x,t[1]-z)<2.2+rad)ok=false;if(!ok){R();R();R();continue}const tty='t'+kind+'abcd'[Math.floor(R()*4)],tby=hAt(x,z)-.05,tsc=rr(.8,1.2)*(WP.th||1),tyaw=rr(0,6.28),trk0=Math.min(9,R()/PL.tree),trk=PL.n==='village'?vthin(trk0,x,z):PL.n==='gardens'?gthin(trk0,x,z):PL.n==='springs'&&sprD(x,z)<3.5?9:trk0;trees.push([x,z,rad,tty,tsc,tyaw,tby,kind,trk]);
  put(tty,x,tby,z,tsc,tyaw,1,kind,0,0,trk,rr(.8,1.15))}
 // mushrooms that grow out of the bark, in clusters that climb the trunk
 const R2=rng(Math.floor(ih(cx,cz,777)*4e9)+3),r2=(a,b)=>a+(b-a)*R2();
 const put2=(t,x,y,z,sc,yaw,hue,glow)=>c.inst[t].push(x,y,z,sc,yaw,1,hue,glow,0,R2(),0,R2());
 for(const t of trees){if(t[8]>WP.treeD||R2()>.8)continue;const ih2=R2(),ir=R2(),ia=R2()*6.28,rd=t[2]*.55+.5;c.inst['i'+t[3].slice(1)+(R2()<.5?0:1)].push(t[0],t[6],t[1],t[4],t[5],1,ih2,1,0,R2(),ir,R2());c.lights.push(t[0]+Math.cos(ia)*rd,t[6]+1.3*(WP.th||1),t[1]+Math.sin(ia)*rd,3.4,7+ih2*.999,.38,ir,.5);c.lights.push(t[0]-Math.cos(ia)*rd,t[6]+3.8*(WP.th||1),t[1]-Math.sin(ia)*rd,3.6,7+ih2*.999,.3,ir,.5)}
 if(WP.tmush>0)for(const t of trees){if(t[8]>WP.treeD)continue;const m=MESH[t[3]],sc=t[4],cy=Math.cos(t[5]),sy=Math.sin(t[5]);const nc=R2()<WP.tmush*.8?1+Math.floor(R2()*(.6+WP.tmush*2.6)):0,hmax=Math.min(5.5*(WP.th||1),m.H*sc*.55);
  for(let q=0;q<nc;q++){const kind=Math.floor(R2()*4),hue=R2(),big=t[7]===0?1.5:1;let wa=r2(0,6.28),h=r2(.45,hmax*.75);
   const cnt=[5+R2()*10,2+R2()*3,4+R2()*9,6+R2()*10][kind]|0,jit=[.28,.8,.4,.6][kind];let lx=0,ly=0,lz=0,ln=0;
   for(let k=0;k<cnt&&h<hmax;k++){const a=wa+r2(-jit,jit),wx=Math.cos(a),wz=Math.sin(a),px=cy*wx-sy*wz,pz=sy*wx+cy*wz,tr=m.trunk(h/sc,Math.atan2(pz,-px));
    const X=t[0]+(cy*tr[0]+sy*tr[1])*sc+wx*tr[2]*sc*.93,Z=t[1]+(-sy*tr[0]+cy*tr[1])*sc+wz*tr[2]*sc*.93,Y=t[6]+h;
    const s=[r2(.09,.26),r2(.12,.34),r2(.14,.34),r2(.06,.17)][kind]*big*(.75+.5*(1-k/cnt));put2('b'+kind,X,Y,Z,s,1.5708-a,(hue+r2(-.03,.03)+1)%1,r2(.3,.55));lx+=X;ly+=Y;lz+=Z;ln++;
    h+=[r2(.05,.13),r2(.3,.7),r2(.05,.16),r2(.035,.1)][kind]*big;wa+=r2(-.12,.12)}
   if(ln)c.lights.push(lx/ln+Math.cos(wa)*.3,ly/ln,lz/ln+Math.sin(wa)*.3,4.6+ln*.1,hue,.3+ln*.012,0,-.55)}}
 // roots that creep out over the ground from each tree, and vines that hang near them
 {const mb=new MB();for(const t of trees){if(t[8]>WP.treeD)continue;const nr=3+Math.floor(R()*3);for(let q=0;q<nr;q++){let an=rr(0,6.28),px=t[0]+Math.cos(an)*t[2]*.5,pz=t[1]+Math.sin(an)*t[2]*.5;const len=rr(1.6,4.2),pts=[],ns=14;for(let k=0;k<=ns;k++){const u=k/ns;{const rr2=mix(.06,.01,u)*(.6+t[2]*.5);pts.push({p:[px,hAt(px,pz)+.004-rr2*.15,pz],r:rr2})};an+=rr(-.32,.32);px+=Math.cos(an)*len/ns;pz+=Math.sin(an)*len/ns}
   const b0=mb.v.length;tube(mb,pts,5,13,.6,{uRep:1});for(let k=b0;k<mb.v.length;k+=12)mb.v[k+9]=q+t[0]}}
  if(mb.i.length){c.roots=mb.build();setInst(c.roots,new Float32Array([0,0,0,1,0,1,R(),1,0,R(),0,1]),1)}}
 const vine=(x,z,top,low,rank)=>{const L=Math.max(1.2,top-low);const sd=put('vine',x,top,z,L,rr(0,6.28),1/L,R(),rr(.6,1),0,rank,0);const I=c.inst.vine,o=I.length-12;c.lights.push(x,top-L-.05,z,2.2,4+I[o+6]*.999,.42,rank,.06)};
 for(const t of trees){if(R()<.04+.6*W[wAt(t[0],t[1])+1]&&t[8]<=WP.treeD){const a=rr(0,6.28),d=rr(1.2,3),x=t[0]+Math.cos(a)*d,z=t[1]+Math.sin(a)*d;if(Math.abs(x-path(z))>.8)vine(x,z,hAt(x,z)+rr(6,9)*(WP.th||1),hAt(x,z)+rr(1.6,3.2),.35+R()*.65);else{R();R();R()}}}
 const nearTree=(x,z)=>{let m=99;for(const t of trees)m=Math.min(m,Math.hypot(t[0]-x,t[1]-z)-t[2]*.6);return m};
 // the other plants grow in patches, each place favouring its own kinds; then the litter
 for(let k=0;k<260;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z),r1=R(),r2=R(),r3=R(),r4=R(),r5=R(),r6=R();if(W[w+2]<.1||Math.abs(x-path(z))<1.1||vilD(x,z)<.2)continue;const pk=PLANTK[placeAt(x,z,r4).n],wet=W[w+2]<2.4;let tot=0;const wt=pk.map((v,i)=>i===2?(wet?v+3:0):i===3&&wet?v+1:v);for(const v of wt)tot+=v;let q=r1*tot,ty=0;for(let i=0;i<9;i++){q-=wt[i];if(q<=0){ty=i;break}}
  if(vnoise(x*.13+ty*13.7,z*.13,70+ty)<.47||nearTree(x,z)<.3)continue;put(PLANTS[ty],x,hAt(x,z)-(ty===4?.03:0),z,(ty===4?.5+r5*.8:.75+r5*.7)*(1+W[w+1]*.3),r2*6.28,1,r3,1,0,r6,.6+r5*.5)}
 for(let k=0;k<30;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z),a=R(),b=R(),e=R();if(W[w+2]<.15||gard(x,z))continue;c.inst.twig.push(x,hAt(x,z),z,.6+a,b*6.28,1,0,0,0,e,R(),.7+a*.4)}
 for(let k=0;k<34;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z),a=R(),b=R(),e=R();if(W[w+2]<.15||e>placeAt(x,z,a).tk[2]*1.5+.06||gard(x,z))continue;c.inst.cone.push(x,hAt(x,z),z,.8+a*.6,b*6.28,1,0,0,0,e,R(),1)}
 for(let k=0;k<22;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z),a=R(),b=R(),e=R();if(W[w+2]<.15||Math.abs(x-path(z))<.5||gard(x,z))continue;c.inst.leafpile.push(x,hAt(x,z),z,.8+a*1.2,b*6.28,1,0,0,0,e,R(),1)}
 // big mushrooms in families of one colour
 const mush=(x,z,H,kind,hue,rank,lean,lyaw)=>{const w=wAt(x,z);if(W[w+2]<.12||Math.abs(x-path(z))<.45+H*.3||nearTree(x,z)<.15||vilD(x,z)<.3)return false;H*=MH;const y=hAt(x,z);const wsc=rr(.78,1.25)/MH,glow=rr(.55,1);
  const sd=put('m'+kind,x,y,z,H,lyaw,wsc,hue,glow,lean,rank,rr(0,1));const er=LR;if((sd*7.31)%1<.4&&H>.3)c.lights.push(x,y+.1*H,z,.5+H*1.2,2,.5,er,.05);if(R()<.3)put('moth',x,y+H*rr(.5,1.1),z,rr(.03,.05),0,1,hue,1,rr(.4,1.1)*Math.min(2,.6+H),R(),0);const m=MESH['m'+kind],ly=m.ys*H,lx=lean*m.ys*m.ys*H;c.lights.push(x+Math.cos(lyaw)*lx,y+ly*.9,z-Math.sin(lyaw)*lx,.55+H*3.5,hue,glow*Math.min(1.6,.25+H*.8),er,H*m.R*wsc);return true};
 for(let k=0;k<40;k++){let x=x0+rr(0,CS),z=z0+rr(0,CS);const w=wAt(x,z);const pms=placeAt(x,z,.5).ms;const like=.3+W[w]*.4+W[w+1]*.9;const hue=R(),kr=R(),kind=capK(kr),big=Math.pow(R(),2.2),n=1+Math.floor(R()*R()*6),rank0=R()*.75;if(R()>like){for(let q=0;q<n*7;q++)R();continue}
  for(let q=0;q<n;q++){const a=rr(0,6.28),d=q?rr(.25,1.1)*(1+big):0;const sv=WP.sizevar===undefined?.5:WP.sizevar;const H=(q?rr(mix(.6,.2,sv),mix(.9,.8,sv)):1)*(mix(.9,.15,sv)+big*mix(.5,4.6,sv))*(kind===2?.8:1)*(WP.size||1)*pms;mush(x+Math.cos(a)*d,z+Math.sin(a)*d,H,(R()<.8||WP.cap)?(R(),kind):capK(R()),hue+rr(-.04,.04),q?Math.min(1,rank0+R()*.4):rank0,rr(0,.35),a+rr(-.5,.5))}}
 // carpets of little ones
 for(let k=0;k<32;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z);const hue=R(),kind=capK(R()),n=4+Math.floor(R()*9),rank=R();if(R()>.25+W[w]*.5+W[w+1]){for(let q=0;q<n*6;q++)R();continue}
  let any=false;for(let q=0;q<n;q++){const a=rr(0,6.28),d=rr(0,.55);const px=x+Math.cos(a)*d,pz=z+Math.sin(a)*d,w2=wAt(px,pz);const H=rr(.06,.2);if(W[w2+2]<.05||Math.abs(px-path(pz))<.3){R();R();R();continue}
   put('m'+kind,px,hAt(px,pz),pz,H*MH,a,rr(.8,1.3)/MH,hue,rr(.6,1),rr(0,.5),rank,R());any=true}
  if(any)c.lights.push(x,hAt(x,z)+.22,z,1.5,hue,.3,LR,.2)}
 // more families for the top of the Mushrooms fader: their ranks lie above 1, so they only show past where it used to stop
 {const R3=rng(Math.floor(ih(cx,cz,555)*4e9)+7),r3=(a,b)=>a+(b-a)*R3();
  for(let k=0;k<70;k++){const x=x0+r3(0,CS),z=z0+r3(0,CS),w=wAt(x,z),pms=placeAt(x,z,.5).ms,like=.35+W[w]*.4+W[w+1]*.9,hue=R3(),kr=R3(),kind=capK(kr),big=Math.pow(R3(),2.6),n=1+Math.floor(R3()*5),rank0=1.02+R3()*1.1,ok=R3()<=like;
   for(let q=0;q<n;q++){const a=r3(0,6.28),d=q?r3(.25,1.1)*(1+big):0,H0=(q?r3(.3,.8):1)*(.16+big*2.4)*(WP.size||1)*pms,wsc=r3(.78,1.25)/MH,glow=r3(.55,1),lean=r3(0,.35),lyaw=a+r3(-.5,.5),sd=R3(),tint=R3(),hu=hue+r3(-.04,.04);
    const px=x+Math.cos(a)*d,pz=z+Math.sin(a)*d,w2=wAt(px,pz);if(!ok||W[w2+2]<.12||Math.abs(px-path(pz))<.45+H0*.3||nearTree(px,pz)<.15||vilD(px,pz)<.3||gard(px,pz))continue;
    const H=H0*MH,y=hAt(px,pz),m=MESH['m'+kind],ly=m.ys*H,lx=lean*m.ys*m.ys*H;c.inst['m'+kind].push(px,y,pz,H,lyaw,wsc,hu,glow,lean,sd,rank0,tint);
    if(H>.3||sd<.35)c.lights.push(px+Math.cos(lyaw)*lx,y+ly*.9,pz-Math.sin(lyaw)*lx,.55+H*3.5,hu,glow*Math.min(1.6,.25+H*.8),rank0,H*m.R*wsc)}}}
 // undergrowth
 for(let k=0;k<160;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z);if(W[w+2]<.1||Math.abs(x-path(z))<1.25||R()>.2+W[w]*.6+W[w+1]*.9||vilD(x,z)<.2)continue;put('fern',x,hAt(x,z),z,rr(.7,1.5)*(1+W[w+1]*.5),rr(0,6.28),1,0,0,0,R(),rr(.7,1.15))}
 for(let k=0;k<26;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z);if(W[w+2]<.2||Math.abs(x-path(z))<1.5||R()>.35+W[w+1]||vilD(x,z)<.4)continue;put('shrub',x,hAt(x,z),z,rr(.8,1.7),rr(0,6.28),1,0,0,0,R(),rr(.7,1.1))}
 for(let k=0;k<32;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z),sc=(Math.pow(R(),2.5)*.9+.12)*placeAt(x,z,.5).rs;if(Math.abs(x-path(z))<.5+sc||vilD(x,z)<sc)continue;put(['rock','rock2','rock3','rock4'][Math.floor(R()*4)],x,hAt(x,z)-sc*.12,z,sc,rr(0,6.28),rr(.8,1.2),0,0,0,R(),rr(.7,1.1))}
 for(let k=0;k<5;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z);if(W[w+2]<1||Math.abs(x-path(z))<2.8||nearTree(x,z)<1.2||vilD(x,z)<1.5)continue;const st2=R()<.4;const cov=!st2&&R2()<WP.clog*.5&&!gard(x,z),lby=hAt(x,z)-.03,lsc=cov?rr(1.35,1.8):rr(.8,1.25),lyaw=rr(0,6.28);put(st2?'stump':'log',x,lby,z,lsc,lyaw,1,0,0,0,R(),rr(.8,1.1));
  if(cov){const m=MESH.log,cy=Math.cos(lyaw),sy=Math.sin(lyaw),hue=R2(),n=70+Math.floor(R2()*50),kd=Math.floor(R2()*8),bk=Math.floor(R2()*4);
   for(let k=0;k<n;k++){const tt=r2(.03,.97),o=m.pt(tt),ph=r2(-2.1,2.1),top=Math.abs(ph)<.75,rr3=o.r*(top?.9:.95);const lx=o.p[0],ly=o.p[1]+rr3*Math.cos(ph),lz=o.p[2]+rr3*Math.sin(ph);
    const X=x+(cy*lx+sy*lz)*lsc,Z=z+(-sy*lx+cy*lz)*lsc,Y=lby+ly*lsc,hh=(hue+r2(-.04,.04)+1)%1;
    if(top)put2('m'+(R2()<.7?kd:Math.floor(R2()*8)),X,Y,Z,r2(.1,.3)*(.6+.8*R2()*R2()),r2(0,6.28),hh,r2(.6,.95));
    else{const sg=ph>0?1:-1,wa=Math.atan2(cy*sg,sy*sg)+r2(-.5,.5);put2('b'+(R2()<.6?bk:Math.floor(R2()*4)),X,Y,Z,r2(.08,.2),1.5708-wa,hh,r2(.6,.95))}}
   for(const tt of[.2,.5,.8]){const o=m.pt(tt);c.lights.push(x+(cy*o.p[0]+sy*o.p[2])*lsc,lby+(o.p[1]+o.r+.3)*lsc,z+(-sy*o.p[0]+cy*o.p[2])*lsc,3.4,hue,.5,0,-.4)}}

  if(!st2){const hue=R();for(let q=0;q<7;q++){const a=rr(0,6.28),px=x+Math.cos(a)*rr(.3,1.6),pz=z+Math.sin(a)*rr(.2,.5);if(W[wAt(px,pz)+2]>.1)put('m'+capK((q+.5)/8),px,hAt(px,pz),pz,rr(.08,.28),a,1,hue,.8,rr(0,.4),R(),R())}c.lights.push(x,hAt(x,z)+.35,z,1.8,hue,.35,R(),.2)}}
 for(let k=0;k<40;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z),hue=R(),rank=R();if(R()>.4+W[w]*.7+W[w+1])continue;for(let q=0;q<12;q++){const px=x+rr(-.8,.8),pz=z+rr(-.8,.8),w2=wAt(px,pz);if(W[w2+2]<.08||W[w2+3]>.3)continue;put('flower',px,hAt(px,pz),pz,rr(.14,.34),rr(0,6.28),1,hue,rr(.4,1),0,rank,R())}if(R()<.6)put('bfly',x,hAt(x,z)+rr(.35,1.2),z,rr(.05,.08),0,1,R(),1,rr(.8,2.2),R(),0)}
 // rock outcrops well off the path
 for(let k=0;k<2;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),sc=rr(1.8,3.4)*placeAt(x,z,.5).rs,w=wAt(x,z);if(R()>.45||Math.abs(x-path(z))<4.5+sc||W[w+2]<2+sc||lmHit(x,z,8))continue;put(['rock','rock2','rock3','rock4'][Math.floor(R()*4)],x,hAt(x,z)-sc*.3,z,sc,rr(0,6.28),rr(.8,1.2),0,0,0,R()*.6,rr(.7,1.05))}
 // the path: boardwalk over ponds, lakes and marsh, stepping stones over creeks, stone steps on rises
 for(let zi=Math.ceil(z0);zi<z0+CS;zi++){const z=zi+.5,x=path(z);if(x<x0||x>=x0+CS)continue;const g=height(x,z);let wn=null,dn=99;const sq=Math.floor(z/SEG);for(let s=sq-2;s<=sq+2;s++){const w=waterSeg(s);if(!w.on)continue;const d=w.dist(x,z);if(d<dn){dn=d;wn=w}}
  const yw=Math.atan2(path(z+.5)-path(z-.5),1),h1=(zi*.618)%1,h2=(zi*.371)%1;
  const dk=deckY(z);
  if(dk>-1e8){const da=deckY(z+.5),db=deckY(z-.5),over=wn&&wn.pool&&Math.abs(z-wn.zc)<2.6;c.inst[over?'bridgeA':'bridge'].push(x,dk,z,1,yw,1,0,1,da>-1e8&&db>-1e8?da-db:0,h1,0,.8+h2*.3);
   if(wn&&wn.pool&&zi===Math.floor(wn.zc)){const zc=wn.zc,xc=path(zc),ya=Math.atan2(path(zc+.5)-path(zc-.5),1);c.inst.pier.push(xc,deckY(zc),zc,1,ya,1,0,1,0,h1,0,.85+h2*.25);
    for(const e of[-6.2,6.2])for(const sd of[-1,1]){const zz=zc+e,yy=Math.atan2(path(zz+.5)-path(zz-.5),1),lx=path(zz)+sd*.86*Math.cos(yy),lz=zz-sd*.86*Math.sin(yy),ly=deckY(zz)+.37;put('lantern',lx,ly,lz,.2,0,1,0,1,0,0,0);c.lights.push(lx,ly+.25,lz,4.2,3,.8,0,.15)}}}
  else if(wn&&dn<1.6&&(wn.pond||wn.big)){const py=Math.max(g+.06,wn.wl+.12-Math.max(0,dn)*.2);put('plank',x,py,z,1,yw,1,0,0,0,0,.75+h1*.3);if(wn.big===4&&dn<-1&&zi%8===0){const sd=(zi/8)%2?1:-1,lx=x+sd*.44*Math.cos(yw),lz=z-sd*.44*Math.sin(yw);put('lantern',lx,py+.03,lz,.3,0,1,0,1,0,0,0);c.lights.push(lx,py+.25,lz,3.4,3,.75,0,.15)}}
  else if(wn&&dn<.8){put('stone',x+(zi%2?.2:-.2)+(h1-.5)*.15,wn.wl+.06+h2*.03,z+(h2-.5)*.2,.3+h1*.12,h1*6.28,.9+h2*.3,0,0,0,0,.8+h2*.3)}
  else if(dn>2.5){const sl=Math.abs(height(path(z+1),z+1)-height(path(z-1),z-1))*.5;if(sl>.2&&!gardT(z))put('stone',x+(h1-.5)*.3,g+.03,z,.5+h2*.15,yw+(h1-.5)*.3,1.5+h1*.5,0,0,0,0,.75+h2*.3)}
  // strings of bulbs on slim posts over bridges and some boardwalks: a pair of posts every 6 m, strings along both sides and one across
  {const onB=dk>-1e8,onW=!onB&&wn&&dn<1.6&&(wn.pond||wn.big)&&ih(Math.floor(wn.zc),7,1101)<.6;if((onB||onW)&&((zi%6)+6)%6===0){const hw=onB?.86:.5,by=onB?dk+.3:Math.max(g+.06,wn.wl+.12-Math.max(0,dn)*.2),cy=Math.cos(yw),sy=Math.sin(yw);
    const z2=z+6,x2=path(z2),dk2=deckY(z2),ok2=onB?dk2>-1e8:wn.dist(x2,z2)<1.6,yw2=Math.atan2(path(z2+.5)-path(z2-.5),1),by2=onB?dk2+.3:Math.max(height(x2,z2)+.06,wn.wl+.12-Math.max(0,wn.dist(x2,z2))*.2),col=ih(zi,1,1102)<.6?.2:.8;
    for(const sd of[-1,1]){const lx=x+sd*hw*cy,lz=z-sd*hw*sy;c.inst.bpost.push(lx,by,lz,1,yw,1,0,0,0,h1,0,.8+h2*.2);
     if(ok2){const ex=x2+sd*hw*Math.cos(yw2),ez=z2-sd*hw*Math.sin(yw2),dd=Math.hypot(ex-lx,ez-lz);c.inst[sd>0?'strs':'strs2'].push(lx,by+2.38,lz,dd/6,Math.atan2(-(ez-lz),ex-lx),1,col,1,(by2-by)/dd,h1,0,1)}}
    if(ok2){const sd=(zi/6)%2?1:-1,lx=x+sd*hw*cy,lz=z-sd*hw*sy,ex=x2-sd*hw*Math.cos(yw2),ez=z2+sd*hw*Math.sin(yw2),dd=Math.hypot(ex-lx,ez-lz);c.inst.strs.push(lx,by+2.38,lz,dd/6,Math.atan2(-(ez-lz),ex-lx),1,col,1,(by2-by)/dd,h2,0,1);c.lights.push((x+x2)/2,(by+by2)/2+1.9,z+3,5.5,3,.6,0,.15)}}}
  if(isP(z,7)&&dn>.6){ // village: paved way, small lights at its edge, lamp posts with strings of bulbs between them
   for(let q=0;q<7;q++){const px=x+(ih(zi,q,881)-.5)*2.8,pz=z+(ih(zi,q,882)-.5)*1.1;c.inst[q%2?'paver':'paver2'].push(px,height(px,pz)+.025,pz,.27+ih(zi,q,883)*.2,ih(zi,q,884)*6.28,1,0,0,0,ih(zi,q,885),0,.75+ih(zi,q,886)*.4)}
   const vs=Math.floor(ih(Math.floor(zi/36),3,1201)*4)%4,warm=WP.theme>.25;   // the lights change every 36 m: posts with long strings, short posts with strings, pairs of posts, low lights only
   if(vs===3){if(zi%2===0)for(const sd of[-1,1]){const lx=x+sd*1.6,ly=height(lx,z);put('lantern',lx,ly,z,.13,0,1,0,1,0,0,0);c.lights.push(lx,ly+.2,z,1.9,3,.55,0,.1)}}
   else if(zi%3===0){const sd=(zi/3)%2?1:-1,lx=x+sd*1.6,ly=height(lx,z);put('lantern',lx,ly,z,.13,0,1,0,1,0,0,0);c.lights.push(lx,ly+.2,z,1.9,3,.55,0,.1)}
   if(vs===0&&zi%12===0){const sd=(zi/12)%2?1:-1,lx=x+sd*1.95,ly=height(lx,z);c.inst.lamppost.push(lx,ly,z,1,sd>0?3.14159:0,1,0,1,0,h1,0,1);c.lights.push(lx-sd*.65,ly+2.5,z,7,3,.95,0,.15);
    const z2=z+12;if(isP(z2,7)){const ex=path(z2)-sd*1.95,ey=height(ex,z2)+3,sy=ly+3,dd=Math.hypot(ex-lx,z2-z);c.inst[h1<.5?'string':'string2'].push(lx,sy,z,dd/12,Math.atan2(-(z2-z),ex-lx),1,warm||h2>=.6?.8:.2,1,(ey-sy)/dd,h1,0,1);c.lights.push((lx+ex)/2,(sy+ey)/2-1,(z+z2)/2,5,3,.5,0,.15)}}
   if(vs===1&&zi%6===0){const sd=(zi/6)%2?1:-1,lx=x+sd*1.9,ly=height(lx,z);c.inst.bpost.push(lx,ly,z,1,0,1,0,0,0,h1,0,.9);
    const z2=z+6;if(isP(z2,7)){const ex=path(z2)-sd*1.9,ey=height(ex,z2),dd=Math.hypot(ex-lx,z2-z);c.inst[sd>0?'strs':'strs2'].push(lx,ly+2.38,z,dd/6,Math.atan2(-(z2-z),ex-lx),1,warm||h2>=.5?.8:.2,1,(ey-ly)/dd,h1,0,1);c.lights.push((lx+ex)/2,(ly+ey)/2+1.9,z+3,5.5,3,.6,0,.15)}}
   if(vs===2&&zi%10===0)for(const sd of[-1,1]){const lx=x+sd*2,ly=height(lx,z);c.inst.lamppost.push(lx,ly,z,1,sd>0?3.14159:0,1,0,1,0,h1,0,1);c.lights.push(lx-sd*.65,ly+2.5,z,7,3,.95,0,.15)}
   // small tidy plants in a border along both sides of the way, the kind changing every few metres
   for(let q=0;q<4;q++){const sd=q%2?1:-1,px=x+sd*(2.2+ih(zi,q,1211)*.45),pz=z+(q>>1)*.5+(ih(zi,q,1212)-.5)*.2;if(vilD(px,pz)<.7)continue;const bk=Math.floor(ih(Math.floor((zi+sd*3)/7),sd+2,1213)*4)%4,a=ih(zi,q,1214),ty=bk===0?'cushion':bk===1?'flower':bk===2?'hosta':'grass2';
    c.inst[ty].push(px,height(px,pz)-(bk===0?.03:0),pz,bk===0?.32+a*.16:bk===1?.5+a*.2:bk===2?.34+a*.12:.55+a*.2,ih(zi,q,1215)*6.28,1,ih(Math.floor((zi+sd*3)/7),sd+2,1216),1,0,ih(zi,q,1217),a*.5,.7+a*.4)}
   // a few larger trees set at chosen spots beside the way, each with a lantern hung from it
   if(zi%18===9){const sd=ih(zi,1,1221)<.5?-1:1,tx=x+sd*(5+ih(zi,2,1221)*2.5),tz=z+(ih(zi,3,1221)-.5)*4;if(vilD(tx,tz)>3&&!lmHit(tx,tz,7.5)&&dn>9){const kind=ih(zi,4,1221)<.7?3:4,ty=height(tx,tz)-.05;
     c.inst['t'+kind+'abcd'[Math.floor(ih(zi,5,1221)*4)%4]].push(tx,ty,tz,(1.25+ih(zi,6,1221)*.3)*(WP.th||1),ih(zi,7,1221)*6.28,1,kind,0,0,ih(zi,8,1221),0,.85+ih(zi,9,1221)*.25);
     const hx=tx-sd*1.5,hz=tz+(ih(zi,10,1221)-.5)*1.6,hy=height(hx,hz)+2.5;c.inst.hlamp.push(hx,hy,hz,1.2,ih(zi,11,1221)*6.28,1,0,1,0,ih(zi,12,1221),0,1);c.lights.push(hx,hy+.3,hz,4.8,3,.65,0,.2)}}}
  {const gt=dn>.6?gardT(z):null;if(gt){ // gardens: terraces, each one kind of garden with its own beds, a flight of timber steps and planted walls between them
   const ui=Math.floor(gt.u),gk=gkind(gt),key=gt.key,fl=gt.k<gt.kmax,flat=gt.u<gt.fl-.3,
    F=(ty,px,pz,sc,hue,gl,sdh,tint)=>{const hh=height(px,pz);if(H_wd<.5||Math.abs(px-path(pz))<1.45)return;if(ty==='flower'){ty=sdh<.5?'gclump':'gclump2';sc*=1.7}c.inst[ty].push(px,hh-(ty==='cushion'?.03:0),pz,sc,sdh*6.28,1,hue,gl,0,sdh,0,tint)},
    ARCH=(za,q)=>{const xa=path(za),ga=height(xa,za),ya=Math.atan2(path(za+.5)-path(za-.5),1),hv=ih(key,q,1341);if(H_wd<.5)return;c.inst.garch.push(xa,ga,za,1,ya,1,0,1,0,hv,0,1);c.inst[hv<.5?'gvine':'gvine2'].push(xa,ga,za,1,ya+(ih(key,q,1342)<.5?0:3.14159),1,ih(key,5,1343)+(hv-.5)*.1,.2,0,hv,0,.75+hv*.4);return[xa,ga,ya,hv]};
   // the edge of the gravel: brick, a low box hedge, or clipped cushions
   if(!(fl&&gt.u>=gt.fl)){const es=gk===2||gk===3?1:gk===1||gk===6?2:0;for(const sd of[-1,1]){const px=x+sd*(es===1?1.45:1.31),hh=height(px,z);if(H_wd<.5)continue;
     if(es===0)c.inst.kerb.push(px,hh,z,1,yw+1.5708,1,0,0,0,h1,0,.8+h2*.3);else if(es===1)c.inst.hedge.push(px,hh-.02,z,1,yw+1.5708,1,0,0,0,ih(zi,sd+2,1303),0,.8+h2*.3);else for(let q=0;q<2;q++)c.inst.cushion.push(px+(ih(zi,q+sd*3,1304)-.5)*.1,hh-.03,z+q*.5,.3+ih(zi,q+sd*3,1305)*.08,ih(zi,q,1306)*6.28,1,0,1,0,ih(zi,q+sd*3,1306),0,.8)}}
   // little solar lamps in the ground beside the path
   if(ih(zi,1,1421)<.7){const sd=zi%2?1:-1,pz=z+(ih(zi,2,1421)-.5)*.6,px=path(pz)+sd*(1.6+ih(zi,3,1421)*.12),hh=height(px,pz);if(H_wd>.5){c.inst.solar.push(px,hh,pz,.85+ih(zi,4,1421)*.3,0,1,0,1,0,ih(zi,5,1421),0,1);c.lights.push(px,hh+.3,pz,1.5,3,.42,0,.04)}}
   if(ui===0&&key%2===0){const sd=gt.k%4?1:-1,lx=x+sd*1.9,ly=height(lx,z);c.inst.lamppost.push(lx,ly,z,1,sd>0?3.14159:0,1,0,1,0,h1,0,1);c.lights.push(lx-sd*.65,ly+2.5,z,6,3,.8,0,.15)}
   // archways over the path where a terrace begins and at the head of its steps
   if(ui===0&&gk!==3){if(ih(key,5,1345)<.8){const a=ARCH(gt.z0+.7,11);if(a)c.lights.push(a[0],a[1]+2.3,gt.z0+.7,4.2,3,.45,0,.15)}if(fl&&ih(key,6,1345)<.6){const a=ARCH(gt.z0+gt.fl-.45,12);if(a)c.lights.push(a[0],a[1]+2.3,gt.z0+gt.fl-.45,4.2,3,.45,0,.15)}}
   // the flight of steps, and beside it the timber walls with a planted strip above each
   if(fl&&ui===GTL-1){const zt=gt.z0+gt.fl-.1,y0=height(path(zt),zt);for(let q=0;q<gt.n;q++){const zc=gt.z0+gt.fl+(q+.5)*GSR,xc=path(zc);c.inst.gstep.push(xc,height(xc,zc)+GSH*.5+.015,zc,1,Math.atan2(path(zc+.5)-path(zc-.5),1),1,0,0,0,ih(key,q,1380),0,.8+ih(key,q,1381)*.3)}
    for(const sd of[-1,1])for(const e of[0,1]){const tz=gt.z0+(e?GTL+.25:gt.fl-.3),tx=path(tz)+sd*1.9;c.inst[ih(key,sd+e*4,1382)<.5?'topi1':'topi0'].push(tx,height(tx,tz)-.02,tz,.8+ih(key,sd+e*4,1383)*.3,0,1,0,0,0,ih(key,sd+e*4,1384),0,.9)}
    for(let j=0;j<gt.T;j++){const uj=gtierU(gt,j),zc=gt.z0+uj+.18,zt2=gt.z0+uj-.35,xc=path(zc),z1=gt.z0+(j?gtierU(gt,j-1)+.35:gt.fl-.8),zw=Math.max(.2,zt2+.1-z1);
     for(const sd of[-1,1])for(let m=0;m<12;m++){const px=xc+sd*(1.85+m),yt=height(px,zt2);if(H_wd<.5)continue;c.inst.gwall.push(px,yt+.05,zc,1,sd>0?0:3.14159,1,0,0,0,ih(key,m+sd*20+j*50,1385),0,.75+ih(key,m+sd*20+j*50,1386)*.35);
      const ck=ih(key,Math.floor(m/2)+sd*9+j*30,1387),ch=ih(key,Math.floor(m/2)+sd*9+j*30,1388);for(let q=0;q<5;q++){const n=m*5+q+sd*70+j*150,a=ih(key,n,1389),qx=px+(ih(key,n,1390)-.5),qz=z1+ih(key,n,1391)*zw;
       F(ck<.3?'flower':ck<.45?'hosta':ck<.6?'grass3':ck<.75?'cushion':ck<.88?'foxglove':'fern',qx,qz,ck<.3?.5+a*.25:ck<.45?.5+a*.2:ck<.6?.7+a*.3:ck<.75?.35+a*.2:ck<.88?.8+a*.3:.7+a*.3,ch,.3,a,.75+a*.4)}}}}
   // the beds of this terrace, each planted when the walk reaches its row
   for(const b of gbeds(gt)){if(Math.floor(b.z-gt.z0)!==ui)continue;const bx=path(b.z)+b.off,bk=key*8+b.id,sg=b.off>0?1:-1,ar=3.14159*b.rx*b.rz,n=Math.min(280,Math.floor(ar*(b.st===4?5:b.st===9?1.2:14)));
    for(let q=0;q<n;q++){const a=ih(bk,q,1371)*6.2832,rr=Math.sqrt(ih(bk,q,1372))*.92,px=bx+Math.cos(a)*rr*b.rx,pz=b.z+Math.sin(a)*rr*b.rz,tall=b.sq?sat(.5+(px-bx)*sg/(2*b.rx)):1-rr,cl=Math.floor(a*.8)+Math.floor(rr*2.5)*7,ch=ih(bk,cl,1373),ck=ih(bk,cl,1374),v=ih(bk,q,1375);let ty,sc,hue=ch;
     if(b.st===0){if(tall<.3){ty=ck<.4?'cushion':'flower';sc=ck<.4?.3+v*.15:.45+v*.2}else if(tall<.65){ty=ck<.3?'hosta':ck<.75?'flower':'grass2';sc=ck<.3?.5+v*.2:ck<.75?.65+v*.25:.9+v*.3}else{ty=ck<.35?'foxglove':ck<.6?'grass4':ck<.8?'fiddle':'bigleaf';sc=ck<.35?.85+v*.4:ck<.6?.8+v*.3:.9+v*.2}}
     else if(b.st===1){ty='flower';sc=.5+tall*.3+v*.12;hue=b.hue+(ck<.3?.5:0)+(v-.5)*.05}
     else if(b.st===2){ty=tall<.4?'hosta':tall<.7?(ck<.5?'fern':'fiddle'):'bigleaf';sc=tall<.4?.5+v*.25:.75+v*.35}
     else if(b.st===3){ty=ck<.55?(ck<.3?'grass3':'grass5'):ck<.82?'cushion':'flower';sc=ck<.55?.7+tall*.5+v*.3:ck<.82?.5+v*.45:.55+v*.2}
     else if(b.st===4){if(tall>.55)continue;ty=ck<.35?'hosta':ck<.6?'fern':ck<.8?'grass4':'flower';sc=ck<.35?.55+v*.25:ck<.6?.8+v*.3:ck<.8?.8+v*.3:.6+v*.2}
     else{ty=ck<.5?'cushion':'grass3';sc=ck<.5?.7+v*1.1:.7+v*.3}
     F(ty,px,pz,sc,hue,ty==='flower'||ty==='foxglove'?.3:0,v,.72+v*.4)}
    // accents set on purpose: clipped balls and cones, flowering shrubs, a rock or two
    const na=b.st===4?5:b.st===9?4:b.sq?3:b.st===1||b.st===3?1:ih(bk,1,1376)<.5?1:0;for(let q=0;q<na;q++){const ax=b.sq?bx+sg*b.rx*(b.st===4?.25+ih(bk,q,1377)*.5:.45):bx+(na>1?(ih(bk,q,1377)-.5)*b.rx:0),az=b.sq||na>1?b.z+((q+.5)/na-.5)*1.7*b.rz+(ih(bk,q,1378)-.5)*.4:b.z,ak=ih(bk,q,1379),hh=height(ax,az);if(H_wd<.5)continue;
     if(b.st===4)c.inst[ak<.5?'rhod':'rhod2'].push(ax,hh-.03,az,.85+ih(bk,q,1392)*.75,ak*6.28,1,b.hue+(ih(bk,q,1393)<.3?.45:0),.25,0,ak,0,.8+ak*.3);
     else if(b.st===9){c.inst[ak<.5?'rock':'rock2'].push(ax,hh+.1,az,.45+ih(bk,q,1392)*.5,ak*6.28,1,0,0,0,ak,0,.8+ak*.3);if(q===0){c.inst.sapling.push(ax+1.1,height(ax+1.1,az+.8),az+.8,2.3,ak*6.28,1,0,0,0,ak,0,1);put('lantern',ax-1.3,height(ax-1.3,az-.6),az-.6,.24,0,1,0,1,0,0,0);c.lights.push(ax-1.3,hh+.3,az-.6,2.6,3,.55,0,.12)}}
     else c.inst[ak<.4?'topi0':ak<.7?'topi1':ak<.85?'topi2':(ak<.93?'rhod':'rhod2')].push(ax,hh-.02,az,ak<.85?.75+ih(bk,q,1392)*.5:.6+ih(bk,q,1392)*.3,ak*6.28,1,b.hue,.25,0,ak,0,.9)}
    // the edge of the bed: small stones, clipped cushions, or none
    if(b.ed<2&&b.st!==9){const ne=Math.ceil(6.2832*Math.sqrt((b.rx*b.rx+b.rz*b.rz)/2)/(b.ed?.42:.3));for(let q=0;q<ne;q++){const a=q/ne*6.2832,ca=Math.cos(a),sa=Math.sin(a),ex=b.sq?Math.sign(ca)*Math.sqrt(Math.abs(ca)):ca,ez=b.sq?Math.sign(sa)*Math.sqrt(Math.abs(sa)):sa,px=bx+ex*b.rx*1.03,pz=b.z+ez*b.rz*1.03,hh=height(px,pz),v=ih(bk,q,1394);if(H_wd<.5||Math.abs(px-path(pz))<1.42)continue;
      if(b.ed===0)c.inst.stone.push(px,hh+.05+v*.02,pz,.11+v*.06,v*6.28,.9+v*.3,0,0,0,0,0,.85+v*.4);else c.inst.cushion.push(px,hh-.03,pz,.24+v*.07,v*6.28,1,0,1,0,v,0,.8)}}
    if(b.st===2&&ih(bk,2,1395)<.6){const mh=ih(bk,3,1395),mx=bx+b.rx*.4,mz=b.z-b.rz*.3;for(let q=0;q<5;q++){const px=mx+(ih(bk,q,1396)-.5)*.5,pz=mz+(ih(bk,q,1397)-.5)*.5;c.inst['m'+capK(ih(bk,4,1395))].push(px,height(px,pz),pz,.07+ih(bk,q,1398)*.06,ih(bk,q,1399)*6.28,1,mh,.7,0,ih(bk,q,1400),.3,.5)}c.lights.push(mx,height(mx,mz)+.12,mz,1.1,mh,.3,.3,.03)}}
   // what each kind adds beyond its beds
   if(gk===1&&flat)for(const sd of[-1,1])for(let b=0;b<3;b++)for(let q=0;q<4;q++){const n=q+b*4+sd*20,o=2.4+b*1.5+.6*Math.sin(z*.3+b*1.7+sd+key),px=x+sd*(o+(ih(zi,n,1311)-.5)*.5),pz=z+(q+ih(zi,n,1312))/4;F('flower',px,pz,.55+ih(zi,n,1313)*.25,ih(key,b+sd*5,1302),.3,ih(zi,n,1314),.8)}   // ribbons of one colour each
   if(gk===2){if(flat&&ui%2===1)for(const sd of[-1,1]){const px=x+sd*2.3;c.inst[ih(key,3,1331)<.5?'topi0':'topi1'].push(px,height(px,z)-.02,z,.85,0,1,0,0,0,ih(zi,sd+2,1332),0,.9)}
    if(ui===2){const sd=gt.k%2?-1:1,bx=x+sd*2.1;c.inst.bench.push(bx,height(bx,z),z,1,yw+(sd>0?-1.5708:1.5708),1,0,0,0,h1,0,1)}}
   if(gk===3&&ui+.6<gt.fl){const za=gt.z0+ui+.6,a=ARCH(za,ui);if(a){if(ui+1.6<gt.fl)c.inst[a[3]<.5?'gvspan2':'gvspan'].push(a[0],a[1],za,1,a[2],1,ih(key,5,1343),.2,0,a[3],0,.75+a[3]*.4);if(ui%3===0)c.lights.push(a[0],a[1]+2.3,za,4.2,3,.45,0,.15)}}   // a tunnel of arches under leaves and roses, vines strung from one to the next
   if(gk===4){if(ui===1||ui===4){const sd=ui===1?1:-1,lx=x+sd*1.9,ly=height(lx,z);c.inst.bpost.push(lx,ly,z,1,0,1,0,0,0,h1,0,.9);if(ui===1){const z2=z+3,ex=path(z2)-sd*1.9,ey=height(ex,z2),dd=Math.hypot(ex-lx,z2-z);c.inst.strs.push(lx,ly+2.38,z,dd/6,Math.atan2(-(z2-z),ex-lx),1,.8,1,(ey-ly)/dd,h1,0,1);c.lights.push((lx+ex)/2,(ly+ey)/2+1.9,z+1.5,4.5,3,.45,0,.15)}}
    if(ui===2){const b=gbeds(gt)[0],tx=path(b.z)+b.off,tz=b.z,kind=ih(key,4,1351)<.6?3:4;c.inst['t'+kind+'abcd'[Math.floor(ih(key,5,1351)*4)%4]].push(tx,height(tx,tz)-.05,tz,(1.1+ih(key,6,1351)*.3)*(WP.th||1),ih(key,7,1351)*6.28,1,kind,0,0,ih(key,8,1351),0,.9);
     const sd=b.off>0?-1:1,bx=x+sd*2.1;c.inst.bench.push(bx,height(bx,z),z,1,yw+(sd>0?-1.5708:1.5708),1,0,0,0,h1,0,1)}}
   if(gk===7&&ui===2){const sd=gt.k%2?-1:1,bx=x+sd*2.1;c.inst.bench.push(bx,height(bx,z),z,1,yw+(sd>0?-1.5708:1.5708),1,0,0,0,h1,0,1)}}}
  if(placeW(z,9)>.5&&dn>1){ // tree tunnel: trunks that lean in from both banks and close overhead, leaves on the lane, a lantern now and then
   for(const sd of[-1,1]){const hq=ih(zi,sd+2,991);if(hq>.8)continue;const dp=3.1+ih(zi,sd+2,992)*1.3,bx=x+sd*dp,bz=z+(ih(zi,sd+2,993)-.5)*.9,by=height(bx,bz);if(H_wd<.8)continue;c.inst[hq<.4?'tarch':'tarch2'].push(bx,by-.25,bz,(dp+1.4)/5.3*(.95+ih(zi,sd+2,994)*.25),(sd>0?3.14159:0)+yw+(ih(zi,sd+2,995)-.5)*.5,1,0,0,0,hq,ih(zi,sd+2,996)*.8,.6+hq*.6)}
   for(let q=0;q<2;q++){const px=x+(ih(zi,q,997)-.5)*2.6,pz=z+ih(zi,q,998);c.inst.leafpile.push(px,height(px,pz),pz,.9+ih(zi,q,999)*1.3,ih(zi,q,996)*6.28,1,0,0,0,ih(zi,q,995),ih(zi,q,994)*.7,1)}
   for(let q=0;q<4;q++){const sd=q%2?1:-1,hq=ih(zi,q,981);if(hq>.75)continue;   // small mushrooms along both sides of the lane, in runs of one colour
    const px=x+sd*(.75+ih(zi,q,982)*1.5),pz=z+ih(zi,q,983)-.5,H=(.08+ih(zi,q,984)*ih(zi,q,985)*.5)*MH,kind=capK(ih(zi,q,986)),hue=(ih(Math.floor(zi/6),sd+2,987)+ih(zi,q,988)*.08)%1,y=height(px,pz),wsc=(.8+ih(zi,q,989)*.5)/MH,glow=.6+ih(zi,q,990)*.4,rank=hq*.9;
    c.inst['m'+kind].push(px,y,pz,H,ih(zi,q,979)*6.28,wsc,hue,glow,ih(zi,q,978)*.4,ih(zi,q,977),rank,ih(zi,q,976));
    if(hq<.3){const m=MESH['m'+kind];c.lights.push(px,y+m.ys*H*.9,pz,.55+H*3.5,hue,glow*Math.min(1.6,.25+H*.8),rank,H*m.R*wsc)}}
   if(zi%3===0)c.inst[h1<.5?'tvault':'tvault2'].push(x,g,z,.95+h2*.15,yw+(h1-.5)*.2,1,0,0,0,h1,0,.6+h2*.5);
   if(zi%9===0){const lx=x+(h1<.5?-1:1)*(1.1+h2*.5),ly=g+3.4+h2*.5;c.inst.hlamp.push(lx,ly,z,1.5,h1*6.28,1,0,1,0,h1,0,1);c.lights.push(lx,ly+.3,z,7.5,3,.8,0,.2)}}
  if(WP.ench&&dn>1&&placeW(z,9)<=.5){ // enchanted: mushrooms keep to both sides of the path, small ones at its edge and taller ones behind them
   const kt=Math.floor(z/22),inT=Math.abs(z-kt*22-11)<4.6&&isP(kt*22+11,11);
   for(let q=0;q<8;q++){const sd=q%2?1:-1,hq=ih(zi,q,1001);if(hq>.88)continue;const far=ih(zi,q,1002),tall=q>=6&&hq<.22;if(tall&&inT)continue;
    const px=x+sd*(tall?2.1+far*1.6:.8+far*far*1.7),pz=z+ih(zi,q,1003)-.5,y=height(px,pz);if(H_wd<(isP(z,12)?3.2:.3))continue;
    const H=(tall?.7+ih(zi,q,1004)*1.1:.1+ih(zi,q,1004)*ih(zi,q,1005)*.7)*MH,kind=capK(ih(zi,q,1006)),hue=(ih(Math.floor(zi/5),sd+2,1007)+ih(zi,q,1008)*.12)%1,wsc=(.8+ih(zi,q,1009)*.5)/MH,glow=.6+ih(zi,q,1010)*.4,rank=hq*.9;
    c.inst['m'+kind].push(px,y,pz,H,ih(zi,q,1011)*6.28,wsc,hue,glow,ih(zi,q,1012)*.4,ih(zi,q,1013),rank,ih(zi,q,1014));
    if(tall||hq<.25){const m=MESH['m'+kind];c.lights.push(px,y+m.ys*H*.9,pz,.55+H*3.5,hue,glow*Math.min(1.6,.25+H*.8),rank,H*m.R*wsc)}}}
  if(isP(z,10)&&dn>.6){ // ruins: worn flagstones, now and then a gate arch, a pair of columns or a piece of wall, and fallen stones in the woods
   for(let q=0;q<5;q++){if(ih(zi,q,1021)>.72)continue;const px=x+(ih(zi,q,1022)-.5)*2.6,pz=z+(ih(zi,q,1023)-.5)*1.1;c.inst[q%2?'paver':'paver2'].push(px,height(px,pz)+.025,pz,.3+ih(zi,q,1024)*.25,ih(zi,q,1025)*6.28,1,0,0,0,ih(zi,q,1026),0,.6+ih(zi,q,1027)*.35)}
   const m14=((zi%14)+14)%14,f=ih(Math.floor(zi/14),1,1031),tint=.7+h2*.3,cy=Math.cos(yw),sy=Math.sin(yw);
   if(m14===7&&isP(z-6,10)&&isP(z+6,10)){
    if(f<.42){c.inst.rarch.push(x,g,z,1+h1*.15,yw,1,0,0,0,h1,0,tint);for(const sd of[-1,1]){const lx=x+sd*2.9*cy,lz=z-sd*2.9*sy+.75,ly=height(lx,lz);c.inst.lantern.push(lx,ly,lz,.2,0,1,0,1,0,h1,0,0);c.lights.push(lx,ly+.3,lz,4,3,.7,0,.15)}}
    else if(f<.78){for(const sd of[-1,1]){const px=x+sd*2.2*cy,pz=z-sd*2.2*sy;c.inst[ih(zi,sd+2,1033)<.6?'rcol':'rcol2'].push(px,height(px,pz),pz,1+ih(zi,sd+2,1034)*.2,ih(zi,sd+2,1035)*6.28,1,0,0,0,h1,0,tint)}}
    else{const sd=h1<.5?-1:1,px=x+sd*3.4*cy,pz=z-sd*3.4*sy;c.inst.rwall.push(px,height(px,pz),pz,1.1,yw+1.5708+(h2-.5)*.3,1,0,0,0,h1,0,tint)}}
   else{const hq=ih(zi,3,1036);if(hq<.2){const sd=ih(zi,4,1037)<.5?-1:1,bx=x+sd*(2.4+ih(zi,5,1038)*4.5),bz=z+ih(zi,6,1039)-.5,by=height(bx,bz);if(H_wd>1)c.inst[hq<.06?'rcol':hq<.12?'rcol2':'rblock'].push(bx,by,bz,.85+ih(zi,7,1040)*.4,ih(zi,8,1041)*6.28,1,0,0,0,hq,0,.65+ih(zi,9,1042)*.35)}}}
  if(dn>1){const kt=Math.floor(z/22),zc=kt*22+11,d=z-zc;if(Math.abs(d)<3.6&&isP(zc,11)&&isP(zc-8,11)&&isP(zc+8,11)){ // a short tunnel of roots over the path, little mushrooms inside
    c.inst[h1<.5?'rootarch':'rootarch2'].push(x,g,z,.95+h2*.2,yw+(h1-.5)*.35+(zi%2?3.14159:0),1,0,0,0,h1,h2*.6,.6+h2*.4);const th=ih(kt,3,1056);
    for(let q=0;q<6;q++){const sd=q%2?1:-1,hq=ih(zi,q,1051);if(hq>.85)continue;const px=x+sd*(.85+ih(zi,q,1052)*.8),pz=z+ih(zi,q,1053)-.5,y=height(px,pz),H=(.05+ih(zi,q,1054)*.22)*MH,kind=capK(ih(zi,q,1055)),hue=(th+ih(zi,q,1057)*.1)%1,wsc=(.8+ih(zi,q,1058)*.5)/MH,rank=hq*.5;
     c.inst['m'+kind].push(px,y,pz,H,ih(zi,q,1059)*6.28,wsc,hue,1,ih(zi,q,1060)*.4,ih(zi,q,1061),rank,ih(zi,q,1062));if(hq<.4){const m=MESH['m'+kind];c.lights.push(px,y+m.ys*H*.9,pz,1.5+H*2.8,hue,.5,rank,H*m.R*wsc)}}
    if(Math.abs(d-.5)<.1)c.lights.push(x,g+1.9,z,4.5,th,.35,0,.3);
    if(Math.abs(d)>3.4)for(const sd of[-1,1]){const old=(h1<.5)===(sd>0),tx=x+sd*(3+h2*.6),tz=z+(d>0?.8:-.8),ty=height(tx,tz);c.inst[old?'t0a':'t6b'].push(tx,ty-.05,tz,1.25+h2*.3,h1*6.28*sd,1,old?0:6,0,0,h2,0,.9+h2*.2)}}}
  if(dn>3.5&&(zi*.7548)%1<.11)c.inst.proot.push(x,g,z,.8+h2*.6,yw+(h2-.5)*.9,1,0,0,0,h1,h2,.8+h2*.3)}
 // the village: cabins back in the woods, each with a paved side path, a lamp post where it leaves the way and a string of bulbs to the eave
 for(const cb of CB){const fx=Math.cos(cb.yaw),fz=-Math.sin(cb.yaw),Q=rng(Math.floor(cb.hue*1e9)+11);
  if(inC(cb.x,cb.z)){c.inst['cabin'+cb.type].push(cb.x,cb.y,cb.z,cb.sc,cb.yaw,1,cb.hue,1,0,cb.hue,0,1);c.lights.push(cb.x+fx*4.4,cb.y+1.9,cb.z+fz*4.4,7.5,3,.95,0,.2,cb.x-fz*4.2,cb.y+1.7,cb.z+fx*4.2,5,3,.6,0,.2,cb.x+fz*4.2,cb.y+1.7,cb.z-fx*4.2,5,3,.6,0,.2,cb.x-fx*4,cb.y+1.7,cb.z-fz*4,4.5,3,.5,0,.2)}
  const Lp=Math.hypot(cb.px-cb.dx,cb.pz-cb.dz),nx=-(cb.pz-cb.dz)/Lp,nz=(cb.px-cb.dx)/Lp;for(let q=0;q<Lp/.33;q++){const t=q*.33/Lp,o=(Q()-.5)*1.5,a=Q(),b=Q(),e=Q(),px=mix(cb.dx,cb.px,t)+nx*o,pz=mix(cb.dz,cb.pz,t)+nz*o;if(!inC(px,pz))continue;c.inst[q%2?'paver':'paver2'].push(px,Math.max(hAt(px,pz),mix(cb.y+.2,-99,sat(t*4)))+.025,pz,.27+a*.2,b*6.28,1,0,0,0,e,0,.75+a*.4)}
  for(let q=1;q<Lp/3.5;q++){const t=q*3.5/Lp,sd=q%2?1:-1,px=mix(cb.dx,cb.px,t)+nx*sd*1.05,pz=mix(cb.dz,cb.pz,t)+nz*sd*1.05;if(!inC(px,pz))continue;const ly=hAt(px,pz);put('lantern',px,ly,pz,.13,0,1,0,1,0,0,0);c.lights.push(px,ly+.2,pz,1.9,3,.55,0,.1)}
  {const lx=cb.px+cb.sd*.5,lz=cb.pz+1.2;if(inC(lx,lz)){const ly=hAt(lx,lz),ex=cb.x+fx*3.4*cb.sc,ez=cb.z+fz*3.4*cb.sc,ey=cb.y+(cb.type===0?4.6:2.9)*cb.sc,sy=ly+3,dd=Math.hypot(ex-lx,ez-lz);c.inst.lamppost.push(lx,ly,lz,1,cb.sd>0?3.14159:0,1,0,1,0,cb.hue,0,1);c.lights.push(lx-cb.sd*.65,ly+2.5,lz,6.5,3,.9,0,.15);
    c.inst[cb.hue<.5?'string':'string2'].push(lx,sy,lz,dd/12,Math.atan2(-(ez-lz),ex-lx),1,WP.theme>.25||cb.hue*7%1>=.65?.8:.2,1,(ey-sy)/dd,cb.hue,0,1);c.lights.push((lx+ex)/2,(sy+ey)/2-.9,(lz+ez)/2,5,3,.5,0,.15)}}
  {const lx=cb.px+cb.sd*.6,lz=cb.pz-1.15;if(inC(lx,lz))c.inst.lbox.push(lx,hAt(lx,lz),lz,1,cb.sd>0?3.14159:0,1,0,1,0,cb.hue,0,1)}}
 // lanterns and light tubes hung in the village trees
 for(const t of trees){if(!isP(t[1],7)||Math.abs(t[0]-path(t[1]))>10||t[8]>WP.treeD)continue;const q=R2(),a=R2()*6.28,d=1.1+R2()*.8,x=t[0]+Math.cos(a)*d,z=t[1]+Math.sin(a)*d,e=R2(),f=R2();if(Math.abs(x-path(z))<.7||vilD(x,z)<.5)continue;
  if(q<.42){const y=hAt(x,z)+2.3+e*1.2;c.inst.hlamp.push(x,y,z,1+f*.6,a,1,0,1,0,e,0,1);c.lights.push(x,y+.3,z,4.8,3,.65,0,.2)}
  else if(q<.68){const n=3+Math.floor(e*4),y0=hAt(x,z)+2.6;for(let k=0;k<n;k++){const u=ih(k,Math.floor(e*1e6),771),v=ih(k,Math.floor(e*1e6),772);c.inst.tubel.push(x+(u-.5)*1.8,y0+v*1.6,z+(ih(k,Math.floor(f*1e6),773)-.5)*1.8,.8+u*.6,0,1,0,1,0,u,0,1)}c.lights.push(x,y0+.8,z,4.6,5.2,.6,0,.2)}}
 // hollow trunks: old standing shells with a way in, lit from inside by what grows there
 for(let k=0;k<2;k++){const x=x0+rr(0,CS),z=z0+rr(0,CS),w=wAt(x,z),h1=R(),h2=R(),h3=R(),h4=R(),h5=R(),dx=x-path(z);if(h1>.22||W[w+2]<1.5||Math.abs(dx)<3||Math.abs(dx)>11||nearTree(x,z)<1.3||vilD(x,z)<1.2||lmHit(x,z,7))continue;
  const sc=.8+h2*.6,yaw=(dx>0?3.14159:0)+(h3-.5)*1.1,y=hAt(x,z)-.05;put('hollow',x,y,z,sc,yaw,1,0,0,0,h5*.5,.8+h2*.3);for(let q=0;q<5;q++){const a=R2()*6.28,d=R2()*.32*sc;put2('m'+(q%8),x+Math.cos(a)*d,y+.04,z+Math.sin(a)*d,r2(.08,.2),a,(h4+r2(-.03,.03)+1)%1,.95)}c.lights.push(x,y+.45*sc,z,3.6,h4,.7,0,-.3)}
 // row boats on the great lakes: some adrift, some moored at the boardwalk
 {const sq=Math.floor(z0/SEG);for(let s=sq-2;s<=sq+2;s++){const w=waterSeg(s);if(!w.on||w.big!==4)continue;for(let k=0;k<3;k++){const moor=k<1,z=w.zc+((k+ih(s,k,901))/3-.5)*w.rz*1.5,sd=ih(s,k,902)<.5?-1:1,X=moor?sd*(w.bridge?2.7:1.75):sd*(3.5+ih(s,k,903)*(w.rx-6)),x=path(z)+X;if(x<x0||x>=x0+CS||z<z0||z>=z0+CS||w.dist(x,z)>-1.6)continue;
   const yaw=moor?Math.atan2(path(z+.5)-path(z-.5),1)+1.5708+(ih(s,k,904)-.5)*.3:ih(s,k,904)*6.28;put('boat',x,w.wl-.07,z,.85+ih(s,k,905)*.3,yaw,1,ih(s,k,906),0,0,0,.7+ih(s,k,907)*.4);
   {const bs=c.inst.boat[c.inst.boat.length-9],bx=x+Math.cos(yaw)*1.04*bs,bz=z-Math.sin(yaw)*1.04*bs,by=w.wl-.07+1.2*bs;put('lantern',bx,by,bz,.26,0,1,0,1,0,0,0);c.lights.push(bx,by+.1,bz,3.6,3,.8,0,.15)}}}}
 // dragonflies over water, frogs on the pads, bats in the gaps, boughs arching over the path
 {const sq=Math.floor(z0/SEG);for(let s=sq-2;s<=sq+2;s++){const w=waterSeg(s);if(!w.on)continue;const n=Math.round(8*Math.min(4,Math.max(1,(w.box[2]-w.box[0])*(w.box[3]-w.box[1])/260)));for(let k=0;k<n;k++){const x=mix(w.box[0],w.box[2],ih(s,k,701)),z=mix(w.box[1],w.box[3],ih(s,k,702));if(x<x0||x>=x0+CS||z<z0||z>=z0+CS||w.dist(x,z)>.6)continue;
   put('dfly',x,w.wl+.45+ih(s,k,703)*1.1,z,.1+ih(s,k,704)*.05,0,1,ih(s,k,705),1,1.3,ih(s,k,706),ih(s,k,707)*.8)}}
  if(R2()<.15)put('bat',x0+r2(2,14),hAt(x0+8,z0+8)+r2(6.5,10),z0+r2(2,14),r2(.2,.3),0,1,0,0,r2(5,8),R2(),r2(0,.8))
  for(const t of trees){const dx=path(t[1])-t[0],ad=Math.abs(dx);if(ad<2.4||ad>7||t[8]>WP.treeD||R2()>.4)continue;const H=(MESH[t[3]].H||9)*t[4],by=r2(4.4,6.6);if(H<by+1.5)continue;put(R2()<.5?'bough':'bough2',t[0],t[6]+by,t[1],r2(.85,1.15)*Math.min(1.25,(ad+3.5)/7),(dx>0?0:3.14159)+r2(-.35,.35),1,0,0,0,R2(),R2()*.8,r2(.6,1))}}
 // the canopy: slabs of high leaves with gaps between them
 for(let j=0;j<4;j++)for(let i=0;i<4;i++){const x=x0+(i+R())*4,z=z0+(j+R())*4,mk=fbm(x*.05,z*.05,33,2),pt=Math.min(1,placeAt(x,z,.5).tree),r1=R(),r2=R(),r3=R(),r4=R();if(mk<.46||r1>pt||gard(x,z))continue;c.inst[r2<.5?'canopy':'canopy2'].push(x,hAt(x,z)+8.5+r3*4.5,z,.9+r4*.6,r2*6.28,1,0,0,0,r1,r3*.999,.6+r4*.4)}
 // landmarks
 for(const lm of LMS){const Q=rng(lm.seed),q=(a,b)=>a+(b-a)*Q(),inC=(x,z)=>x>=x0&&x<x0+CS&&z>=z0&&z<z0+CS;
  const pin=(t,x,y,z,sc,yaw,wsc,hue,glow,lean,rank,tint)=>{const sd=Q();if(inC(x,z))c.inst[t].push(x,y,z,sc,yaw,wsc,hue,glow,lean,sd,rank,tint)},lt=(x,y,z,r,hue,g,cr)=>{if(inC(x,z))c.lights.push(x,y,z,r,hue,g,0,cr)},hG=(x,z)=>height(x,z);
  if(lm.type===0){const n=13+Math.floor(Q()*6),rad=q(2.8,3.6),kind=Math.floor(Q()*8),hue=Q(),m=MESH['m'+kind];
   for(let k=0;k<n;k++){const a=k/n*6.283+q(-.1,.1),x=lm.x+Math.cos(a)*rad,z=lm.z+Math.sin(a)*rad,H=q(.5,.95);if(Math.abs(x-path(z))<.75)continue;const y=hG(x,z);pin('m'+kind,x,y,z,H,a,q(.9,1.2),hue,q(.8,1),q(0,.2),0,Q());lt(x,y+H*m.ys*.9,z,.55+H*3.5,hue,.7,H*m.R)}
   lt(lm.x,hG(lm.x,lm.z)+.4,lm.z,4.5,hue,.3,.5)}
  else if(lm.type===1){const n=7+Math.floor(Q()*3),rad=q(4,5);for(let k=0;k<n;k++){const a=k/n*6.283+q(-.12,.12),x=lm.x+Math.cos(a)*rad,z=lm.z+Math.sin(a)*rad,sc=q(2.2,3.3);if(Math.abs(x-path(z))<1.4)continue;pin(Q()<.5?'rock':'rock2',x,hG(x,z)+sc*.1,z,sc,q(0,6.28),q(.3,.42),0,0,0,0,q(.8,1.1))}
   lt(lm.x,hG(lm.x,lm.z)+.5,lm.z,5,2,.7,.3)}
  else if(lm.type===2){const sd=Q()<.5?-1:1,x=lm.x+sd*q(5.2,6.6),z=lm.z,sc=q(2.3,2.9),ty='t0'+(Q()<.5?'a':'b'),yaw=q(0,6.28),by=hG(x,z)-.25,hue=Q(),kind=Math.floor(Q()*8);
   pin(ty,x,by,z,sc,yaw,1,0,0,0,0,q(.85,1.1));pin('i'+ty.slice(1)+'1',x,by,z,sc,yaw,1,hue,1,0,0,Q());lt(x-sd*2.6,by+2,z,5,7+hue*.999,.5,.5);lt(x-sd*2.6,by+5.5,z,5,7+hue*.999,.4,.5);
   for(let k=0;k<26;k++){const a=q(0,6.28),d=sc*q(1.5,2.6),px=x+Math.cos(a)*d,pz=z+Math.sin(a)*d;if(Math.abs(px-path(pz))<.6)continue;pin('m'+kind,px,hG(px,pz),pz,q(.12,.45),a,q(.9,1.2),hue,q(.7,1),q(0,.3),0,Q())}
   lt(x+sd*-2.5,by+1.2,z,5.5,hue,.45,.4);lt(x,by+1,z+3,4,hue,.3,.4);lt(x,by+1,z-3,4,hue,.3,.4)}
  else if(lm.type===3){const sd=Q()<.5?-1:1,x=lm.x+sd*q(3.8,4.8),z=lm.z,lsc=q(2.5,3.1),lyaw=1.5708+q(-.22,.22),lby=hG(x,z)-.12*lsc,m=MESH.log,cy=Math.cos(lyaw),sy=Math.sin(lyaw),hue=Q(),kd=Math.floor(Q()*8),bk=Math.floor(Q()*4);
   pin('log',x,lby,z,lsc,lyaw,1,0,0,0,0,q(.8,1.05));
   for(let k=0;k<170;k++){const tt=q(.03,.97),o=m.pt(tt),ph=q(-2.1,2.1),top=Math.abs(ph)<.8,r3=o.r*(top?.9:.95),lx=o.p[0],ly=o.p[1]+r3*Math.cos(ph),lz=o.p[2]+r3*Math.sin(ph);
    const X=x+(cy*lx+sy*lz)*lsc,Z=z+(-sy*lx+cy*lz)*lsc,Y=lby+ly*lsc,hh=(hue+q(-.05,.05)+1)%1;
    if(top)pin('m'+(Q()<.7?kd:Math.floor(Q()*8)),X,Y,Z,q(.14,.5)*(.6+.8*Q()*Q()),q(0,6.28),1,hh,q(.6,.95),0,0,Q());
    else{const sg=ph>0?1:-1,wa=Math.atan2(cy*sg,sy*sg)+q(-.5,.5);pin('b'+(Q()<.6?bk:Math.floor(Q()*4)),X,Y,Z,q(.12,.34),1.5708-wa,1,hh,q(.6,.95),0,0,Q())}}
   for(const tt of[.12,.37,.62,.87]){const o=m.pt(tt);lt(x+(cy*o.p[0]+sy*o.p[2])*lsc,lby+(o.p[1]+o.r+.3)*lsc,z+(-sy*o.p[0]+cy*o.p[2])*lsc,3.4,hue,.5,.4)}}
  else{const y=hG(lm.x,lm.z);pin('arch',lm.x,y,lm.z,q(1,1.15),q(-.25,.25),1,0,0,0,0,q(.8,1.05));lt(lm.x-3.2,y+.6,lm.z+1.5,4.5,2,.6,.3);lt(lm.x+3.2,y+.6,lm.z+1.5,4.5,2,.6,.3);
   for(let k=0;k<5;k++){const vx=lm.x+q(-2.6,2.6),top=y+6.1-Math.abs(vx-lm.x)*.5,L=q(1.2,2.6),h2=Q(),vz=lm.z+q(-.4,.4);pin('vine',vx,top,vz,L,q(0,6.28),1/L,h2,q(.7,1),0,0,0);lt(vx,top-L-.05,vz,2.4,4+h2*.999,.45,.06)}}}
 // grass, blade by blade, thick on moss and at the banks, reeds in the shallows
 const gcell=new Float32Array(16);
 for(let k=0;k<9200;k++){const x=x0+R()*CS,z=z0+R()*CS,w=wAt(x,z),d=W[w+2],r1=R(),r2=R(),r3=R(),r4=R();
  if(d<-.3||(CB.length&&vilD(x,z)<-.15))continue;const dens=d<.35?.95:.3+W[w]*.7+W[w+1]*.8-W[w+3]*1.1;if(r1>dens)continue;const reed=d<.3&&r2<.3&&Math.abs(x-path(z))>1.6;if(d<.3&&!reed&&Math.abs(x-path(z))<1.2&&r3>.3)continue;
  const sc=reed?.7+r3*.9:(.16+r3*.22)*(1+W[w+1]*.6+W[w]*.25);const rk=R(),vr=(r3*7.13+r4*3.7)%1,gt=reed||rk<.3||vr<.45?(r4<.5?'grass':'grass2'):vr<.6?'grass3':vr<.78?'grass4':vr<.9?'grass5':'grass6';put(gt,x,hAt(x,z),z,sc,r2*6.28,reed?.9:1+r4,0,0,0,rk,reed?-.3-r4*.3:r4);if(LR<.6)gcell[Math.min(3,Math.floor((z-z0)/4))*4+Math.min(3,Math.floor((x-x0)/4))]++}
 for(let j=0;j<4;j++)for(let i=0;i<4;i++){const n=gcell[j*4+i];if(n<8)continue;const x=x0+i*4+.6+ih(cx*4+i,cz*4+j,1401)*2.8,z=z0+j*4+.6+ih(cx*4+i,cz*4+j,1402)*2.8;c.lights.push(x,hAt(x,z)+.5,z,6.2,6,Math.min(1,n/160)*.34,0,1.1)}
 // lily pads and lilies
 const s0=Math.floor(z0/SEG);for(let s=s0-2;s<=s0+2;s++){const w=waterSeg(s);const am=w.on?Math.round(Math.min(5,Math.max(1,(w.box[2]-w.box[0])*(w.box[3]-w.box[1])/260))*(w.murk?1.7:1)):1;if(w.on)for(let k=0;k<36*Math.min(2,am);k++){const x=mix(w.box[0],w.box[2],ih(s,k,401)),z=mix(w.box[1],w.box[3],ih(s,k,402));if(x<x0||x>=x0+CS||z<z0||z>=z0+CS||w.dist(x,z)>1.2||(w.big===4&&w.dist(x,z)<-2.5))continue;vine(x,z,w.wl+6+ih(s,k,403)*3.5,w.wl+.9+ih(s,k,404)*2.6,ih(s,k,405)*.9)}
  if(w.on&&w.spring)for(let k=0;k<340;k++){const x=mix(w.box[0],w.box[2],ih(s,k,1071)),z=mix(w.box[1],w.box[3],ih(s,k,1072));if(x<x0||x>=x0+CS||z<z0||z>=z0+CS)continue;const d=w.dist(x,z); // springs: water weed on the bottom, boulders round the rim
   if(d<-.5){if(k%3)c.inst[k%2?'grass6':'grass3'].push(x,height(x,z)-.03,z,.45+ih(s,k,1073)*.6,ih(s,k,1074)*6.28,1,.3+ih(s,k,1075)*.15,0,0,ih(s,k,1076),0,ih(s,k,1077))}
   else if(d>.15&&d<1.4&&k<70&&Math.abs(x-path(z))>1.4){const sc=.3+ih(s,k,1078)*.6;c.inst[k%2?'rock3':'rock4'].push(x,height(x,z)-sc*.3,z,sc,ih(s,k,1079)*6.28,.8+ih(s,k,1080)*.4,0,0,0,ih(s,k,1081),0,.75+ih(s,k,1082)*.3)}}
  if(!w.on||!w.pond||w.spring)continue;const LK=w.big===4,GP=w.garden;
  if(GP)for(let k=0;k<90;k++){const x=mix(w.box[0]-3,w.box[2]+3,ih(s,k,1411)),z=mix(w.box[1]-3,w.box[3]+3,ih(s,k,1412));if(x<x0||x>=x0+CS||z<z0||z>=z0+CS)continue;const d=w.dist(x,z),pk=ih(s,k,1413),a=ih(s,k,1414);if(d<.3||d>2.8||Math.abs(x-path(z))<2.3)continue;const y=height(x,z);   // a garden pond: boulders at the rim, flowering shrubs and big leaves round it
   if(pk<.3){if(d>1.3)c.inst[k%2?'rhod2':'rhod'].push(x,y-.03,z,.7+a*.6,a*6.28,1,ih(s,7,1415)+(ih(s,k,1416)<.3?.45:0),.25,0,a,0,.8+a*.3)}
   else if(pk<.55){if(d<1.1)c.inst[k%2?'rock3':'rock4'].push(x,y-.08,z,.22+a*.3,a*6.28,.8+a*.4,0,0,0,a,0,.8+a*.3)}
   else if(pk<.8)c.inst[pk<.68?'hosta':'bigleaf'].push(x,y,z,.6+a*.4,a*6.28,1,0,0,0,a,0,.75+a*.4);
   else c.inst.grass4.push(x,y,z,.8+a*.4,a*6.28,1,0,0,0,a,0,.75+a*.4)}
  for(let k=0;k<9*am;k++){const x=mix(w.box[0],w.box[2],ih(s,k,301)),z=mix(w.box[1],w.box[3],ih(s,k,302));if(x<x0||x>=x0+CS||z<z0||z>=z0+CS||w.dist(x,z)>-.7)continue;const sc=.2+.12*ih(s,k,303);put('lantern',x,w.wl-.02,z,sc,0,1,0,1,0,ih(s,k,304),0);c.lights.push(x,w.wl+sc*.6,z,2.6,3,.7,ih(s,k,304),.15)}
  if(LK)for(let k=0;k<900;k++){const x=mix(w.box[0],w.box[2],ih(s,k,221)),z=mix(w.box[1],w.box[3],ih(s,k,222));if(x<x0||x>=x0+CS||z<z0||z>=z0+CS||w.dist(x,z)>-.5||Math.abs(x-path(z))<1.1)continue;const fs=.16+.2*ih(s,k,223),fh=ih(s,k,224);put('lily',x,w.wl+.012,z,fs,0,1,fh,1,0,ih(s,k,225),0);if(ih(s,k,226)<.22)c.lights.push(x,w.wl+.14,z,1.7,fh,.2,ih(s,k,225),.1)}
  for(let k=0;k<70*(LK?18:GP?5:am);k++){const x=mix(w.box[0],w.box[2],ih(s,k,201)),z=mix(w.box[1],w.box[3],ih(s,k,202));if(x<x0||x>=x0+CS||z<z0||z>=z0+CS)continue;
   const d=w.dist(x,z);if(d>-.35||(LK&&Math.abs(x-path(z))<1.2))continue;const sc=(.14+.2*ih(s,k,203))*(LK?1.4:1);put('pad',x,w.wl+.004,z,sc,ih(s,k,204)*6.28,1,0,0,0,ih(s,k,205),ih(s,k,206));if(sc>.2&&ih(s,k,209)<.22)put('frog',x,w.wl+.012,z,.2+ih(s,k,210)*.12,ih(s,k,211)*6.28,1,ih(s,k,212),1,0,ih(s,k,213),ih(s,k,214)*.8);if(ih(s,k,207)<(LK?.5:GP?.6:.3)){put('lily',x+sc*.3,w.wl+.01,z,sc*(LK?1:.8),0,1,ih(s,k,208),1,0,ih(s,k,205),0);if(!LK||ih(s,k,216)<.3)c.lights.push(x+sc*.3,w.wl+.12,z,LK?1.7:1.1,ih(s,k,208),LK?.2:.16,ih(s,k,205),.1)}}}
 if(WP.theme>0){const TH=(h,x,z)=>{const p=placeAt(x,z,.5).th;return h+WP.theme*(p[0]+(h-.5)*p[1]-h)};for(const t of['m0','m1','m2','m3','m4','m5','m6','m7','b0','b1','b2','b3','flower','moth','bfly','lily','foxglove']){const a=c.inst[t];for(let i=0;i<a.length;i+=12)a[i+6]=TH(a[i+6],a[i],a[i+2])}
  const L=c.lights;for(let i=0;i<L.length;i+=8)if(L[i+4]<1.5)L[i+4]=Math.min(1.49,TH(L[i+4],L[i],L[i+2]))}
 for(const t of TYPES)c.inst[t]=new Float32Array(c.inst[t]);return c}
let wantKeys=[];
function chunkSet(camZ){const keys=[];for(let cz=Math.floor((camZ-12)/CS);cz<=Math.floor((camZ+110)/CS);cz++){const px=path(cz*CS+CS/2);let hw=27;{const zm=cz*CS+CS/2,s5=Math.floor(zm/SEG);for(let q=s5-3;q<=s5+3;q++){if(q<1)continue;const w=waterSeg(q);if(w.on&&w.big===4&&Math.abs(zm-w.zc)<w.rz+16)hw=38}}for(let cx=Math.floor((px-hw)/CS);cx<=Math.floor((px+hw)/CS);cx++)keys.push([cx,cz])}return keys}
function updateChunks(camZ,all){const keys=chunkSet(camZ);const want=new Set(keys.map(k=>k[0]+','+k[1]));let changed=false;
 for(const [k,c] of chunks)if(!want.has(k)){if(c.roots)c.roots.del();c.terrain.del();chunks.delete(k);changed=true}
 keys.sort((a,b)=>Math.abs(a[1]*CS-camZ)-Math.abs(b[1]*CS-camZ));let built=0;
 let pending=false;for(const [cx,cz] of keys){const k=cx+','+cz;if(!chunks.has(k)){if(!all&&built>=1){pending=true;break}chunks.set(k,buildChunk(cx,cz));built++;changed=true}}
 if(changed)mergeDirty=true;if(mergeDirty&&!pending){mergeDirty=false;mergeInstances(camZ)}else if(Math.abs(camZ-mergeZ)>3||Math.abs((window.GDENS||1)-mergeG)>.04)mergeInstances(camZ,true)}
let mergeDirty=false;
let mergeG=1,mergeZ=-1e9,mergeBuf=new Float32Array(1<<16);
function mergeInstances(camZ,moveOnly){mergeZ=camZ;mergeG=window.GDENS||1;const gB=mergeG+.06;for(const t of TYPES){const grassy=t[0]==='g'||t==='flower',mush=t[0]==='m'&&t.length<=3&&t!=='moth';if(moveOnly&&!grassy&&!mush)continue;const lod=mush&&t.length===3,src=lod?t.slice(0,2):t;let n=0;for(const c of chunks.values())n+=c.inst[src]?c.inst[src].length:0;
  if(mergeBuf.length<n)mergeBuf=new Float32Array(n*2);const a=mergeBuf;let o=0;for(const c of chunks.values()){const p=c.inst[src];if(!p||!p.length)continue;
   if(grassy){if(c.cz*CS>camZ+60||c.cz*CS+CS<camZ-12)continue;for(let i=0;i<p.length;i+=12){const dz=p[i+2]-camZ;if(dz<-5||dz>60)continue;const u=Math.min(1,Math.max(0,(dz-4-19.6)/36.4));if(p[i+10]>gB*(1-u*u*(3-2*u)))continue;for(let k=0;k<12;k++)a[o++]=p[i+k]}}
   else if(mush){for(let i=0;i<p.length;i+=12){const dz=p[i+2]-camZ;if(dz<-8)continue;const far=dz>17||(p[i+3]<.22&&dz>9);if(far!==lod)continue;for(let k=0;k<12;k++)a[o++]=p[i+k]}}
   else{a.set(p,o);o+=p.length}}
  setInst(MESH[t],a.subarray(0,o),o/12)}
 if(moveOnly)return;
 let n=0;for(const c of chunks.values())n+=c.lights.length;const L=new Float32Array(n);let o=0;for(const c of chunks.values()){L.set(c.lights,o);o+=c.lights.length}
 gl.bindBuffer(gl.ARRAY_BUFFER,lightBuf);gl.bufferData(gl.ARRAY_BUFFER,L,gl.DYNAMIC_DRAW);lightCount=n/8}
function clearChunks(){for(const c of chunks.values()){if(c.roots)c.roots.del();c.terrain.del()}chunks.clear();worldReset()}
