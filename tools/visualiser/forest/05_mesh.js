// ---------------------------------------------------------------- real shapes. vertex = pos3 nrm3 uv2 ext4 (part, param, sway, shade)
// parts: 0 bark 1 leaf card 2 stem 3 cap top 4 gills 5 rock 6 grass blade 7 lily pad 8 cut wood 9 flower card 10 petal
class MB{constructor(){this.v=[];this.i=[]}
 vert(p,n,u,v,e0,e1,e2,e3){this.v.push(p[0],p[1],p[2],n[0],n[1],n[2],u,v,e0,e1,e2,e3);return this.v.length/12-1}
 quad(a,b,c,d){this.i.push(a,b,c,a,c,d)}tri(a,b,c){this.i.push(a,b,c)}
 normals(v0,i0){const v=this.v,ix=this.i;for(let k=v0;k<v.length/12;k++){v[k*12+3]=v[k*12+4]=v[k*12+5]=0}
  for(let k=i0;k<ix.length;k+=3){const a=ix[k]*12,b=ix[k+1]*12,c=ix[k+2]*12;const n=v3.cross([v[b]-v[a],v[b+1]-v[a+1],v[b+2]-v[a+2]],[v[c]-v[a],v[c+1]-v[a+1],v[c+2]-v[a+2]]);
   for(const q of[a,b,c]){v[q+3]+=n[0];v[q+4]+=n[1];v[q+5]+=n[2]}}
  for(let k=v0;k<v.length/12;k++){const n=v3.norm([v[k*12+3],v[k*12+4],v[k*12+5]]);v[k*12+3]=n[0];v[k*12+4]=n[1];v[k*12+5]=n[2]}}
 build(){const m=mesh(this.v,this.i);m.tris=this.i.length/3;return m}}
// turn a profile [r,y,v] round the y axis
function lathe(mb,prof,S,part,uRep,shade){const base=mb.v.length/12,n=prof.length;
 for(let k=0;k<n;k++){const a=prof[Math.max(0,k-1)],b=prof[Math.min(n-1,k+1)];let dr=b[0]-a[0],dy=b[1]-a[1];const l=Math.hypot(dr,dy)||1;const nr=dy/l,ny=-dr/l;
  for(let j=0;j<=S;j++){const t=j/S*6.28318,c=Math.cos(t),s=Math.sin(t);mb.vert([prof[k][0]*c,prof[k][1],prof[k][0]*s],[nr*c,ny,nr*s],j/S*uRep,prof[k][2],part,prof[k][2],0,shade?shade(prof[k]):1)}}
 for(let k=0;k<n-1;k++)for(let j=0;j<S;j++){const a=base+k*(S+1)+j;mb.quad(a,a+S+1,a+S+2,a+1)}}
// mushrooms: height 1 at the top of the cap; stem always meets the middle of the cap because it is one turned form
function mushroomMesh(kind,lod){const mb=new MB(),S=lod?8:22,st=[],gi=[],cp=[];let R,ys,rs;
 const stem=(r0,r1,bulb,top,ring)=>{for(let k=0;k<=9;k++){const t=k/9,y=-.12+(top+.12)*t;let r=mix(r0,r1,t)+bulb*Math.exp(-Math.pow((y+.02)/.07,2));if(ring)r+=.035*Math.exp(-Math.pow((y-ring)/.012,2));st.push([r,y,t])}};
 if(kind===0){R=.40;ys=.60;stem(.085,.06,.05,ys+.03);for(let k=0;k<=6;k++){const t=k/6;gi.push([mix(.05,R,t),ys+.03-.05*t-.025*Math.sin(t*3.14),t])}
  cp.push([R,ys-.02,0],[R+.012,ys,0.03]);for(let k=1;k<=12;k++){const a=k/12*1.5708;cp.push([(R+.012)*Math.cos(a),ys+(1-ys)*Math.pow(Math.sin(a),.9),.03+.97*k/12])}}
 else if(kind===1){R=.56;ys=.76;stem(.075,.055,.035,ys+.02);for(let k=0;k<=6;k++){const t=k/6;gi.push([mix(.05,R,t),ys+.02-.02*t-.03*Math.sin(t*3.14),t])}
  cp.push([R,ys-.012,0],[R+.01,ys+.005,.03]);for(let k=1;k<=11;k++){const a=k/11*1.5708;cp.push([(R+.01)*Math.pow(Math.cos(a),.75),ys+(1-ys)*Math.sin(a),.03+.97*k/11])}}
 else if(kind===2){R=.2;ys=.56;stem(.04,.028,.02,ys+.1);for(let k=0;k<=5;k++){const t=k/5;gi.push([mix(.026,R,t),ys+.1-.12*t,t])}
  cp.push([R,ys-.03,0],[R+.012,ys-.005,.03]);for(let k=1;k<=12;k++){const t=k/12;cp.push([(R+.012)*Math.pow(1-t,.62)*(1-.25*Math.sin(t*3.14)),ys+(1-ys)*Math.pow(t,.85),.03+.97*t])}}
 else if(kind===3){R=.62;ys=.80;stem(.06,.045,.06,ys+.02,.52);for(let k=0;k<=7;k++){const t=k/7;gi.push([mix(.04,R,t),ys+.02-.035*t-.03*Math.sin(t*3.14),t])}
  cp.push([R,ys-.02,0],[R+.01,ys-.004,.03]);for(let k=1;k<=12;k++){const t=k/12,a=t*1.5708;cp.push([(R+.01)*Math.cos(a),ys+.1*Math.sin(a)+.1*Math.pow(t,6),.03+.97*t])}}
 else if(kind===5){R=.2;ys=.42;stem(.034,.026,.02,ys+.3);for(let k=0;k<=5;k++){const t=k/5;gi.push([mix(.028,R,t),ys+.3-.3*t,t])}
  cp.push([R,ys-.025,0],[R+.01,ys,.03]);for(let k=1;k<=12;k++){const t=k/12;cp.push([(R+.01)*Math.pow(1-t,.42)*(1-.16*Math.sin(t*3.14)),ys+(1-ys)*Math.pow(t,.9),.03+.97*t])}}
 else if(kind===6){R=.5;ys=.5;st.push([.2,-.12,0],[.23,-.02,.5],[.21,.07,1]);gi.push([.2,.07,0],[.24,.05,1]);
  for(let k=0;k<=14;k++){const t=k/14,a=-1.08+t*(1.5708+1.08);cp.push([.5*Math.cos(a)*(1+.05*Math.sin(t*9)),.5+.5*Math.sin(a),t])}}
 else if(kind===7){R=.25;ys=.4;stem(.085,.075,.03,ys+.03);gi.push([.07,ys+.03,0],[.1,ys+.01,1]);
  for(let k=0;k<=13;k++){const t=k/13;cp.push([R*Math.pow(Math.sin(3.14159*(1-t)*.9+.12),.8)*(.8+.35*(1-t)),ys+(1-ys)*t,t])}}
 else{R=.42;ys=.5;for(let k=0;k<=8;k++){const t=k/8,y=-.12+(ys+.12)*t;st.push([.05+.035*t*t+.03*Math.exp(-Math.pow((y+.02)/.07,2)),y,t])}
  for(let k=0;k<=7;k++){const t=k/7;gi.push([mix(.08,R,Math.pow(t,1.4)),ys+(.93-ys)*Math.pow(t,.75),t])}
  cp.push([R,.93,0],[R-.012,.945,.03]);for(let k=1;k<=9;k++){const t=k/9;cp.push([(R-.012)*(1-t),.945-.2*Math.pow(t,.7),.03+.97*t])}}
 if(lod)for(const a of[st,gi,cp]){const b=a.filter((p,i)=>i===0||i===a.length-1||i%3===1);a.length=0;for(const p of b)a.push(p)}
 lathe(mb,st,S,2,3,p=>.55+.45*sstep(0,.25,p[2])*(1-(kind===4?0:.5)*sstep(.75,1,p[2])));lathe(mb,gi,S,4,1,p=>.6+.4*p[2]);lathe(mb,cp,S,kind===7?18:3,2,()=>1);const m=mb.build();m.R=R;m.ys=ys;return m}
// a tube along a list of points {p,r}
function tube(mb,pts,S,part,vs,o){o=o||{};const base=mb.v.length/12;let up=[0,0,1],len=0;
 for(let k=0;k<pts.length;k++){const a=pts[Math.max(0,k-1)].p,b=pts[Math.min(pts.length-1,k+1)].p;const t=v3.norm(v3.sub(b,a));let x=v3.norm(v3.cross(up,t));if(!isFinite(x[0])||v3.len(v3.cross(up,t))<1e-4)x=[1,0,0];const y=v3.cross(t,x);up=y;
  if(k)len+=v3.len(v3.sub(pts[k].p,pts[k-1].p));
  for(let j=0;j<=S;j++){const an=j/S*6.28318,c=Math.cos(an),s=Math.sin(an);let r=pts[k].r;if(o.flare)r*=o.flare(pts[k].p[1],an);
   const n=v3.add(v3.mul(x,c),v3.mul(y,s));mb.vert(v3.add(pts[k].p,v3.mul(n,r)),n,j/S*(o.uRep||2),len*vs,part,0,o.sway?o.sway(k/(pts.length-1)):0,o.ao?o.ao(k/(pts.length-1),pts[k].p):1)}}
 for(let k=0;k<pts.length-1;k++)for(let j=0;j<S;j++){const a=base+k*(S+1)+j;mb.quad(a,a+1,a+S+2,a+S+1)}}
// a flat card with a cut-out picture; n = shading normal
function card(mb,c,ax,ay,layer,n,sway,ao,part){const p=(sx,sy)=>[c[0]+ax[0]*sx+ay[0]*sy,c[1]+ax[1]*sx+ay[1]*sy,c[2]+ax[2]*sx+ay[2]*sy];
 const a=mb.vert(p(-.5,0),n,0,0,part||1,layer,sway*.3,ao*.8),b=mb.vert(p(.5,0),n,1,0,part||1,layer,sway*.3,ao*.8),d=mb.vert(p(.5,1),n,1,1,part||1,layer,sway,ao),e=mb.vert(p(-.5,1),n,0,1,part||1,layer,sway,ao);mb.quad(a,b,d,e)}
// a strip that arches: frond or bough. pts along the spine, width w(t)
function strip(mb,pts,w,side,layer,nb,sway,ao){const base=mb.v.length/12,n=pts.length;for(let k=0;k<n;k++){const t=k/(n-1);const a=pts[Math.max(0,k-1)],b=pts[Math.min(n-1,k+1)];const tg=v3.norm(v3.sub(b,a));
  const s=v3.norm(v3.cross(tg,side)),sd=v3.norm(v3.cross(s,tg));let nn=v3.norm(v3.add(v3.mul(v3.cross(sd,tg),1),v3.mul(nb,.8)));if(nn[1]<0)nn=v3.mul(nn,-1);nn=v3.norm(v3.add(nn,[0,.6,0]));
  const ww=w(t)*.5;mb.vert(v3.sub(pts[k],v3.mul(sd,ww)),nn,0,t,1,layer,sway*t*t,ao*(.55+.45*t));mb.vert(v3.add(pts[k],v3.mul(sd,ww)),nn,1,t,1,layer,sway*t*t,ao*(.55+.45*t))}
 for(let k=0;k<n-1;k++){const a=base+k*2;mb.quad(a,a+1,a+3,a+2)}}
function arch(o,dir,len,rise,droop,n){const pts=[];for(let k=0;k<=n;k++){const t=k/n;pts.push([o[0]+dir[0]*len*t,o[1]+rise*len*t-droop*len*t*t,o[2]+dir[2]*len*t])}return pts}
function treeMesh(kind,seed){const R=rng(seed*7919+kind*131+5),mb=new MB();let TP,FL;const rr=(a,b)=>a+(b-a)*R();
 const flare=(amt,nl,ph)=>(y,an)=>1+amt*Math.exp(-Math.max(0,y+.2)*1.9)*(.35+.9*Math.pow(.5+.5*Math.cos(an*nl+ph+Math.sin(an*2)*.7),2));
 const trunkPts=(h,r0,r1,bend,n)=>{const pts=[],bx=rr(-1,1)*bend,bz=rr(-1,1)*bend,wx=rr(0,6),wz=rr(0,6);for(let k=0;k<=n;k++){const t=k/n,y=-.6+(h+.6)*Math.pow(t,1.15);
   pts.push({p:[bx*t*t*h+Math.sin(t*4+wx)*.12*t*h*.1,y,bz*t*t*h+Math.sin(t*3.3+wz)*.12*t*h*.1],r:mix(r0,r1,Math.pow(t,.8))})}return pts};
 const at=(pts,t)=>{const f=t*(pts.length-1),i=Math.min(pts.length-2,Math.floor(f)),u=f-i;return{p:[0,1,2].map(q=>mix(pts[i].p[q],pts[i+1].p[q],u)),r:mix(pts[i].r,pts[i+1].r,u)}};
 const leafBall=(c,rad,nc,size,crown)=>{for(let k=0;k<nc;k++){const d=v3.norm([rr(-1,1),rr(-.6,1),rr(-1,1)]);const p=v3.add(c,v3.mul(d,rad*Math.pow(R(),.5)));const ax=v3.norm([rr(-1,1),rr(-.3,.3),rr(-1,1)]);
   let ay=v3.norm(v3.add(v3.mul(d,.8),[rr(-.5,.5),rr(-.9,.3),rr(-.5,.5)]));const s=size*rr(.7,1.3);const n=v3.norm(v3.add(v3.sub(p,crown),[0,1.5,0]));
   card(mb,p,v3.mul(ax,s*.75),v3.mul(ay,s),0,n,1,.45+.55*sat(v3.len(v3.sub(p,c))/rad))}};
 let H;
 if(kind===4){H=rr(9,13);const tp=TP=trunkPts(H,rr(.13,.19),.035,.05,14);tube(mb,tp,9,0,.3,{uRep:2,flare:FL=flare(.35,5,rr(0,6))});const crown=[tp[tp.length-1].p[0],H*.8,tp[tp.length-1].p[2]];
  for(let b=0;b<7;b++){const t=rr(.45,.95),o=at(tp,t),an=b/7*6.283+rr(-.5,.5),len=rr(1.4,2.8)*(1.3-t*.6),el=rr(.5,1.05);const dir=[Math.cos(an)*Math.cos(el),Math.sin(el),Math.sin(an)*Math.cos(el)],bp=[];
   for(let k=0;k<=4;k++){const u=k/4;bp.push({p:[o.p[0]+dir[0]*len*u,o.p[1]+dir[1]*len*u-.3*u*u,o.p[2]+dir[2]*len*u],r:mix(o.r*.4,.015,u)})}tube(mb,bp,5,0,.3,{uRep:1});for(const u of[.65,1]){const q=at(bp,u);leafBall(q.p,rr(.7,1.1),14,rr(.7,1),crown)}}
  leafBall([crown[0],H+.2,crown[2]],1.2,18,.9,crown)}
 else if(kind===5){H=rr(4.5,8);const tp=TP=trunkPts(H,rr(.3,.45),rr(.15,.22),.05,10);tube(mb,tp,12,0,.2,{uRep:3,flare:FL=flare(1,5,rr(0,6))});
  for(let b=0;b<5;b++){const t=rr(.3,.92),o=at(tp,t),an=rr(0,6.283),len=rr(.5,1.9),el=rr(-.15,.55);const dir=[Math.cos(an)*Math.cos(el),Math.sin(el),Math.sin(an)*Math.cos(el)],bp=[],wz=rr(0,6);
   for(let k=0;k<=4;k++){const u=k/4;bp.push({p:[o.p[0]+dir[0]*len*u+Math.sin(u*4+wz)*.08,o.p[1]+dir[1]*len*u+.15*u*u,o.p[2]+dir[2]*len*u+Math.cos(u*3+wz)*.08],r:mix(o.r*.36,.03,u)})}tube(mb,bp,6,0,.3,{uRep:1})}
  {const tpp=tp[tp.length-1],b=mb.vert([tpp.p[0],tpp.p[1]-.25,tpp.p[2]],[0,1,0],.5,.5,8,0,0,.5);const rg=[];for(let j=0;j<=12;j++){const a=j/12*6.283;rg.push(mb.vert([tpp.p[0]+Math.cos(a)*tpp.r,tpp.p[1]+(j%2?.0:-.02),tpp.p[2]+Math.sin(a)*tpp.r],[0,1,0],.5+.5*Math.cos(a),.5+.5*Math.sin(a),8,1,0,.6))}for(let j=0;j<12;j++)mb.tri(b,rg[j],rg[j+1])}}
 else if(kind===6){H=rr(7,9.5);const r0=rr(.5,.7);const tp=TP=trunkPts(H,r0,.12,.09,14);tube(mb,tp,14,0,.2,{uRep:4,flare:FL=flare(1.4,5,rr(0,6))});const crown=[tp[tp.length-1].p[0],H*.75,tp[tp.length-1].p[2]];
  for(let b=0;b<6;b++){const t=rr(.25,.72),o=at(tp,t),an=b/6*6.283+rr(-.4,.4),len=rr(3.4,5.8)*(1.2-t*.5),el=rr(.1,.5),ph=rr(0,6);const dir=[Math.cos(an)*Math.cos(el),Math.sin(el),Math.sin(an)*Math.cos(el)],sd=[-dir[2],0,dir[0]],bp=[];
   for(let k=0;k<=7;k++){const u=k/7,wg=Math.sin(u*5+ph)*.32*u;bp.push({p:[o.p[0]+dir[0]*len*u+sd[0]*wg,o.p[1]+dir[1]*len*u+.9*u*u+Math.cos(u*4+ph)*.15*u,o.p[2]+dir[2]*len*u+sd[2]*wg],r:mix(o.r*.5,.05,u)})}
   tube(mb,bp,7,0,.25,{uRep:1});for(const u of[.5,.75,1]){const q=at(bp,u);leafBall(q.p,rr(1.3,1.9),24,rr(1.2,1.6),crown)}}
  leafBall([crown[0],H+.3,crown[2]],2.2,30,1.5,crown)}
 else if(kind===3){H=rr(10,14);const r0=rr(.32,.46);const tp=TP=trunkPts(H,r0,.07,.03,16);tube(mb,tp,12,0,.22,{uRep:3,flare:FL=flare(1.1,5,rr(0,6))});const crown=[tp[tp.length-1].p[0],H*.78,tp[tp.length-1].p[2]];
  const nb=7;for(let b=0;b<nb;b++){const t=rr(.42,.92),o=at(tp,t),an=b/nb*6.283+rr(-.4,.4),len=rr(2.6,4.6)*(1.25-t*.6),el=rr(.25,.75);
   const dir=[Math.cos(an)*Math.cos(el),Math.sin(el),Math.sin(an)*Math.cos(el)],bp=[];for(let k=0;k<=5;k++){const u=k/5;bp.push({p:[o.p[0]+dir[0]*len*u,o.p[1]+dir[1]*len*u+.5*u*u,o.p[2]+dir[2]*len*u],r:mix(o.r*.42,.03,u)})}
   tube(mb,bp,6,0,.3,{uRep:1});for(const u of[.55,.8,1]){const q=at(bp,u);leafBall(q.p,rr(1.1,1.7),26,rr(1.1,1.6),crown)}}
  leafBall([crown[0],H+.4,crown[2]],2,34,1.5,crown)}
 else if(kind===2){H=rr(14,19);const tp=TP=trunkPts(H,rr(.26,.36),.04,.012,14);tube(mb,tp,10,0,.22,{uRep:2,flare:FL=flare(.7,6,rr(0,6))});const y0=rr(2.6,4.4);let y=y0,ph=0;
  while(y<H-.2){const t=(y-y0)/(H-y0),len=mix(4.2,.5,Math.pow(t,.85))*rr(.85,1.1),o=at(tp,(y+.6)/(H+.6));const nb=t<.85?5:4;ph+=1.1;
   for(let b=0;b<nb;b++){const an=b/nb*6.283+ph+rr(-.25,.25),dir=[Math.cos(an),0,Math.sin(an)];const pts=arch(o.p,dir,len,.12,.42+.2*(1-t),4);const side=[-dir[2],0,dir[0]];
    strip(mb,pts,u=>len*.62*(1-.25*u)+.05,[0,1,0],1,dir,1,.5+.5*t);strip(mb,pts.map(p=>[p[0],p[1]-.05*len,p[2]]),u=>len*.4,side,1,dir,1,.4+.4*t)}
   y+=mix(1.25,.6,t)}
  for(let b=0;b<4;b++){const o=at(tp,rr(.1,.2)),an=rr(0,6.28),l=rr(.5,1.2);tube(mb,[{p:o.p,r:.03},{p:[o.p[0]+Math.cos(an)*l,o.p[1]-.1,o.p[2]+Math.sin(an)*l],r:.012}],4,0,.4,{uRep:1})}}
 else if(kind===0){H=rr(15,21);const r0=rr(.7,1.05);const tp=TP=trunkPts(H,r0,r0*.38,.02,18);tube(mb,tp,16,0,.16,{uRep:5,flare:FL=flare(1.5,6,rr(0,6))});const crown=[tp[tp.length-1].p[0],H*.9,tp[tp.length-1].p[2]];
  for(let b=0;b<6;b++){const t=rr(.6,.98),o=at(tp,t),an=b/6*6.283+rr(-.4,.4),len=rr(3.5,6),el=rr(.2,.6);const dir=[Math.cos(an)*Math.cos(el),Math.sin(el),Math.sin(an)*Math.cos(el)],bp=[];
   for(let k=0;k<=5;k++){const u=k/5;bp.push({p:[o.p[0]+dir[0]*len*u,o.p[1]+dir[1]*len*u+.6*u*u,o.p[2]+dir[2]*len*u],r:mix(o.r*.4,.05,u)})}tube(mb,bp,7,0,.25,{uRep:2});
   for(const u of[.5,.78,1]){const q=at(bp,u);leafBall(q.p,rr(1.5,2.2),28,rr(1.4,1.9),crown)}}
  leafBall([crown[0],H+1,crown[2]],2.6,40,1.8,crown);
  for(let b=0;b<5;b++){const y=rr(.8,5),an=rr(0,6.28),o=at(tp,(y+.6)/(H+.6));const c=[o.p[0]+Math.cos(an)*o.r*.92,y,o.p[2]+Math.sin(an)*o.r*.92];const w=rr(.25,.5);  // shelf fungus as a small bracket
   const a=mb.vert([c[0]-Math.sin(an)*w,c[1],c[2]+Math.cos(an)*w],[0,1,0],0,0,3,.5,0,1),b2=mb.vert([c[0]+Math.sin(an)*w,c[1],c[2]-Math.cos(an)*w],[0,1,0],1,0,3,.5,0,1),d=mb.vert([c[0]+Math.cos(an)*w*1.1,c[1]-.03,c[2]+Math.sin(an)*w*1.1],[0,1,0],.5,1,3,.05,0,1);mb.tri(a,d,b2);
   const e=mb.vert([c[0],c[1]-.12,c[2]],[0,-1,0],.5,.2,4,.2,0,.7);mb.tri(a,b2,e);mb.tri(a,e,d);mb.tri(e,b2,d)}}
 else{H=rr(2.4,5);const tp=TP=trunkPts(H,rr(.13,.18),.11,.05,10);tube(mb,tp,9,0,.5,{uRep:2,flare:FL=flare(.5,7,0)});const top=tp[tp.length-1].p;const nf=13;
  for(let f=0;f<nf;f++){const an=f/nf*6.283+rr(-.2,.2),len=rr(2,2.9),dir=[Math.cos(an),0,Math.sin(an)];const young=f%4===3;const pts=arch([top[0],top[1]-.05,top[2]],dir,len*(young?.6:1),young?1.3:rr(.5,.85),young?.5:rr(.75,1.05),7);
   strip(mb,pts,u=>len*.42*(.25+.75*Math.sin(Math.min(1,u*1.15)*3.1416*.9)+.05),[0,1,0],2,dir,1,.75)}}
 const m=mb.build();m.H=H;m.trunk=(y,an)=>{const t=Math.pow(sat((y+.6)/(H+.6)),1/1.15),o=at(TP,t);return[o.p[0],o.p[2],o.r*FL(y,an)]};return m}
function fernMesh(seed){const R=rng(seed*31+3),mb=new MB(),nf=9;for(let f=0;f<nf;f++){const an=f/nf*6.283+R()*.5,len=.55+R()*.4,dir=[Math.cos(an),0,Math.sin(an)];
  strip(mb,arch([dir[0]*.03,.02,dir[2]*.03],dir,len,.9+R()*.6,.85+R()*.4,6),u=>len*.36*(.3+.7*Math.sin(Math.min(1,u*1.1)*2.9))+.02,[0,1,0],2,dir,1,1)}return mb.build()}
function shrubMesh(seed){const R=rng(seed*57+9),mb=new MB();for(let s=0;s<7;s++){const an=R()*6.283,el=.5+R()*.8,len=.5+R()*.6,dir=[Math.cos(an)*Math.cos(el),Math.sin(el),Math.sin(an)*Math.cos(el)];
  const pts=[];for(let k=0;k<=3;k++){const u=k/3;pts.push({p:[dir[0]*len*u,dir[1]*len*u-.12*u*u,dir[2]*len*u],r:mix(.018,.006,u)})}tube(mb,pts,4,0,1,{uRep:1});
  for(let c=0;c<5;c++){const u=.3+.7*R(),p=[dir[0]*len*u,dir[1]*len*u-.12*u*u,dir[2]*len*u];const a2=R()*6.283;const ay=v3.norm([dir[0]+Math.cos(a2)*.9,dir[1]*.6+.35,dir[2]+Math.sin(a2)*.9]);const ax=v3.norm(v3.cross(ay,[R()-.5,1,R()-.5]));
   const sz=.3+R()*.22;card(mb,p,v3.mul(ax,sz*.7),v3.mul(ay,sz),3,v3.norm(v3.add(p,[0,.5,0])),1,.6+.4*u)}}return mb.build()}
function grassMesh(seed,nb,o){o=o||{};const R=rng(seed*91+1),mb=new MB();const H0=o.h0||.5,H1=o.h1||1,W0=o.w0||.016,W1=o.w1||.028,L0=o.l0===undefined?.15:o.l0,L1=o.l1||.65,RD=o.rad||.09;for(let b=0;b<nb;b++){const an=R()*6.283,rad=R()*RD,h=H0+R()*(H1-H0),lean=L0+R()*(L1-L0),w=W0+R()*(W1-W0),fa=an+R()*1.2-.6;
  const o=[Math.cos(an)*rad,0,Math.sin(an)*rad],d=[Math.cos(fa),0,Math.sin(fa)],sd=[-d[2]*w,0,d[0]*w];const base=mb.v.length/12,ns=4;
  for(let k=0;k<=ns;k++){const t=k/ns,y=h*t*(1-.25*lean*t),off=lean*h*t*t*.7,ww=1-t*t*.92;const p=[o[0]+d[0]*off,y-.02,o[2]+d[2]*off];const n=v3.norm([d[0]*(.5+t)*-.6,1,d[2]*(.5+t)*-.6]);
   mb.vert([p[0]-sd[0]*ww,p[1],p[2]-sd[2]*ww],n,0,t,6,t,t*t,t);mb.vert([p[0]+sd[0]*ww,p[1],p[2]+sd[2]*ww],n,1,t,6,t,t*t,t)}
  for(let k=0;k<ns;k++){const a=base+k*2;mb.quad(a,a+1,a+3,a+2)}}return mb.build()}
function rockMesh(seed,fy){const mb=new MB(),A=12,B=8,sx=1,sy=(.55+ih(seed,1,3)*.3)*(fy||1),sz=.7+ih(seed,2,3)*.5;for(let j=0;j<=B;j++)for(let i=0;i<=A;i++){const th=i/A*6.28318,ph=j/B*3.14159;
   let d=[Math.sin(ph)*Math.cos(th),Math.cos(ph),Math.sin(ph)*Math.sin(th)];const ii=i%A;const dd=[Math.sin(ph)*Math.cos(ii/A*6.28318),Math.cos(ph),Math.sin(ph)*Math.sin(ii/A*6.28318)];
   let r=.7+.5*fbm(dd[0]*1.3+7+seed*9,dd[1]*1.3+dd[2]*1.7,seed+40,3)+.12*vnoise(dd[0]*5+dd[2]*3,dd[1]*5-dd[2]*2,seed+50);if(j===0||j===B)r=.95;
   const p=[dd[0]*r*sx,Math.max(-.25,dd[1]*r*sy),dd[2]*r*sz];mb.vert(p,d,i/A*2,j/B,5,0,0,.5+.5*sat(p[1]*2+.5))}
 for(let j=0;j<B;j++)for(let i=0;i<A;i++){const a=j*(A+1)+i;mb.quad(a,a+1,a+A+2,a+A+1)}mb.normals(0,0);
 for(let j=0;j<=B;j++){const a=(j*(A+1))*12,b=(j*(A+1)+A)*12;for(let q=3;q<6;q++){const m=(mb.v[a+q]+mb.v[b+q])/2;mb.v[a+q]=mb.v[b+q]=m}}return mb.build()}
function logMesh(seed,stump){const R=rng(seed*13+77),mb=new MB();const len=stump?.45+R()*.5:2.6+R()*2.6,r=stump?.3+R()*.25:.2+R()*.14,pts=[],n=stump?4:8;
 for(let k=0;k<=n;k++){const t=k/n;pts.push(stump?{p:[0,-.3+(len+.3)*t,0],r:r*(1-.08*t)}:{p:[(t-.5)*len,r*.55+Math.sin(t*3)*.05,Math.sin(t*2.2+seed)*.18],r:r*(1-.18*t)})}
 tube(mb,pts,12,0,.3,{uRep:3,flare:stump?((y,an)=>1+.9*Math.exp(-Math.max(0,y+.1)*4)*(.35+.9*Math.pow(.5+.5*Math.cos(an*5+seed),2))):null});
 const cap=(c,rad,nrm,ax,ay)=>{const b=mb.vert(c,nrm,.5,.5,8,0,0,1);const ring=[];for(let j=0;j<=12;j++){const a=j/12*6.283,jit=1+(stump?.0:.0);ring.push(mb.vert([c[0]+(ax[0]*Math.cos(a)+ay[0]*Math.sin(a))*rad*jit,c[1]+(ax[1]*Math.cos(a)+ay[1]*Math.sin(a))*rad,c[2]+(ax[2]*Math.cos(a)+ay[2]*Math.sin(a))*rad],nrm,.5+.5*Math.cos(a),.5+.5*Math.sin(a),8,1,0,1))}
  for(let j=0;j<12;j++)mb.tri(b,ring[j],ring[j+1])};
 if(stump)cap([0,len,0],r*.92,[0,1,0],[1,0,0],[0,0,1]);else{cap(pts[0].p,pts[0].r,[-1,0,0],[0,1,0],[0,0,1]);cap(pts[n].p,pts[n].r,[1,0,0],[0,1,0],[0,0,1])}const m=mb.build();m.len=len;m.pt=t=>{const f=sat(t)*n,i=Math.min(n-1,Math.floor(f)),u=f-i;return{p:[0,1,2].map(q=>mix(pts[i].p[q],pts[i+1].p[q],u)),r:mix(pts[i].r,pts[i+1].r,u)}};return m}
function padMesh(){const mb=new MB(),c=mb.vert([0,.012,0],[0,1,0],.5,.5,7,0,0,1),S=20,ring=[];for(let j=0;j<=S;j++){const a=.22+j/S*(6.283-.44);ring.push(mb.vert([Math.cos(a),.004,Math.sin(a)],[Math.cos(a)*.12,1,Math.sin(a)*.12],.5+.5*Math.cos(a),.5+.5*Math.sin(a),7,1,0,1))}
 for(let j=0;j<S;j++)mb.tri(c,ring[j+1],ring[j]);return mb.build()}
function lilyMesh(){const mb=new MB();for(let ring=0;ring<3;ring++){const np=[9,7,5][ring],el=[.35,.8,1.2][ring],len=[.5,.42,.3][ring];for(let k=0;k<np;k++){const a=k/np*6.283+ring*.4,d=[Math.cos(a),0,Math.sin(a)],s=[-d[2],0,d[0]];const base=mb.v.length/12;
   for(let q=0;q<=3;q++){const t=q/3,rr2=len*t*Math.cos(el)*(1-.2*t),y=.03+len*t*Math.sin(el)*(.6+.4*t),w=.11*Math.sin(Math.min(1,t*1.15+.12)*3.0)*(ring?0.8:1);const p=[d[0]*rr2,y,d[2]*rr2];const n=v3.norm([-d[0]*.5,1,-d[2]*.5]);
    mb.vert([p[0]-s[0]*w,p[1],p[2]-s[2]*w],n,0,t,10,t,0,.6+.4*t);mb.vert([p[0]+s[0]*w,p[1],p[2]+s[2]*w],n,1,t,10,t,0,.6+.4*t)}
   for(let q=0;q<3;q++){const b=base+q*2;mb.quad(b,b+1,b+3,b+2)}}}return mb.build()}
function vineMesh(){const mb=new MB(),n=8;for(const q of[0,1]){const sx=q?0:.011,sz=q?.011:0,base=mb.v.length/12;for(let k=0;k<=n;k++){const t=k/n,bx=Math.sin(t*5)*.02*t;mb.vert([bx-sx,-t,-sz],[0,.3,1],0,t*6,15,0,t*t*.1,1);mb.vert([bx+sx,-t,sz],[0,.3,1],1,t*6,15,0,t*t*.1,1)}for(let k=0;k<n;k++){const a=base+k*2;mb.quad(a,a+1,a+3,a+2)}}
 for(let k=0;k<5;k++){const t=.15+k*.17,an=k*2.4,ax=[Math.cos(an)*.11,0,Math.sin(an)*.11],ay=[Math.cos(an+1.5)*.05,-.05,Math.sin(an+1.5)*.05];card(mb,[Math.sin(t*5)*.02*t,-t,0],ax,ay,3,[0,1,0],t*t*.1,1)}
 const S=10,bx=Math.sin(5)*.02;for(let j=0;j<=6;j++){const ph=j/6*3.14159,r=Math.sin(ph)*.05,y=-1-.016+Math.cos(ph)*.016;for(let i=0;i<=S;i++){const a=i/S*6.28318;mb.vert([bx+Math.cos(a)*r,y,Math.sin(a)*r],[Math.cos(a)*Math.sin(ph),Math.cos(ph),Math.sin(a)*Math.sin(ph)],i/S,j/6,14,0,.1,1)}}
 const b0=mb.v.length/12-7*(S+1);for(let j=0;j<6;j++)for(let i=0;i<S;i++){const a=b0+j*(S+1)+i;mb.quad(a,a+1,a+S+2,a+S+1)}return mb.build()}
function lanternMesh(){const mb=new MB();lathe(mb,[[0,0,0],[.25,.02,.05],[.42,.25,.3],[.45,.5,.5],[.4,.78,.8],[.25,.95,.95],[0,.97,1]],12,11,1,()=>1);return mb.build()}
function wingMesh(kind){const mb=new MB();for(const sd of[-1,1]){const a=mb.vert([0,0,-.6],[0,1,0],0,0,12,kind,0,1),b=mb.vert([sd,0,-.6],[0,1,0],1,0,12,kind,0,1),c=mb.vert([sd,0,.6],[0,1,0],1,1,12,kind,0,1),d=mb.vert([0,0,.6],[0,1,0],0,1,12,kind,0,1);mb.quad(a,b,c,d)}return mb.build()}
function flowerMesh(){const mb=new MB();const a=mb.vert([-.006,0,0],[0,.6,.8],0,0,6,.2,0,.5),b=mb.vert([.006,0,0],[0,.6,.8],1,0,6,.2,0,.5),c=mb.vert([.004,1,0],[0,.6,.8],1,1,6,.6,.6,1),d=mb.vert([-.004,1,0],[0,.6,.8],0,1,6,.6,.6,1);mb.quad(a,b,c,d);
 const s=.34;const n=[0,1,0];const q=[[-s,1.0,-s,0,0],[s,1.02,-s,1,0],[s,1.04,s,1,1],[-s,1.02,s,0,1]].map(v=>mb.vert([v[0],v[1],v[2]],n,v[3],v[4],9,4,.6,1));mb.quad(q[0],q[1],q[2],q[3]);return mb.build()}

// mushrooms that grow out of bark: 0 oyster fan, 1 hoof bracket, 2 small cap on a bent stem, 3 thin wavy tiers. Origin sits on the bark, +z points out.
function arcLathe(mb,prof,S,part,uRep,a0,a1,xf,wave,shade){const base=mb.v.length/12,n=prof.length;
 for(let k=0;k<n;k++){const a=prof[Math.max(0,k-1)],b=prof[Math.min(n-1,k+1)];const dr=b[0]-a[0],dy=b[1]-a[1],l=Math.hypot(dr,dy)||1,nr=dy/l,ny=-dr/l;
  for(let j=0;j<=S;j++){const t=a0+(a1-a0)*j/S,c=Math.cos(t),s=Math.sin(t),r=prof[k][0]*(wave?wave(t):1);
   mb.vert(xf([r*c,prof[k][1],r*s],0),xf([nr*c,ny,nr*s],1),j/S*uRep,prof[k][2],part,prof[k][2],0,shade?shade(prof[k]):1)}}
 for(let k=0;k<n-1;k++)for(let j=0;j<S;j++){const a=base+k*(S+1)+j;mb.quad(a,a+S+1,a+S+2,a+1)}}
function bracketMesh(kind){const mb=new MB();const XF=(tilt,off)=>{const c=Math.cos(tilt),s=Math.sin(tilt);return(p,nrm)=>{const y=p[1]*c+p[2]*s,z=p[2]*c-p[1]*s;return nrm?[p[0],y,z]:[p[0]+off[0],y+off[1],z+off[2]]}};
 const PI=3.14159;
 if(kind===0){const xf=XF(.28,[0,0,-.06]),wv=t=>1+.07*Math.sin(t*5+1)+.04*Math.sin(t*11);
  arcLathe(mb,[[.04,-.24,0],[.3,-.11,.35],[.7,-.035,.75],[1,0,1]],16,4,.5,-.4,PI+.4,xf,wv,p=>.6+.4*p[2]);
  arcLathe(mb,[[1,0,0],[1.012,.03,.04],[.9,.1,.2],[.6,.165,.5],[.3,.16,.8],[0,.11,1]],16,3,1,-.4,PI+.4,xf,wv)}
 else if(kind===1){const xf=XF(0,[0,0,-.05]);
  arcLathe(mb,[[0,-.2,0],[.5,-.11,.5],[1,0,1]],14,4,.5,-.25,PI+.25,xf,null,p=>.6+.4*p[2]);
  arcLathe(mb,[[1,0,0],[1.02,.05,.05],[.86,.2,.3],[.52,.36,.65],[.16,.5,.9],[0,.56,1]],14,3,1,-.25,PI+.25,xf,null)}
 else if(kind===2){tube(mb,[{p:[0,-.02,-.12],r:.085},{p:[0,.05,.16],r:.08},{p:[0,.2,.38],r:.072},{p:[0,.44,.5],r:.065}],8,2,1,{uRep:1});
  const xf=XF(.22,[0,.44,.5]),cp=[[.5,0,0],[.512,.02,.04]];for(let k=1;k<=8;k++){const a=k/8*1.5708;cp.push([.512*Math.cos(a),.02+.3*Math.sin(a),.04+.96*k/8])}
  arcLathe(mb,[[.06,.03,0],[.3,-.03,.5],[.5,0,1]],14,4,1,0,2*PI,xf,null,p=>.6+.4*p[2]);arcLathe(mb,cp,14,3,2,0,2*PI,xf,null)}
 else{const xf=XF(.1,[0,0,-.05]),wv=t=>1+.13*Math.sin(t*7)+.06*Math.sin(t*13+2);
  arcLathe(mb,[[0,-.045,0],[1,-.012,1]],18,4,.5,-.25,PI+.25,xf,wv,p=>.6+.4*p[2]);
  arcLathe(mb,[[1,0,0],[.98,.025,.05],[.6,.06,.5],[0,.09,1]],18,3,1,-.25,PI+.25,xf,wv)}
 return mb.build()}

// real ivy: stems that creep up one tree's trunk and carry leaf cards. style 0 few big lobed leaves, 1 a dense mat, 2 a spiral climber
function ivyMesh(m,seed,style){const R=rng(seed*977+style*31+11),rr=(a,b)=>a+(b-a)*R(),mb=new MB();
 const P=(y,an,off)=>{const t=m.trunk(y,an),r=t[2]+off;return[t[0]-Math.cos(an)*r,y,t[1]+Math.sin(an)*r]};
 const top=Math.min(m.H*.7,[rr(4,7.5),rr(3,6.5),rr(5,9)][style]),shape=style===1?1:style===0?(R()<.5?2:0):(R()<.5?1:0);
 const lsize=()=>style===0?rr(.2,.36):style===1?rr(.09,.2):rr(.12,.25);
 const leaf=(y,an,size)=>{if(y<.05||y>top+.3)return;const N=[-Math.cos(an),0,Math.sin(an)],T=[Math.sin(an),0,Math.cos(an)],ph=-1.5708+rr(-1.35,1.35),c=Math.cos(ph),sn=Math.sin(ph);
  const lift=rr(.15,.5),ay=[(T[0]*c+N[0]*lift)*size,sn*size,(T[2]*c+N[2]*lift)*size],ax=[-T[0]*sn*size*.95,c*size*.95,-T[2]*sn*size*.95];
  const b=P(y,an,rr(.02,.06));card(mb,[b[0]-ay[0]*.25,b[1]-ay[1]*.25,b[2]-ay[2]*.25],ax,ay,shape,v3.norm([N[0],.45,N[2]]),0,rr(.6,1),17)};
 const stem=(y0,an0,len,r0,depth,th0)=>{const pts=[];let y=y0,an=an0,th=th0;const n=Math.ceil(len/.14),bias=depth?th0:style===2?rr(.35,.75)*(R()<.5?-1:1):rr(-.12,.12);
  for(let k=0;k<=n&&y<top&&y>-.2;k++){const u=k/n,tr=Math.max(.06,m.trunk(y,an)[2]);pts.push({p:P(y,an,.012),r:mix(r0,r0*.3,u)});
   const nl=style===1?3:style===0?(k%2):1+(R()<.4?1:0),sp=style===1?.3:.09;for(let q=0;q<nl;q++)leaf(y+rr(-.07,.07),an+rr(-sp,sp)/tr,lsize()*(1-.35*u));
   if(depth<1&&k>2&&R()<(style===1?.2:.11))stem(y,an,rr(.5,1.7),r0*.6,depth+1,rr(.5,1.25)*(R()<.5?-1:1));
   th+=rr(-.2,.2)+(bias-th)*.2;y+=.14*Math.cos(th);an+=.14*Math.sin(th)/tr}
  if(pts.length>1)tube(mb,pts,4,16,1,{uRep:1})};
 const ns=style===1?5+Math.floor(R()*3):style===0?2+Math.floor(R()*2):2+Math.floor(R()*2),a0=rr(0,6.28),arc=style===1?rr(1.5,3.2):6.28;
 for(let q=0;q<ns;q++)stem(-.15,a0+arc*(q/ns)+rr(-.3,.3),top*rr(.55,1)+.2,style===0?.014:.011,0,0);
 return mb.build()}

// a stone arch that spans the path, and a slab of high leaves for the canopy
function archMesh(){const pts=[],n=18;for(let k=0;k<=n;k++){const a=k/n*3.14159;pts.push({p:[Math.cos(a)*4.3+Math.sin(k*1.7)*.25,Math.sin(a)*7.6-.8+Math.sin(k*2.3)*.2,Math.sin(k*1.1)*.45],r:1.05+.38*Math.sin(k*1.9+1)+.2*Math.sin(k*4.3)})}
 const mb=new MB();tube(mb,pts,10,5,.14,{uRep:3});return mb.build()}
function canopyMesh(seed){const R=rng(seed*53+9),rr=(a,b)=>a+(b-a)*R(),mb=new MB();for(let k=0;k<44;k++){const a=rr(0,6.283),d=Math.sqrt(R())*3.4,p=[Math.cos(a)*d,rr(-.7,.7)*(1-d/4.5),Math.sin(a)*d];
  const ax=v3.norm([rr(-1,1),rr(-.25,.25),rr(-1,1)]),ay=v3.norm([rr(-1,1),rr(-.5,.2),rr(-1,1)]),sz=rr(1.5,2.5);card(mb,p,v3.mul(ax,sz*.8),v3.mul(ay,sz),R()<.6?0:3,v3.norm([p[0]*.15,1,p[2]*.15]),.6,rr(.45,.9))}return mb.build()}

// ---- path furniture, creatures and overhead boughs
function boxM(mb,c,h,part,e1){const F=[[[1,0,0],[0,1,0],[0,0,1]],[[-1,0,0],[0,0,1],[0,1,0]],[[0,1,0],[0,0,1],[1,0,0]],[[0,-1,0],[1,0,0],[0,0,1]],[[0,0,1],[1,0,0],[0,1,0]],[[0,0,-1],[0,1,0],[1,0,0]]];
 for(const [n,u,v] of F){const P=(a,b)=>[c[0]+(n[0]+u[0]*a+v[0]*b)*h[0],c[1]+(n[1]+u[1]*a+v[1]*b)*h[1],c[2]+(n[2]+u[2]*a+v[2]*b)*h[2]];const su=Math.abs(u[0]*h[0]+u[1]*h[1]+u[2]*h[2])*1.2,sv=Math.abs(v[0]*h[0]+v[1]*h[1]+v[2]*h[2])*1.2;
  const a=mb.vert(P(-1,-1),n,0,0,part,e1||0,0,1),b=mb.vert(P(1,-1),n,su,0,part,e1||0,0,1),d=mb.vert(P(1,1),n,su,sv,part,e1||0,0,1),e=mb.vert(P(-1,1),n,0,sv,part,e1||0,0,1);mb.quad(a,b,d,e)}}
function blobM(mb,c,r,part,e1,S){S=S||8;const T=6,base=mb.v.length/12;for(let j=0;j<=T;j++){const ph=j/T*3.14159;for(let i=0;i<=S;i++){const a=i/S*6.28318,n=[Math.cos(a)*Math.sin(ph),Math.cos(ph),Math.sin(a)*Math.sin(ph)];mb.vert([c[0]+n[0]*r[0],c[1]+n[1]*r[1],c[2]+n[2]*r[2]],v3.norm([n[0]/r[0],n[1]/r[1],n[2]/r[2]]),i/S,j/T,part,e1,0,1)}}
 for(let j=0;j<T;j++)for(let i=0;i<S;i++){const a=base+j*(S+1)+i;mb.quad(a,a+S+1,a+S+2,a+1)}}
function plankMesh(){const mb=new MB();for(let k=0;k<4;k++)boxM(mb,[(k%2?.03:-.02),0,-.375+k*.25],[.78-(k%3)*.03,.025,.105],0);for(const sx of[-.55,.55])boxM(mb,[sx,-.07,0],[.05,.045,.5],0);for(const sx of[-.72,.72])boxM(mb,[sx,-.65,.3],[.055,.75,.055],0);return mb.build()}
function stoneMesh(){const mb=new MB();lathe(mb,[[0,-1.5,0],[.8,-1.5,.1],[.98,-.5,.4],[1,-.12,.7],[.9,-.02,.85],[.5,0,.95],[0,.01,1]],9,5,2,()=>1);return mb.build()}
function frogMesh(){const mb=new MB();blobM(mb,[0,.17,0],[.3,.17,.24],19,0);blobM(mb,[.24,.21,0],[.17,.12,.18],19,0);for(const s of[-1,1]){blobM(mb,[.3,.32,s*.1],[.06,.06,.06],19,1,6);blobM(mb,[-.14,.08,s*.23],[.18,.08,.1],19,0,6);blobM(mb,[.2,.05,s*.2],[.1,.05,.06],19,0,6)}return mb.build()}
function boughMesh(seed){const R=rng(seed*211+17),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),n=10,len=rr(6.5,8.5);const pts=arch([0,0,0],[1,0,rr(-.15,.15)],len,rr(.3,.45),rr(.38,.5),n);
 tube(mb,pts.map((p,k)=>({p,r:.17*(1-k/n*.82)})),6,0,1);
 for(let k=0;k<3;k++){const t0=.3+k*.2,o=pts[Math.round(t0*n)],sd=k%2?1:-1;const tw=arch(o,[.5,0,sd*rr(.6,1)],rr(1.6,2.6),.3,.3,5);tube(mb,tw.map((p,q)=>({p,r:.05*(1-q/5*.7)})),5,0,1);pts.push(tw[3],tw[5])}
 for(let k=0;k<26;k++){const o=pts[2+Math.floor(R()*(pts.length-2))],p=[o[0]+rr(-.5,.5),o[1]+rr(-.15,.35),o[2]+rr(-.6,.6)];const ax=v3.norm([rr(-1,1),rr(-.25,.25),rr(-1,1)]),ay=v3.norm([rr(-1,1),rr(-.6,.1),rr(-1,1)]),sz=rr(1.1,1.9);card(mb,p,v3.mul(ax,sz*.8),v3.mul(ay,sz),R()<.6?0:3,[0,1,0],.6,rr(.5,.9))}
 for(let k=0;k<16;k++){const o=pts[1+Math.floor(R()*(n-1))],L=rr(.5,1.9),w=rr(.05,.12),an=rr(0,3.14),dx=Math.cos(an)*w,dz=Math.sin(an)*w,ox=rr(-.1,.1),oz=rr(-.15,.15),base=mb.v.length/12,ns=4;
  for(let q=0;q<=ns;q++){const t=q/ns,ww=1-t*.6;mb.vert([o[0]+ox-dx*ww,o[1]-L*t,o[2]+oz-dz*ww],[dz,.2,-dx],0,t*L*3,20,k*.37%1,t*t*.5,1);mb.vert([o[0]+ox+dx*ww,o[1]-L*t,o[2]+oz+dz*ww],[dz,.2,-dx],1,t*L*3,20,k*.37%1,t*t*.5,1)}for(let q=0;q<ns;q++){const a=base+q*2;mb.quad(a,a+1,a+3,a+2)}}
 return mb.build()}

function boatMesh(){const mb=new MB(),NS=16,L=1.7,v0=mb.v.length/12,i0=mb.i.length;const prof=[[-1,1],[-.9,.5],[-.55,.1],[0,0],[.55,.1],[.9,.5],[1,1]];
 // a slim crescent hull: bow and stern sweep up to points, the bow higher
 for(let k=0;k<=NS;k++){const t=k/NS*2-1,at=Math.abs(t),wd=.46*Math.pow(Math.max(0,1-at*at),.7)+.012,dp=.36*(1-.45*at*at),rise=(t>0?.62:.4)*at*at*at*at+.05*at*at;for(let q=0;q<prof.length;q++)mb.vert([t*L+(t>0?.12:-.06)*at*at*at*prof[q][1],rise+dp*prof[q][1],prof[q][0]*wd],[0,1,0],q/6,k/NS*4,21,1,0,1)}
 for(let k=0;k<NS;k++)for(let q=0;q<6;q++){const a=v0+k*7+q;mb.quad(a,a+1,a+8,a+7)}mb.normals(v0,i0);
 boxM(mb,[-.6,.27,0],[.1,.018,.4],21,0);boxM(mb,[.3,.27,0],[.1,.018,.42],21,0);boxM(mb,[0,.06,0],[1.1,.012,.2],21,0);
 // lantern pole at the bow: a post and an arm reaching back over the boat
 boxM(mb,[1.38,.95,0],[.018,.62,.018],21,0);boxM(mb,[1.2,1.55,0],[.2,.016,.016],21,0);boxM(mb,[1.04,1.5,0],[.008,.05,.008],21,0);return mb.build()}

// ---- more plants and floor litter (part 22: leaf blades drawn in the shader, kind in e1)
function blade(mb,pts,w,side,shape,sway,ao){const base=mb.v.length/12,n=pts.length;for(let k=0;k<n;k++){const t=k/(n-1),a=pts[Math.max(0,k-1)],b=pts[Math.min(n-1,k+1)],tg=v3.norm(v3.sub(b,a));let s=v3.cross(tg,[0,1,0]);if(v3.len(s)<.25)s=side;s=v3.norm(s);let nn=v3.cross(s,tg);if(nn[1]<0)nn=v3.mul(nn,-1);nn=v3.norm(v3.add(nn,[0,.5,0]));const ww=w(t)*.5;
  mb.vert(v3.sub(pts[k],v3.mul(s,ww)),nn,0,t,22,shape,sway*t*t,ao*(.5+.5*t));mb.vert(v3.add(pts[k],v3.mul(s,ww)),nn,1,t,22,shape,sway*t*t,ao*(.5+.5*t))}
 for(let k=0;k<n-1;k++){const a=base+k*2;mb.quad(a,a+1,a+3,a+2)}}
const leafW=(len,k,p)=>t=>len*k*Math.pow(Math.sin(3.14159*Math.min(1,t*1.04)),p||.8)+.006;
function stalk(mb,o,top,w,shape,sway){const pts=[];for(let k=0;k<=4;k++){const t=k/4;pts.push([mix(o[0],top[0],t*t),mix(o[1],top[1],t),mix(o[2],top[2],t*t)])}blade(mb,pts,()=>w,[1,0,0],shape,sway,1);blade(mb,pts,()=>w,[0,0,1],shape,sway,1)}
function plantMesh(kind,seed){const R=rng(seed*173+kind*31+7),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),D=a=>[Math.cos(a),0,Math.sin(a)];
 if(kind===0){for(let f=0;f<9;f++){const an=f/9*6.283+rr(0,.5),len=rr(.32,.55),d=D(an);blade(mb,arch([d[0]*.02,.01,d[2]*.02],d,len,rr(.7,1.2),rr(.8,1.2),5),leafW(len,.55),d,0,.5,1)}}
 else if(kind===1){stalk(mb,[0,0,0],[rr(-.08,.08),rr(1,1.3),rr(-.08,.08)],.022,4,.6);for(let f=0;f<5;f++){const d=D(f/5*6.283+rr(0,.6)),len=rr(.2,.32);blade(mb,arch([0,.01,0],d,len,.6,.9,4),leafW(len,.45),d,0,.4,1)}
  for(let b=0;b<14;b++){const h=.45+b*.05,d=D(b*2.4),o=[d[0]*.012,h,d[2]*.012];blade(mb,arch(o,d,.065*(1.2-b/14*.5),-.3,1.1,2),t=>.016+.026*t,d,5,.6,1)}}
 else if(kind===2){for(let f=0;f<6;f++){const d=D(rr(0,6.283)),len=rr(1.1,1.9),o=[rr(-.06,.06),0,rr(-.06,.06)];blade(mb,arch(o,d,len*.25,3.6,1.2,5),t=>.032*(1-t*.75),d,1,.8,1)}
  for(let f=0;f<2;f++){const x=rr(-.05,.05),z=rr(-.05,.05),h=rr(1.2,1.6);stalk(mb,[x,0,z],[x+rr(-.05,.05),h,z],.012,4,.7);blobM(mb,[x,h-.1,z],[.028,.11,.028],22,6,6)}}
 else if(kind===3){for(let f=0;f<4;f++){const x=rr(-.12,.12),z=rr(-.12,.12),h=rr(.55,1.05),lx=rr(-.06,.06),lz=rr(-.06,.06);stalk(mb,[x,0,z],[x+lx,h,z+lz],.02,2,.7);
   for(let q=1;q<=5;q++){const t=q/6,p=[x+lx*t*t,h*t,z+lz*t*t];for(let w=0;w<5;w++){const d=D(w/5*6.283+q);blade(mb,[p,[p[0]+d[0]*.13*(1-t*.5),p[1]+.05,p[2]+d[2]*.13*(1-t*.5)]],()=>.007,d,1,.7,1)}}}}
 else if(kind===4){blobM(mb,[0,.02,0],[.3,.11,.26],22,3,9);blobM(mb,[.2,.01,.12],[.17,.08,.15],22,3,7);blobM(mb,[-.16,.01,-.14],[.14,.07,.16],22,3,7)}
 else if(kind===5){for(let c=0;c<4;c++){const d=D(c/4*6.283+rr(0,1)),len=rr(1,1.6),pts=arch([0,0,0],d,len,rr(.7,1),rr(.6,.8),7);blade(mb,pts,()=>.016,d,4,.5,1);
   for(let q=1;q<7;q++){const p=pts[q];for(const sd of[-1,1]){const l=D(Math.atan2(d[2],d[0])+sd*rr(.9,1.5));blade(mb,arch(p,l,rr(.1,.15),.3,.6,2),leafW(.13,.6),l,0,.5,.8)}}}}
 else if(kind===6){const h=rr(1.3,1.9),tx=rr(-.15,.15),tz=rr(-.15,.15);stalk(mb,[0,0,0],[tx,h,tz],.026,4,.8);for(let q=0;q<13;q++){const t=.25+q/13*.75,p=[tx*t*t,h*t,tz*t*t],d=D(q*2.4+rr(0,.5)),len=rr(.18,.28);blade(mb,arch(p,d,len,.5,.7,3),leafW(len,.4),d,1,.9,1)}}
 else if(kind===7){for(let f=0;f<6;f++){const d=D(f/6*6.283+rr(0,.6)),h=rr(.4,.7),out=rr(.08,.2),rc=rr(.07,.1),pts=[];for(let k=0;k<=5;k++){const t=k/5;pts.push([d[0]*out*t*t,h*t,d[2]*out*t*t])}
   for(let k=1;k<=7;k++){const a=k/7*4.4,r=rc*(1-k/7*.75),cx=out+rc;pts.push([d[0]*(cx-Math.cos(a)*r*1.0),h+Math.sin(a)*r,d[2]*(cx-Math.cos(a)*r)])}blade(mb,pts,t=>.04*(1-t*.6),[-d[2],0,d[0]],1,.5,1);
   for(let q=1;q<=3;q++){const p=pts[q];for(const sd of[-1,1]){const l=[-d[2]*sd,0,d[0]*sd];blade(mb,[p,[p[0]+l[0]*.09,p[1]+.02,p[2]+l[2]*.09]],()=>.035,l,1,.5,.8)}}}}
 else{for(let f=0;f<4;f++){const d=D(f/4*6.283+rr(0,.8)),h=rr(.6,1.1),top=[d[0]*.18,h,d[2]*.18];stalk(mb,[d[0]*.03,0,d[2]*.03],top,.022,4,.7);const len=rr(.5,.75);blade(mb,arch(top,d,len,.15,.55,5),leafW(len,.6,.6),d,0,.9,1)}}
 return mb.build()}
function twigMesh(seed){const R=rng(seed*59+3),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),pts=[];for(let k=0;k<=5;k++){const t=k/5;pts.push({p:[(t-.5)*1.2,.02+rr(0,.02),Math.sin(t*4+seed)*.06],r:mix(.02,.008,t)})}tube(mb,pts,4,0,1);
 for(let f=0;f<2;f++){const o=pts[2+f].p,sd=f?1:-1,q=[];for(let k=0;k<=3;k++){const t=k/3;q.push({p:[o[0]+t*.3,o[1]+t*.04,o[2]+sd*t*rr(.2,.35)],r:mix(.012,.005,t)})}tube(mb,q,4,0,1)}return mb.build()}
function coneMesh(){const mb=new MB();blobM(mb,[0,.03,0],[.055,.03,.03],22,7,7);return mb.build()}
function leafpileMesh(seed){const R=rng(seed*83+5),rr=(a,b)=>a+(b-a)*R(),mb=new MB();for(let k=0;k<16;k++){const a=rr(0,6.283),d=Math.sqrt(R())*.35,p=[Math.cos(a)*d,.012+rr(0,.035),Math.sin(a)*d],b=rr(0,6.283),l=rr(.07,.11);blade(mb,[p,[p[0]+Math.cos(b)*l*.5,p[1]+rr(0,.02),p[2]+Math.sin(b)*l*.5],[p[0]+Math.cos(b)*l,p[1]+rr(-.01,.01),p[2]+Math.sin(b)*l]],t=>.06*Math.sin(3.14159*(.15+t*.8)),[1,0,0],8,0,1)}return mb.build()}
function prootMesh(){const mb=new MB(),pts=[];for(let k=0;k<=9;k++){const t=k/9;pts.push({p:[(t-.5)*2.8,-.07+.13*Math.pow(Math.sin(3.14159*t),.6)+.02*Math.sin(t*17),Math.sin(t*5)*.12],r:.05*(.6+.4*Math.sin(3.14159*t))})}tube(mb,pts,5,0,1);return mb.build()}

// ---- village, bridge, tree tunnel and hollow trunks. part 23 = built things (param: 0 timber, 1 stone, 2 shingles, 3 lit window, 4 dark wood, 5 paving, 6 plaster and beams, 8 mossy rail), 24/26 bulbs, 25 wire and patterned lantern, 27 hollow bark
function quadP(mb,a,b,c,d,part,kind,uw,vh,hint,ao){let n=v3.norm(v3.cross(v3.sub(b,a),v3.sub(d,a)));if(hint&&v3.dot(n,hint)<0)n=v3.mul(n,-1);ao=ao||1;mb.quad(mb.vert(a,n,0,0,part,kind,0,ao),mb.vert(b,n,uw,0,part,kind,0,ao),mb.vert(c,n,uw,vh,part,kind,0,ao),mb.vert(d,n,0,vh,part,kind,0,ao))}
function triP(mb,a,b,c,part,kind,hint){let n=v3.norm(v3.cross(v3.sub(b,a),v3.sub(c,a)));if(hint&&v3.dot(n,hint)<0)n=v3.mul(n,-1);const uv=p=>[(Math.abs(n[0])>.5?p[2]:p[0])*1.2,p[1]*1.2];const ua=uv(a),ub=uv(b),uc=uv(c);mb.tri(mb.vert(a,n,ua[0],ua[1],part,kind,0,1),mb.vert(b,n,ub[0],ub[1],part,kind,0,1),mb.vert(c,n,uc[0],uc[1],part,kind,0,1))}
function ringP(mb,prof,S,part,kind,uRep,cx,cz){cx=cx||0;cz=cz||0;const base=mb.v.length/12,n=prof.length;for(let k=0;k<n;k++){const a=prof[Math.max(0,k-1)],b=prof[Math.min(n-1,k+1)];const dr=b[0]-a[0],dy=b[1]-a[1],l=Math.hypot(dr,dy)||1,nr=dy/l,ny=-dr/l;
  for(let j=0;j<=S;j++){const t=j/S*6.28318,c=Math.cos(t),s=Math.sin(t);mb.vert([prof[k][0]*c+cx,prof[k][1],prof[k][0]*s+cz],[nr*c,ny,nr*s],j/S*uRep,prof[k][2],part,kind,0,1)}}
 for(let k=0;k<n-1;k++)for(let j=0;j<S;j++){const a=base+k*(S+1)+j;mb.quad(a,a+S+1,a+S+2,a+1)}}
function bulbM(mb,c,r,part,e1,sw){const S=6,T=4,base=mb.v.length/12;for(let j=0;j<=T;j++){const ph=j/T*3.14159;for(let i=0;i<=S;i++){const a=i/S*6.28318,n=[Math.cos(a)*Math.sin(ph),Math.cos(ph),Math.sin(a)*Math.sin(ph)];mb.vert([c[0]+n[0]*r,c[1]+n[1]*r*1.35,c[2]+n[2]*r],n,i/S,j/T,part,e1,sw||0,1)}}
 for(let j=0;j<T;j++)for(let i=0;i<S;i++){const a=base+j*(S+1)+i;mb.quad(a,a+S+1,a+S+2,a+1)}}
function stringMesh(seed){const mb=new MB(),L=12,n=22,pts=[],sag=t=>-3.4*t*(1-t),sw=t=>Math.sin(t*3.14159)*.5;for(let k=0;k<=n;k++){const t=k/n;pts.push({p:[t*L,sag(t),0],r:.012})}
 const b0=mb.v.length;tube(mb,pts,3,25,1,{sway:sw});const cols=[0,.09,.33,.6,.85];for(let k=0;k<40;k++){const t=(k+.5)/40;bulbM(mb,[t*L,sag(t)-.06,0],.036,24,cols[(k*(seed+1)+seed)%5],sw(t))}return mb.build()}
function lamppostMesh(){const mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);B([0,1.45,0],[.07,1.65,.07],4);B([.34,2.95,0],[.4,.04,.04],4);B([.2,2.72,0],[.03,.2,.03],4);B([.65,2.86,0],[.012,.06,.012],4);B([.65,2.8,0],[.13,.02,.13],4);
 ringP(mb,[[.02,2.36,.5],[.1,2.38,.5],[.13,2.55,.5],[.12,2.76,.5],[.03,2.79,.5]],8,11,.5,1,.65,0);B([0,-.1,0],[.13,.14,.13],1);return mb.build()}
function hlampMesh(){const mb=new MB();tube(mb,[{p:[0,2.6,0],r:.005},{p:[0,1.5,0],r:.005},{p:[0,.45,0],r:.005}],3,25,1);ringP(mb,[[0,0,0],[.12,.02,.05],[.2,.14,.3],[.21,.26,.6],[.14,.4,.9],[.03,.45,1]],10,25,1,1);boxM(mb,[0,.46,0],[.06,.02,.06],23,4);return mb.build()}
function tubelMesh(){const mb=new MB();tube(mb,[{p:[0,1.5,0],r:.006},{p:[0,.5,0],r:.006}],3,25,1);const b0=mb.v.length;boxM(mb,[0,.25,0],[.018,.25,.018],26,-1);return mb.build()}
function paverMesh(seed){const R=rng(seed*71+5),mb=new MB(),n=7,top=[],low=[];const c=mb.vert([0,0,0],[0,1,0],0,0,23,5,0,1);for(let k=0;k<n;k++){const a=k/n*6.283+R()*.5,r=.75+R()*.35,x=Math.cos(a)*r,z=Math.sin(a)*r;top.push(mb.vert([x*.9,0,z*.9],[x*.2,1,z*.2],x*.8,z*.8,23,5,0,.9));low.push(mb.vert([x,-.3,z],[x,.3,z],x,z,23,5,0,.55))}
 for(let k=0;k<n;k++){const q=(k+1)%n;mb.tri(c,top[q],top[k]);mb.quad(top[k],top[q],low[q],low[k])}return mb.build()}
function cabinMesh(type){const mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);
 const win=(x,y,z,hw,hh,ax)=>{const n=[[1,0,0],[-1,0,0],[0,0,1],[0,0,-1]][ax],u=ax<2?[0,0,1]:[1,0,0],P=(a,b)=>[x+u[0]*a*hw+n[0]*.07,y+b*hh,z+u[2]*a*hw+n[2]*.07];boxM(mb,[x-n[0]*.02,y,z-n[2]*.02],ax<2?[.06,hh+.08,hw+.08]:[hw+.08,hh+.08,.06],23,4);quadP(mb,P(-1,-1),P(1,-1),P(1,1),P(-1,1),23,3,1,1,n)};
 const roofZ=(x0,x1,ez,ey,ry)=>{for(const s of[-1,1])quadP(mb,[x0,ey,s*ez],[x1,ey,s*ez],[x1,ry,0],[x0,ry,0],23,2,(x1-x0),Math.hypot(ez,ry-ey),[0,.5,s])};
 const lamp=(x,y,z)=>{ringP(mb,[[.01,y-.14,.5],[.08,y-.12,.5],[.1,y,.5],[.08,y+.13,.5],[.01,y+.15,.5]],7,11,.5,1,x,z);B([x,y+.17,z],[.1,.02,.1],4)};
 if(type===0){B([0,-.6,0],[3.2,1,3],1);B([4.1,.33,0],[1,.08,2.7],0);for(const z of[-2.5,2.5])B([5,-.45,z],[.08,.75,.08],4);for(const s of[-1,1]){B([5.05,.95,s*1.7],[.04,.04,1],4);for(const z of[.72,1.7,2.68])B([5.05,.68,s*z],[.04,.28,.04],4)}
  B([5.4,.12,0],[.32,.1,.7],0);B([5.95,-.1,0],[.32,.1,.7],0);roofZ(-3.3,3.5,3.3,.35,5.6);for(const x of[3,-3])triP(mb,[x,.4,-2.9],[x,.4,2.9],[x,5.15,0],23,0,[x,0,0]);
  B([3.03,1.4,0],[.05,1,.5],4);win(3,1.5,1.6,.6,.75,0);win(3,1.5,-1.6,.6,.75,0);win(3,3.45,0,.75,.6,0);win(-3,1.6,0,.6,.6,1);B([-1.6,4.6,1.2],[.36,2,.36],1);lamp(3.14,2.3,.78);
  for(const s of[-1,1])for(let k=0;k<15;k++){const t=(k+.5)/15;bulbM(mb,[3.56,mix(.55,5.5,t),s*3.25*(1-t)],.045,26,2,0)}}
 else if(type===1){B([0,-.4,0],[2.7,.9,3.1],1);B([0,1.5,0],[2.55,1,2.95],6);roofZ(-3,3.05,3.5,2.15,5.6);for(const x of[2.55,-2.55])triP(mb,[x,2.5,-2.95],[x,2.5,2.95],[x,5.25,0],23,6,[x,0,0]);
  B([2.6,1.5,0],[.05,1,.5],4);lamp(2.74,2.15,.8);lamp(2.74,2.15,-.8);win(2.55,1.6,1.8,.5,.55,0);win(2.55,1.6,-1.8,.5,.55,0);win(2.55,3.6,0,.36,.36,0);win(0,1.6,2.95,.6,.55,2);win(-.3,1.6,-2.95,.6,.55,3);win(-2.55,1.6,1,.5,.5,1);
  for(const s of[-1,1]){B([2.74,.96,s*1.8],[.12,.1,.6],4);for(let k=0;k<5;k++)blobM(mb,[2.76,1.12+(k%2)*.05,s*1.8+(k-2)*.22],[.11,.1,.11],22,5,5)}B([-1.2,4.7,-1.6],[.4,2,.4],1);B([3.1,.25,0],[.5,.1,.7],1)}
 else{B([0,1,0],[2.5,1.9,2.8],1);for(const s of[-1,1])quadP(mb,[s*3,2.6,-3.2],[s*3,2.6,3.2],[0,5.4,3.2],[0,5.4,-3.2],23,2,6.4,4.1,[s,.5,0]);for(const z of[2.8,-2.8])triP(mb,[-2.5,2.9,z],[2.5,2.9,z],[0,5.2,z],23,6,[0,0,z]);
  ringP(mb,[[1.35,-.9,-1],[1.35,5,6]],14,23,1,8,2.3,2.4);ringP(mb,[[1.8,4.75,0],[.95,6.6,2],[0,8.5,4.2]],14,23,2,9,2.3,2.4);win(3.63,1.9,2.4,.26,.42,0);win(3.63,3.9,2.4,.26,.42,0);win(2.3,3.2,3.73,.26,.42,2);
  B([2.55,1.3,-.6],[.05,1,.5],4);lamp(2.7,2.1,-1.35);win(2.5,1.7,-1.95,.42,.5,0);win(-.5,1.7,-2.8,.55,.5,3);win(0,3.9,-2.8,.4,.4,3);win(-2.5,1.7,.5,.5,.5,1);win(-.6,1.7,2.8,.5,.5,2);B([-1.5,4.9,1.2],[.35,1.8,.35],1);B([1.2,5,-1.8],[.3,1.5,.3],1);B([3.05,.2,-.6],[.5,.1,.7],1)}
 return mb.build()}
function bridgeMesh(open){const mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);B([0,-.18,0],[1.35,.18,.52],1);for(const s of[-1,1])B([s*1.25,.2,0],[.14,.24,.52],9);if(!open)B([0,-1.75,0],[1.35,1.4,.52],1);return mb.build()}
function pierMesh(){const mb=new MB(),n=12,R=2.6,ry=1.9,y0=-.42-ry,P=k=>{const a=k/n*3.14159;return [Math.cos(a)*R,y0+Math.sin(a)*ry]};
 for(let k=0;k<n;k++){const a=P(k),b=P(k+1);quadP(mb,[-1.36,a[1],a[0]],[1.36,a[1],a[0]],[1.36,b[1],b[0]],[-1.36,b[1],b[0]],23,1,3,.7,[0,-1,0]);for(const s of[-1,1])quadP(mb,[s*1.37,a[1],a[0]],[s*1.37,b[1],b[0]],[s*1.37,.05,b[0]],[s*1.37,.05,a[0]],23,9,.7,1.5,[s,0,0])}
 for(const s of[-1,1])boxM(mb,[0,y0-1,s*(R+.3)],[1.37,1.6,.34],23,1);return mb.build()}
function tarchMesh(seed){const R=rng(seed*313+7),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),n=12,pts=[];for(let k=0;k<=n;k++){const a=k/n*1.85;pts.push([4.3*(1-Math.cos(a))+Math.sin(k*1.3+seed)*.12,-.8+4.7*Math.sin(a),Math.sin(k*.9+seed*2)*.3])}
 tube(mb,pts.map((p,k)=>({p,r:.2*(1-k/n*.8)+.03})),6,0,.5);const lf=pts.slice(5);
 for(let k=0;k<4;k++){const o=pts[5+k*2],sd=k%2?1:-1,tw=arch(o,[rr(.2,.6),0,sd*rr(.6,1)],rr(1.5,2.6),.25,.3,5);tube(mb,tw.map((p,q)=>({p,r:.05*(1-q/5*.7)})),5,0,1);lf.push(tw[3],tw[5],tw[4])}
 for(let k=0;k<30;k++){const o=lf[Math.floor(R()*lf.length)],p=[o[0]+rr(-.6,.6),o[1]+rr(-.35,.5),o[2]+rr(-.7,.7)];const ax=v3.norm([rr(-1,1),rr(-.25,.25),rr(-1,1)]),ay=v3.norm([rr(-1,1),rr(-.6,.1),rr(-1,1)]),sz=rr(1.2,2.1);card(mb,p,v3.mul(ax,sz*.8),v3.mul(ay,sz),R()<.6?0:3,[0,1,0],.6,rr(.5,.9))}
 for(let k=0;k<10;k++){const o=pts[5+Math.floor(R()*7)],L=rr(.5,1.7),w=rr(.05,.12),an=rr(0,3.14),dx=Math.cos(an)*w,dz=Math.sin(an)*w,ox=rr(-.1,.1),oz=rr(-.15,.15),base=mb.v.length/12,ns=4;
  for(let q=0;q<=ns;q++){const t=q/ns,ww=1-t*.6;mb.vert([o[0]+ox-dx*ww,o[1]-L*t,o[2]+oz-dz*ww],[dz,.2,-dx],0,t*L*3,20,k*.37%1,t*t*.5,1);mb.vert([o[0]+ox+dx*ww,o[1]-L*t,o[2]+oz+dz*ww],[dz,.2,-dx],1,t*L*3,20,k*.37%1,t*t*.5,1)}for(let q=0;q<ns;q++){const a=base+q*2;mb.quad(a,a+1,a+3,a+2)}}
 return mb.build()}
function hollowMesh(){const mb=new MB(),S=16,NR=9,H=3.2,tops=[];for(const inner of[0,1]){const base=mb.v.length/12;for(let k=0;k<=NR;k++){const t=k/NR;for(let j=0;j<=S;j++){const jj=j%S,a=j/S*6.28318+3.14159,top=H*(.7+.3*Math.abs(Math.sin(jj*2.3+1)))*(jj%3===0?.8:1),y=-.3+(top+.3)*t;
    let r=.62*(1+.5*Math.exp(-Math.max(0,y)*2.2))*(1-.1*t)*(1+.07*Math.sin(a*3+1)+.05*Math.sin(a*5));if(inner)r*=.84;const c=Math.cos(a),s=Math.sin(a),sg=inner?-1:1;mb.vert([r*c,y,r*s],[c*sg,.1,s*sg],j/S*3,y*.3,27,inner,0,inner?.5:1)}}
   for(let k=0;k<NR;k++)for(let j=0;j<S;j++){const a=base+k*(S+1)+j;mb.quad(a,a+1,a+S+2,a+S+1)}tops.push(base+NR*(S+1))}
 for(let j=0;j<S;j++)mb.quad(tops[0]+j,tops[0]+j+1,tops[1]+j+1,tops[1]+j);return mb.build()}

function tvaultMesh(seed){const R=rng(seed*419+3),rr=(a,b)=>a+(b-a)*R(),mb=new MB();for(let k=0;k<72;k++){const a=rr(.25,2.89),z=rr(-2.2,2.2),rx=rr(3.7,4.5),ry=rr(4.3,5),ca=Math.cos(a),sa=Math.sin(a),sz=rr(1.5,2.5),p=[ca*rx,sa*ry-.3,z];
  const ay=v3.norm([-sa+rr(-.3,.3),ca+rr(-.3,.3),rr(-.5,.5)]),ax=v3.norm([rr(-.3,.3)*ca,rr(-.3,.3),1]);card(mb,v3.sub(p,v3.mul(ay,sz*.5)),v3.mul(ax,sz*.85),v3.mul(ay,sz),R()<.6?0:3,v3.norm([-ca,-sa*.6+.2,0]),.5,rr(.45,.85))}return mb.build()}
