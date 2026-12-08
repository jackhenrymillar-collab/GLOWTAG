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
 if(!part||part===1)layer=cfrac(layer,0);const a=mb.vert(p(-.5,0),n,0,0,part||1,layer,sway*.3,ao*.8),b=mb.vert(p(.5,0),n,1,0,part||1,layer,sway*.3,ao*.8),d=mb.vert(p(.5,1),n,1,1,part||1,layer,sway,ao),e=mb.vert(p(-.5,1),n,0,1,part||1,layer,sway,ao);mb.quad(a,b,d,e)}
// a strip that arches: frond or bough. pts along the spine, width w(t)
function strip(mb,pts,w,side,layer,nb,sway,ao,dry,cls){layer=cfrac(layer,cls||0,dry?true:undefined);const base=mb.v.length/12,n=pts.length;for(let k=0;k<n;k++){const t=k/(n-1);const a=pts[Math.max(0,k-1)],b=pts[Math.min(n-1,k+1)];const tg=v3.norm(v3.sub(b,a));
  const s=v3.norm(v3.cross(tg,side)),sd=v3.norm(v3.cross(s,tg));let nn=v3.norm(v3.add(v3.mul(v3.cross(sd,tg),1),v3.mul(nb,.8)));if(nn[1]<0)nn=v3.mul(nn,-1);nn=v3.norm(v3.add(nn,[0,.6,0]));
  const ww=w(t)*.5;mb.vert(v3.sub(pts[k],v3.mul(sd,ww)),nn,0,t,1,layer,sway*t*t,ao*(.55+.45*t));mb.vert(v3.add(pts[k],v3.mul(sd,ww)),nn,1,t,1,layer,sway*t*t,ao*(.55+.45*t))}
 for(let k=0;k<n-1;k++){const a=base+k*2;mb.quad(a,a+1,a+3,a+2)}}
function arch(o,dir,len,rise,droop,n){const pts=[];for(let k=0;k<=n;k++){const t=k/n;pts.push([o[0]+dir[0]*len*t,o[1]+rise*len*t-droop*len*t*t,o[2]+dir[2]*len*t])}return pts}
// every leaf card carries a number of its own in the fraction of its picture layer: .05-.4 always drawn, .4-.5 only far off
// (one big card standing in for many small ones), .5-.95 only near (the small leaves, thinned with distance). dry = a yellowed one
let CARDN=0;function cfrac(layer,cls,dry){for(;;){const h=Math.abs(Math.sin(++CARDN*12.9898)*43758.5453)%1,f=cls===2?.5+h*.45:cls===1?.4+h*.1:.05+h*.35,e=Math.fround(layer+f),o=((e-layer)*131.7)%1;
  if(dry===undefined||(dry?o>.975&&o<.995:o<.9))return e}}
function lcard(mb,c,ax,ay,layer,n,sw0,sw1,ao,cls,dry){const e=cfrac(layer,cls||0,dry),p=(sx,sy)=>[c[0]+ax[0]*sx+ay[0]*sy,c[1]+ax[1]*sx+ay[1]*sy,c[2]+ax[2]*sx+ay[2]*sy];
 const a=mb.vert(p(-.5,0),n,0,0,1,e,sw0,ao*.8),b=mb.vert(p(.5,0),n,1,0,1,e,sw0,ao*.8),d=mb.vert(p(.5,1),n,1,1,1,e,sw1,ao),g=mb.vert(p(-.5,1),n,0,1,1,e,sw1,ao);mb.quad(a,b,d,g)}
function treeMesh(kind,seed){const R=rng(seed*7919+kind*131+5),mb=new MB();let TP,FL;const rr=(a,b)=>a+(b-a)*R();
 const flare=(amt,nl,ph)=>(y,an)=>1+amt*Math.exp(-Math.max(0,y+.2)*1.9)*(.35+.9*Math.pow(.5+.5*Math.cos(an*nl+ph+Math.sin(an*2)*.7),2));
 const trunkPts=(h,r0,r1,bend,n)=>{const pts=[],bx=rr(-1,1)*bend,bz=rr(-1,1)*bend,wx=rr(0,6),wz=rr(0,6);for(let k=0;k<=n;k++){const t=k/n,y=-.6+(h+.6)*Math.pow(t,1.15);
   pts.push({p:[bx*t*t*h+Math.sin(t*4+wx)*.12*t*h*.1,y,bz*t*t*h+Math.sin(t*3.3+wz)*.12*t*h*.1],r:mix(r0,r1,Math.pow(t,.8))})}return pts};
 const at=(pts,t)=>{const f=sat(t)*(pts.length-1),i=Math.min(pts.length-2,Math.floor(f)),u=f-i,a=pts[i],b=pts[i+1];return{p:[0,1,2].map(q=>mix(a.p[q],b.p[q],u)),r:mix(a.r,b.r,u),sw:mix(a.sw||0,b.sw||0,u),tg:v3.norm(v3.sub(b.p,a.p))}};
 const D3=(an,el)=>[Math.cos(an)*Math.cos(el),Math.sin(el),Math.sin(an)*Math.cos(el)];
 // a limb: leaves o along dir, bends up or droops, wanders a little, tapers; what hangs on it sways with it
 const limb=(o,dir,len,r0,r1,n,S,q)=>{q=q||{};let sd=v3.cross(dir,[0,1,0]);sd=v3.len(sd)<.05?[1,0,0]:v3.norm(sd);const ph=rr(0,6.28),wig=q.wig||0,s0=q.sw0||0,s1=q.sw1||0,pts=[];
  for(let k=0;k<=n;k++){const u=k/n,wg=Math.sin(u*5+ph)*wig*len*u;pts.push({p:[o[0]+dir[0]*len*u+sd[0]*wg,o[1]+dir[1]*len*u+((q.lift||0)-(q.droop||0))*len*u*u+Math.cos(u*4+ph)*wig*.5*len*u,o[2]+dir[2]*len*u+sd[2]*wg],r:mix(r0,r1,Math.pow(u,.8)),sw:s0+s1*u*u})}
  tube(mb,pts,S,0,q.vs||.3,{uRep:q.uRep||1,sway:t=>s0+s1*t*t});return pts};
 // a side shoot leaves its parent at an angle, turned round it by a random amount, and lifts toward the light
 const shoot=(tg,spread,up)=>{let a=v3.cross(tg,[0,1,0]);a=v3.len(a)<.05?[1,0,0]:v3.norm(a);const b=v3.cross(tg,a),an=rr(0,6.283),c=Math.cos(an),s=Math.sin(an);
  return v3.norm([tg[0]+(a[0]*c+b[0]*s)*spread,tg[1]+(a[1]*c+b[1]*s)*spread+up,tg[2]+(a[2]*c+b[2]*s)*spread])};
 const LV=[];
 const leaf=(q,tg,s,cls,layer,hang,dry)=>{const rp=v3.norm([rr(-1,1),rr(-.7,.7),rr(-1,1)]);const ay=hang?v3.norm([rp[0]*.5+tg[0]*.2,-1,rp[2]*.5+tg[2]*.2]):v3.norm([tg[0]*.55+rp[0],tg[1]*.55+rp[1]-.12,tg[2]*.55+rp[2]]);
  let ax=v3.cross(ay,[rr(-1,1),rr(-1,1),rr(-1,1)]);if(v3.len(ax)<.05)ax=v3.cross(ay,[1,0,0]);LV.push({p:q.p,ax:v3.norm(ax),ay,s,sw:q.sw||0,cls,layer,dry})};
 const flush=()=>{if(!LV.length)return;const c=[0,0,0];for(const l of LV)for(let k=0;k<3;k++)c[k]+=l.p[k]/LV.length;let rm=0;for(const l of LV)rm=Math.max(rm,v3.len(v3.sub(l.p,c)));
  for(const l of LV){const d=v3.sub(v3.add(l.p,v3.mul(l.ay,l.s*.5)),c),out=sat(v3.len(d)/(rm*.92));let fn=v3.cross(l.ax,l.ay);if(v3.dot(fn,d)<0)fn=v3.mul(fn,-1);const dn=v3.norm(d);
   const n=v3.norm([dn[0]+fn[0]*.35,dn[1]+.5+fn[1]*.35,dn[2]+fn[2]*.35]);lcard(mb,l.p,v3.mul(l.ax,l.s*.78),v3.mul(l.ay,l.s),l.layer,n,l.sw,l.sw+.1,(.28+.72*Math.pow(out,1.6))*(l.cls===0?.7:1),l.cls,l.dry)}
  LV.length=0};
 // roots run out from the foot and dive into the ground
 const roots=(tp,n,reach)=>{const b=at(tp,.6/(H+.6)*.9),r=b.r;for(let k=0;k<n;k++){const an=k/n*6.283+rr(-.4,.4),d=[Math.cos(an),0,Math.sin(an)],L=reach*rr(.7,1.2),ph=rr(0,6.28),sd=[-d[2],0,d[0]],pts=[];
   for(let j=0;j<=5;j++){const u=j/5,rad=r*.55+L*u,wg=Math.sin(u*4+ph)*.12*L*u;pts.push({p:[b.p[0]+d[0]*rad+sd[0]*wg,.55*(1-u)*(1-u)-.02-.5*u*u*u,b.p[2]+d[2]*rad+sd[2]*wg],r:r*mix(.42,.1,Math.pow(u,.7))})}
   tube(mb,pts,5,0,.3,{uRep:1,ao:t=>.55+.45*t})}};
 // the mound of earth and old leaves a trunk stands in; its rim runs under the ground
 const mound=(tp,rad)=>{const b=at(tp,.6/(H+.6)*.9),r=b.r*1.05,S=14,NR=5,base=mb.v.length/12;for(let j=0;j<=NR;j++){const t=j/NR,rho=r+rad*t;for(let i=0;i<=S;i++){const a=i/S*6.28318,ca=Math.cos(a),sa=Math.sin(a),wob=1+.18*Math.sin(a*3+seed)+.1*Math.sin(a*5+kind);
    mb.vert([b.p[0]+ca*rho*wob,.24*Math.exp(-rad*t/.6)-.04-.9*t*t,b.p[2]+sa*rho*wob],v3.norm([ca*(.25+t),1,sa*(.25+t)]),i/S,t,28,0,0,.5+.5*t)}}
  for(let j=0;j<NR;j++)for(let i=0;i<S;i++){const a=base+j*(S+1)+i;mb.quad(a,a+S+1,a+S+2,a+1)}
  for(let k=0;k<12;k++){const a=rr(0,6.283),t=rr(.05,.42),rho=r+rad*t,p=[b.p[0]+Math.cos(a)*rho,.24*Math.exp(-rad*t/.6)-.02-.9*t*t,b.p[2]+Math.sin(a)*rho],g=rr(0,6.283),l=rr(.08,.13);
   blade(mb,[p,[p[0]+Math.cos(g)*l*.5,p[1]+rr(.005,.03),p[2]+Math.sin(g)*l*.5],[p[0]+Math.cos(g)*l,p[1]+rr(-.01,.01),p[2]+Math.sin(g)*l]],u=>.065*Math.sin(3.14159*(.15+u*.8)),[1,0,0],8,0,1)}};
 // a leafy crown grown by rule: boughs off the trunk, branches off the boughs, twigs off the branches, leaves on the twigs
 const crown=(tp,c)=>{const tips=[];for(let b=0;b<c.nb;b++){const t=mix(c.t0,c.t1,(b+rr(.1,.9))/c.nb),o=at(tp,t),an=b*2.4+rr(-.5,.5),el=rr(c.el[0],c.el[1]),len=rr(c.len[0],c.len[1])*(c.lenT?c.lenT(t):1);
   const bp=limb(o.p,D3(an,el),len,o.r*c.br,.035,7,6,{lift:c.lift,wig:c.wig,sw1:.3,vs:.25});
   for(let s=0;s<=c.nbr;s++){const last=s===c.nbr,u=last?1:mix(.3,.92,(s+rr(0,.8))/c.nbr),q=at(bp,u),bl=len*(last?.3:rr(.32,.5)*(1.15-u*.5)),dir=last?q.tg:shoot(q.tg,rr(.7,1.1),c.up);
    const br=limb(q.p,dir,bl,Math.max(.016,q.r*.6),.01,3,4,{lift:c.lift*.6,wig:c.wig,sw0:q.sw,sw1:.25,vs:.4});
    for(let w=0;w<c.ntw;w++){const u2=mix(.25,1,(w+R())/c.ntw),q2=at(br,u2),d2=c.hang?v3.norm([q2.tg[0]*.5+rr(-.3,.3),-1,q2.tg[2]*.5+rr(-.3,.3)]):shoot(q2.tg,rr(.6,1.2),c.up*.5),tl=c.hang?rr(.8,1.7):rr(.45,.9);
     const tw=limb(q2.p,d2,tl,.011,.004,2,3,{droop:c.hang?0:.15,sw0:q2.sw,sw1:.15,vs:.6});for(let l=0;l<c.nlf;l++){const q3=at(tw,mix(.15,1,(l+R())/c.nlf));leaf(q3,q3.tg,c.ls*rr(.75,1.3),2,c.layer,c.hang&&R()<.7,R()<.03?true:undefined)}}
    for(let l=0;l<c.nbl;l++){const q3=at(br,rr(.3,1));leaf(q3,q3.tg,c.ls*rr(.9,1.5),R()<.5?2:0,c.layer,false)}
    for(let l=0;l<4;l++){const q3=at(br,rr(.2,1));leaf({p:[q3.p[0]+rr(-.5,.5),q3.p[1]+rr(-.5,.3),q3.p[2]+rr(-.5,.5)],sw:q3.sw},q3.tg,rr(1.4,2)*c.fs,l?1:0,c.layer,false)}
    tips.push(at(br,1).p)}}
  flush();return tips};
 let H;
 if(kind===4){H=rr(9,13);const tp=TP=trunkPts(H,rr(.13,.19),.035,.05,14);tube(mb,tp,9,0,.3,{uRep:2,flare:FL=flare(.35,5,rr(0,6))});
  crown(tp,{nb:8,t0:.42,t1:.97,el:[.6,1.1],len:[1.5,2.8],lenT:t=>1.3-t*.6,br:.4,lift:.05,wig:.04,up:.3,nbr:3,ntw:3,nlf:8,nbl:3,ls:.62,fs:.8,layer:5,hang:true});roots(tp,4,.5);mound(tp,1.5)}
 else if(kind===5){H=rr(4.5,8);const tp=TP=trunkPts(H,rr(.3,.45),rr(.15,.22),.05,10);tube(mb,tp,12,0,.2,{uRep:3,flare:FL=flare(1,5,rr(0,6))});
  for(let b=0;b<6;b++){const t=rr(.3,.92),o=at(tp,t),len=rr(.6,2.1),bp=limb(o.p,D3(rr(0,6.283),rr(-.15,.55)),len,o.r*.36,.03,4,6,{lift:.08,wig:.07});
   for(let s=0;s<2;s++){const q=at(bp,rr(.4,.9));limb(q.p,shoot(q.tg,1,.1),len*rr(.25,.45),q.r*.6,.012,2,4,{wig:.05})}}
  {const tpp=tp[tp.length-1],b=mb.vert([tpp.p[0],tpp.p[1]-.25,tpp.p[2]],[0,1,0],.5,.5,8,0,0,.5);const rg=[];for(let j=0;j<=12;j++){const a=j/12*6.283;rg.push(mb.vert([tpp.p[0]+Math.cos(a)*tpp.r,tpp.p[1]+(j%2?.0:-.02),tpp.p[2]+Math.sin(a)*tpp.r],[0,1,0],.5+.5*Math.cos(a),.5+.5*Math.sin(a),8,1,0,.6))}for(let j=0;j<12;j++)mb.tri(b,rg[j],rg[j+1])}
  roots(tp,5,.9);mound(tp,1.6)}
 else if(kind===6){H=rr(7,9.5);const r0=rr(.5,.7);const tp=TP=trunkPts(H,r0,.12,.09,14);tube(mb,tp,14,0,.2,{uRep:4,flare:FL=flare(1.4,5,rr(0,6))});
  crown(tp,{nb:7,t0:.25,t1:.98,el:[.1,.6],len:[3.2,5.6],lenT:t=>1.2-t*.55,br:.5,lift:.22,wig:.09,up:.45,nbr:4,ntw:3,nlf:9,nbl:4,ls:.95,fs:1,layer:6});roots(tp,6,1.5);mound(tp,2.1)}
 else if(kind===3){H=rr(10,14);const r0=rr(.32,.46);const tp=TP=trunkPts(H,r0,.07,.03,16);tube(mb,tp,12,0,.22,{uRep:3,flare:FL=flare(1.1,5,rr(0,6))});
  crown(tp,{nb:8,t0:.4,t1:.99,el:[.25,.8],len:[2.6,4.6],lenT:t=>1.25-t*.6,br:.42,lift:.14,wig:.05,up:.4,nbr:4,ntw:3,nlf:9,nbl:4,ls:.9,fs:1,layer:0});roots(tp,5,1.1);mound(tp,1.8)}
 else if(kind===2){H=rr(14,19);const tp=TP=trunkPts(H,rr(.26,.36),.04,.012,14);tube(mb,tp,10,0,.22,{uRep:2,flare:FL=flare(.7,6,rr(0,6))});const y0=rr(2.6,4.4);let y=y0,ph=0;
  // whorls of boughs that droop under their own weight, each with sprays of needles to both sides and hanging below
  while(y<H-.2){const t=(y-y0)/(H-y0),len=mix(4.2,.5,Math.pow(t,.85))*rr(.85,1.1),o=at(tp,(y+.6)/(H+.6));const nb=t<.85?6:4;ph+=1.1;
   for(let b=0;b<nb;b++){const an=b/nb*6.283+ph+rr(-.3,.3),dir=D3(an,rr(.02,.2)),bl=len*rr(.8,1.1),bp=limb([o.p[0],o.p[1]+rr(-.15,.15),o.p[2]],dir,bl,Math.max(.012,o.r*.3),.006,4,4,{droop:.3+.16*(1-t),sw1:.35,vs:.4});
    const side=v3.norm([-dir[2],0,dir[0]]),ns=Math.max(4,Math.round(bl*3.6));{const fp=bp.map(q=>q.p);strip(mb,fp,u=>bl*.62*(1-.25*u)+.05,[0,1,0],1,dir,.45,.4+.4*t,false,0);strip(mb,fp.map(p=>[p[0],p[1]-.05*bl,p[2]]),u=>bl*.4,side,1,dir,.45,.3+.35*t,false,1)}
    for(let s=0;s<=ns;s++){const u=s===ns?1:mix(.14,.96,(s+rr(0,.6))/ns),q=at(bp,u),sg=s%2?1:-1,ll=(bl*.4*(1-.45*u)+.4)*rr(.85,1.15),last=s===ns;
     const ay=last?q.tg:v3.norm([q.tg[0]*.62+side[0]*sg*.8,q.tg[1]*.62-.2,q.tg[2]*.62+side[2]*sg*.8]);let ax=v3.cross(ay,[0,1,0]);ax=v3.len(ax)<.05?side:v3.norm(ax);
     lcard(mb,q.p,v3.mul(ax,ll*.7),v3.mul(ay,ll),1,v3.norm([dir[0]*.4,1,dir[2]*.4]),q.sw,q.sw+.12,(.45+.55*t)*(.6+.4*u),2);
     if(!last){const hy=v3.norm([q.tg[0]*.8+rr(-.25,.25),-.8,q.tg[2]*.8+rr(-.25,.25)]),hl=ll*rr(.6,1.05);lcard(mb,q.p,v3.mul(side,hl*.42),v3.mul(hy,hl),1,v3.norm([dir[0],.5,dir[2]]),q.sw,q.sw+.12,(.4+.5*t)*(.5+.5*u),s%2?2:0)}}}
   y+=mix(1.25,.6,t)}
  for(let b=0;b<5;b++){const o=at(tp,rr(.08,.2));limb(o.p,D3(rr(0,6.28),rr(-.2,.1)),rr(.5,1.3),.03,.01,2,4,{wig:.05})}roots(tp,5,.8);mound(tp,1.7)}
 else if(kind===7){H=rr(7,9.5);const r0=rr(.3,.42);const tp=TP=trunkPts(H,r0,.06,.04,14);tube(mb,tp,12,0,.22,{uRep:3,flare:FL=flare(1.1,5,rr(0,6))});   // a round, full tree: leafy boughs from low on a short trunk right to the top
  crown(tp,{nb:13,t0:.13,t1:.99,el:[-.05,.75],len:[2.3,3.6],lenT:t=>(.7+.6*Math.sin(Math.min(1,t*1.15)*3.1416))*(.3+.7*sstep(.15,.62,t)),br:.42,lift:.1,wig:.06,up:.35,nbr:4,ntw:3,nlf:9,nbl:4,ls:.9,fs:1,layer:0});roots(tp,5,1);mound(tp,1.7)}
 else if(kind===8){H=rr(10,13);const r0=rr(.3,.4);const tp=TP=trunkPts(H,r0,.05,.02,16);tube(mb,tp,12,0,.22,{uRep:3,flare:FL=flare(.9,5,rr(0,6))});   // a tall tree clothed in leaf clumps from near the ground up, widest low down
  crown(tp,{nb:15,t0:.1,t1:.99,el:[-.1,.5],len:[2.2,3.4],lenT:t=>(1.3-t*.85)*(.3+.7*sstep(.12,.55,t)),br:.4,lift:.08,wig:.05,up:.3,nbr:4,ntw:3,nlf:9,nbl:4,ls:.85,fs:1,layer:6});roots(tp,5,1);mound(tp,1.7)}
 else if(kind===9||kind===10){const lite=kind===10,sty=seed%3;H=rr(26,40);const r0=rr(.36,.6)*(.75+H/120);const tp=TP=trunkPts(H,r0,rr(.06,.11),rr(.003,.016),lite?10:22);tube(mb,tp,lite?7:12,0,.16,{uRep:3,flare:FL=flare(rr(.5,1.1),5+Math.floor(rr(0,3)),rr(0,6))});   // style by seed: 0 sprays dotted all the way down, 1 more and shorter sprays, 2 a long bare trunk and foliage only high up   // a very tall, slim trunk: a few short sprays of foliage dotted down it with bare lengths between, a narrow crown at the very top
  const TT=y=>Math.pow((y+.6)/(H+.6),1/1.15);let y=kind===9&&seed<=4?rr(10.5,12):rr(3,5),ph=rr(0,6);if(sty===2)y=Math.max(y,H*rr(.5,.62));   // seeds 1 to 4 stand by the walk: bare to well above head height on the boards
  while(y<H-.3){const t=y/H,top=sstep(.74,.86,t),len=mix(sty===1?rr(.9,1.6):rr(1.2,2.2),mix(sty===2?3.8:3.2,.6,sstep(.8,1,t)),top),o=at(tp,TT(y)),nb=top>.5?6:(lite?4:sty===1?5:4)+Math.floor(rr(0,2.6));ph+=2.1;
   for(let b=0;b<nb;b++){const an=b/nb*6.283+ph+rr(-.5,.5),dir=D3(an,rr(-.05,.22)),bl=len*rr(.75,1.1),bp=limb([o.p[0],o.p[1]+rr(-.3,.3),o.p[2]],dir,bl,Math.max(.014,o.r*.22),.006,3,3,{droop:.22+.1*(1-t),sw1:.35,vs:.4});
    const side=v3.norm([-dir[2],0,dir[0]]),ns=Math.max(4,Math.round(bl*(lite?3:5)));{const fp=bp.map(q=>q.p);strip(mb,fp,u=>bl*.8*(1-.25*u)+.45,[0,1,0],1,dir,.45,.4+.4*t,false,0);strip(mb,fp.map(p=>[p[0],p[1]-.05*bl,p[2]]),u=>bl*.55+.35,side,1,dir,.45,.3+.35*t,false,1)}
    for(let s=0;s<=ns;s++){const u=s===ns?1:mix(.2,.96,(s+rr(0,.6))/ns),q=at(bp,u),sg=s%2?1:-1,ll=(bl*.5*(1-.45*u)+.8)*rr(.85,1.15)*(lite?1.3:1),last=s===ns;
     const ay=last?q.tg:v3.norm([q.tg[0]*.62+side[0]*sg*.8,q.tg[1]*.62-.2,q.tg[2]*.62+side[2]*sg*.8]);let ax=v3.cross(ay,[0,1,0]);ax=v3.len(ax)<.05?side:v3.norm(ax);
     lcard(mb,q.p,v3.mul(ax,ll*.7),v3.mul(ay,ll),1,v3.norm([dir[0]*.4,1,dir[2]*.4]),q.sw,q.sw+.12,(.45+.55*t)*(.6+.4*u),2);
     if(!last&&!lite){const hy=v3.norm([q.tg[0]*.8+rr(-.25,.25),-.8,q.tg[2]*.8+rr(-.25,.25)]),hl=ll*rr(.6,1.05);lcard(mb,q.p,v3.mul(side,hl*.42),v3.mul(hy,hl),1,v3.norm([dir[0],.5,dir[2]]),q.sw,q.sw+.12,(.4+.5*t)*(.5+.5*u),0)}}}
   y+=(top>.5?rr(.7,1):sty===1?rr(.6,1.1):rr(.7,1.4))*(lite?1.3:1)}
  for(let b=0;b<7;b++){const o=at(tp,rr(.08,.6));limb(o.p,D3(rr(0,6.28),rr(-.25,.1)),rr(.4,1.1),.025,.008,2,4,{wig:.05})}roots(tp,5,.9);mound(tp,1.8)}
 else if(kind===0){H=rr(15,21);const r0=rr(.7,1.05);const tp=TP=trunkPts(H,r0,r0*.38,.02,18);tube(mb,tp,16,0,.16,{uRep:5,flare:FL=flare(1.5,6,rr(0,6))});
  crown(tp,{nb:8,t0:.58,t1:.99,el:[.15,.7],len:[3.6,6.2],br:.4,lift:.16,wig:.06,up:.4,nbr:4,ntw:3,nlf:9,nbl:4,ls:1.05,fs:1.15,layer:6});
  for(let b=0;b<5;b++){const y=rr(.8,5),an=rr(0,6.28),o=at(tp,(y+.6)/(H+.6));const c=[o.p[0]+Math.cos(an)*o.r*.92,y,o.p[2]+Math.sin(an)*o.r*.92];const w=rr(.25,.5);  // shelf fungus as a small bracket
   const a=mb.vert([c[0]-Math.sin(an)*w,c[1],c[2]+Math.cos(an)*w],[0,1,0],0,0,3,.5,0,1),b2=mb.vert([c[0]+Math.sin(an)*w,c[1],c[2]-Math.cos(an)*w],[0,1,0],1,0,3,.5,0,1),d=mb.vert([c[0]+Math.cos(an)*w*1.1,c[1]-.03,c[2]+Math.sin(an)*w*1.1],[0,1,0],.5,1,3,.05,0,1);mb.tri(a,d,b2);
   const e=mb.vert([c[0],c[1]-.12,c[2]],[0,-1,0],.5,.2,4,.2,0,.7);mb.tri(a,b2,e);mb.tri(a,e,d);mb.tri(e,b2,d)}
  roots(tp,7,2.2);mound(tp,2.8)}
 else{H=rr(2.4,5);const tp=TP=trunkPts(H,rr(.13,.18),.11,.05,10);tube(mb,tp,9,0,.5,{uRep:2,flare:FL=flare(.5,7,0)});const top=tp[tp.length-1].p;const nf=15;
  for(let f=0;f<nf;f++){const an=f*2.4+rr(-.2,.2),len=rr(2,2.9),dir=[Math.cos(an),0,Math.sin(an)];const young=f%5===4,old=f%5===2;const pts=arch([top[0],top[1]-.05,top[2]],dir,len*(young?.6:old?.85:1),young?1.3:old?.1:rr(.5,.85),young?.5:old?1.5:rr(.75,1.05),7);
   strip(mb,pts,u=>len*.42*(.25+.75*Math.sin(Math.min(1,u*1.15)*3.1416*.9)+.05),[0,1,0],2,dir,1,old?.5:.75,old)}mound(tp,1.2)}
 const m=mb.build();m.H=H;m.trunk=(y,an)=>{const t=Math.pow(sat((y+.6)/(H+.6)),1/1.15),o=at(TP,t);return[o.p[0],o.p[2],o.r*FL(y,an)]};return m}
// a fern: long arching fronds outside, shorter upright ones in the middle, a curled young one, a couple of old brown ones lying down
function fernMesh(seed){const R=rng(seed*31+3),mb=new MB(),nf=14;for(let f=0;f<nf;f++){const inner=f%3===1,old=f===4||f===11,an=f*2.4+R()*.5,len=(inner?.38:.55)+R()*.42,dir=[Math.cos(an),0,Math.sin(an)];
  const rise=old?.25+R()*.2:inner?1.7+R()*.7:.9+R()*.6,droop=old?.9+R()*.3:inner?.7+R()*.3:.85+R()*.45,pts=arch([dir[0]*.03,.02,dir[2]*.03],dir,len,rise,droop,6);
  if(f===7){const k=pts[4];for(let q=5;q<=6;q++)pts[q]=[k[0]+dir[0]*len*.1*(q-4),k[1]-len*.14*(q-4),k[2]+dir[2]*len*.1*(q-4)]}   // one frond is snapped and hangs
  strip(mb,pts,u=>len*(inner?.3:.36)*(.3+.7*Math.sin(Math.min(1,u*1.1)*2.9))+.02,[0,1,0],2,dir,1,old?.6:1,old)}return mb.build()}
function shrubMesh(seed){const R=rng(seed*57+9),mb=new MB();for(let s=0;s<7;s++){const an=R()*6.283,el=.5+R()*.8,len=.5+R()*.6,dir=[Math.cos(an)*Math.cos(el),Math.sin(el),Math.sin(an)*Math.cos(el)];
  const pts=[];for(let k=0;k<=3;k++){const u=k/3;pts.push({p:[dir[0]*len*u,dir[1]*len*u-.12*u*u,dir[2]*len*u],r:mix(.018,.006,u)})}tube(mb,pts,4,0,1,{uRep:1,sway:t=>t*t*.6});
  for(let c=0;c<9;c++){const u=.25+.75*R(),p=[dir[0]*len*u,dir[1]*len*u-.12*u*u,dir[2]*len*u];const a2=R()*6.283;const ay=v3.norm([dir[0]+Math.cos(a2)*.9,dir[1]*.6+.35-R()*.5,dir[2]+Math.sin(a2)*.9]);const ax=v3.norm(v3.cross(ay,[R()-.5,1,R()-.5]));
   const sz=.2+R()*.17;lcard(mb,p,v3.mul(ax,sz*.75),v3.mul(ay,sz),3,v3.norm(v3.add(p,[0,.5,0])),u*u*.6,u*u*.6+.15,.45+.55*u,c%3?0:2)}}return mb.build()}
// a clump of grass: young and old blades of very different heights, some dry, some bent over; o.heads = stems that carry a seed head
function grassMesh(seed,nb,o){o=o||{};const R=rng(seed*91+1),mb=new MB();const H0=o.h0||.5,H1=o.h1||1,W0=o.w0||.016,W1=o.w1||.028,L0=o.l0===undefined?.15:o.l0,L1=o.l1||.65,RD=o.rad||.09,NH=o.heads||0;
 for(let b=0;b<nb+NH;b++){const head=b>=nb,an=R()*6.283,rad=R()*RD*(head?.5:1),h=head?H1*(1.05+R()*.25):H0+Math.pow(R(),1.5)*(H1-H0),lean=head?.1+R()*.2:L0+R()*(L1-L0),w=head?W0*.45:W0+R()*(W1-W0),fa=an+R()*1.2-.6;
  const dry=head||R()<.16?2:0,bent=!head&&R()<.14,tk=.5+R()*.2;
  const o=[Math.cos(an)*rad,0,Math.sin(an)*rad],d=[Math.cos(fa),0,Math.sin(fa)],sd=[-d[2]*w,0,d[0]*w];const base=mb.v.length/12,ns=4;let tp=o;
  for(let k=0;k<=ns;k++){const t=k/ns;let y=h*t*(1-.25*lean*t),off=lean*h*t*t*.7;if(bent&&t>tk){const yk=h*tk*(1-.25*lean*tk),ok=lean*h*tk*tk*.7;y=yk-(t-tk)*h*.55;off=ok+(t-tk)*h*.8}const ww=head?1:1-t*t*.92;const p=[o[0]+d[0]*off,y-.02,o[2]+d[2]*off];tp=p;const n=v3.norm([d[0]*(.5+t)*-.6,1,d[2]*(.5+t)*-.6]);
   mb.vert([p[0]-sd[0]*ww,p[1],p[2]-sd[2]*ww],n,0,t,6,t,t*t,dry||t);mb.vert([p[0]+sd[0]*ww,p[1],p[2]+sd[2]*ww],n,1,t,6,t,t*t,dry||t)}
  for(let k=0;k<ns;k++){const a=base+k*2;mb.quad(a,a+1,a+3,a+2)}
  if(head)for(let q=0;q<3;q++){const ga=fa+q*2.1,g=[Math.cos(ga),0,Math.sin(ga)],l=.07+R()*.09,ww=.011,b2=mb.v.length/12;   // the seed head: a few short dry spikelets
   for(let k=0;k<=2;k++){const t=k/2,p=[tp[0]+g[0]*l*.35*t*t,tp[1]-.03+l*t,tp[2]+g[2]*l*.35*t*t],wk=ww*(k===1?1:.35);mb.vert([p[0]-g[2]*wk,p[1],p[2]+g[0]*wk],[g[0],.4,g[2]],0,1,6,1,1,2);mb.vert([p[0]+g[2]*wk,p[1],p[2]-g[0]*wk],[g[0],.4,g[2]],1,1,6,1,1,2)}
   for(let k=0;k<2;k++){const a=b2+k*2;mb.quad(a,a+1,a+3,a+2)}}}return mb.build()}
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
function ivyMesh(m,seed,style,ng){const R=rng(seed*977+style*31+11),rr=(a,b)=>a+(b-a)*R(),mb=new MB();
 const P=(y,an,off)=>{const t=m.trunk(y,an),r=t[2]+off;return[t[0]-Math.cos(an)*r,y,t[1]+Math.sin(an)*r]};
 const top=ng?[rr(6,11),rr(5,9),rr(8,14)][style]:Math.min(m.H*.7,[rr(4,7.5),rr(3,6.5),rr(5,9)][style]),shape=style===1?1:style===0?(R()<.5?2:0):(R()<.5?1:0);
 const lsize=()=>style===0?rr(.2,.36):style===1?rr(.09,.2):rr(.12,.25);
 const leaf=(y,an,size)=>{if(y<.05||y>top+.3)return;const N=[-Math.cos(an),0,Math.sin(an)],T=[Math.sin(an),0,Math.cos(an)],ph=-1.5708+rr(-1.35,1.35),c=Math.cos(ph),sn=Math.sin(ph);
  const lift=rr(.15,.5),ay=[(T[0]*c+N[0]*lift)*size,sn*size,(T[2]*c+N[2]*lift)*size],ax=[-T[0]*sn*size*.95,c*size*.95,-T[2]*sn*size*.95];
  const b=P(y,an,rr(.02,.06));card(mb,[b[0]-ay[0]*.25,b[1]-ay[1]*.25,b[2]-ay[2]*.25],ax,ay,ng?shape+4:shape,v3.norm([N[0],.45,N[2]]),0,rr(.6,1),17)};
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
// a slab of high leaves: clusters of small leaves near, one large card each far off
function canopyMesh(seed){const R=rng(seed*53+9),rr=(a,b)=>a+(b-a)*R(),mb=new MB();for(let k=0;k<44;k++){const a=rr(0,6.283),d=Math.sqrt(R())*3.4,p=[Math.cos(a)*d,rr(-.7,.7)*(1-d/4.5),Math.sin(a)*d],lay=R()<.6?0:3,ao=rr(.45,.9),n=v3.norm([p[0]*.15,1,p[2]*.15]);
  const V=()=>[v3.norm([rr(-1,1),rr(-.25,.25),rr(-1,1)]),v3.norm([rr(-1,1),rr(-.5,.2),rr(-1,1)])];
  {const[ax,ay]=V(),sz=rr(1.5,2.5);lcard(mb,p,v3.mul(ax,sz*.8),v3.mul(ay,sz),lay,n,.2,.6,ao,1)}
  {const[ax,ay]=V(),sz=rr(1.1,1.6);lcard(mb,p,v3.mul(ax,sz*.8),v3.mul(ay,sz),lay,n,.2,.6,ao*.6,0)}
  for(let q=0;q<7;q++){const[ax,ay]=V(),sz=rr(.55,.9),c=[p[0]+rr(-.9,.9),p[1]+rr(-.4,.4),p[2]+rr(-.9,.9)];lcard(mb,c,v3.mul(ax,sz*.8),v3.mul(ay,sz),lay,n,.2,.6,ao,2)}}return mb.build()}
// ---- path furniture, creatures and overhead boughs
function boxM(mb,c,h,part,e1){const F=[[[1,0,0],[0,1,0],[0,0,1]],[[-1,0,0],[0,0,1],[0,1,0]],[[0,1,0],[0,0,1],[1,0,0]],[[0,-1,0],[1,0,0],[0,0,1]],[[0,0,1],[1,0,0],[0,1,0]],[[0,0,-1],[0,1,0],[1,0,0]]];
 for(const [n,u,v] of F){const P=(a,b)=>[c[0]+(n[0]+u[0]*a+v[0]*b)*h[0],c[1]+(n[1]+u[1]*a+v[1]*b)*h[1],c[2]+(n[2]+u[2]*a+v[2]*b)*h[2]];const su=Math.abs(u[0]*h[0]+u[1]*h[1]+u[2]*h[2])*1.2,sv=Math.abs(v[0]*h[0]+v[1]*h[1]+v[2]*h[2])*1.2;
  const a=mb.vert(P(-1,-1),n,0,0,part,e1||0,0,1),b=mb.vert(P(1,-1),n,su,0,part,e1||0,0,1),d=mb.vert(P(1,1),n,su,sv,part,e1||0,0,1),e=mb.vert(P(-1,1),n,0,sv,part,e1||0,0,1);mb.quad(a,b,d,e)}}
function blobM(mb,c,r,part,e1,S){S=S||8;const T=6,base=mb.v.length/12;for(let j=0;j<=T;j++){const ph=j/T*3.14159;for(let i=0;i<=S;i++){const a=i/S*6.28318,n=[Math.cos(a)*Math.sin(ph),Math.cos(ph),Math.sin(a)*Math.sin(ph)];mb.vert([c[0]+n[0]*r[0],c[1]+n[1]*r[1],c[2]+n[2]*r[2]],v3.norm([n[0]/r[0],n[1]/r[1],n[2]/r[2]]),i/S,j/T,part,e1,0,1)}}
 for(let j=0;j<T;j++)for(let i=0;i<S;i++){const a=base+j*(S+1)+i;mb.quad(a,a+S+1,a+S+2,a+1)}}
function plankMesh(){const mb=new MB();for(let k=0;k<4;k++)boxM(mb,[(k%2?.02:-.015),0,-.375+k*.25],[.55-(k%3)*.025,.022,.105],0);for(const sx of[-.38,.38])boxM(mb,[sx,-.06,0],[.045,.04,.5],0);for(const sx of[-.5,.5])boxM(mb,[sx,-.6,.3],[.045,.7,.045],0);return mb.build()}
// a slim post beside a boardwalk or bridge, for strings of bulbs
function bpostMesh(){const mb=new MB();boxM(mb,[0,.75,0],[.04,1.75,.04],23,4);boxM(mb,[0,2.42,0],[.06,.03,.06],23,4);return mb.build()}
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
function bulbM(mb,c,r,part,e1,sw){const S=6,T=4,base=mb.v.length/12;for(let j=0;j<=T;j++){const ph=j/T*3.14159;for(let i=0;i<=S;i++){const a=i/S*6.28318,n=[Math.cos(a)*Math.sin(ph),Math.cos(ph),Math.sin(a)*Math.sin(ph)];mb.vert([c[0]+n[0]*r,c[1]+n[1]*r*1.35,c[2]+n[2]*r],n,i/S,j/T,part,e1,sw||0,part===29&&e1<5?2:1)}}
 for(let j=0;j<T;j++)for(let i=0;i<S;i++){const a=base+j*(S+1)+i;mb.quad(a,a+S+1,a+S+2,a+1)}}
function stringMesh(seed,Ls){const mb=new MB(),L=Ls||12,n=22,pts=[],sag=t=>-(Ls?1.5:3.4)*t*(1-t),sw=t=>Math.sin(t*3.14159)*.5;for(let k=0;k<=n;k++){const t=k/n;pts.push({p:[t*L,sag(t),0],r:.012})}
 const b0=mb.v.length;tube(mb,pts,3,25,1,{sway:sw});const cols=[0,.09,.33,.6,.85],nb=Ls?26:40;for(let k=0;k<nb;k++){const t=(k+.5)/nb;bulbM(mb,[t*L,sag(t)-.06,0],Ls?.024:.036,24,cols[(k*(seed+1)+seed)%5],sw(t))}return mb.build()}
// a garden arch over the path with small warm lights along it, and a park bench
function garchMesh(){const mb=new MB(),n=14,W=1.75,H=2.9,P=t=>{const a=t*3.14159;return t<.5?[-W+ (1-Math.cos(a))*0,0,0]:[0,0,0]};const pt=t=>{const a=3.14159*(1-t);return[Math.cos(a)*W,t<.0?0:1.25+Math.sin(a)*(H-1.25),0]};
 for(const zz of[-.22,.22]){boxM(mb,[-W,.62,zz],[.03,.64,.03],23,4);boxM(mb,[W,.62,zz],[.03,.64,.03],23,4);for(let k=0;k<n;k++){const a=pt(k/n),b=pt((k+1)/n),c=[(a[0]+b[0])/2,(a[1]+b[1])/2,zz],d=[(b[0]-a[0])/2,(b[1]-a[1])/2,0],l=Math.hypot(d[0],d[1]),u=[-d[1]/l*.03,d[0]/l*.03,0];oboxM(mb,c,d,u,[0,0,.03],23,4)}}
 for(let k=0;k<=n;k++){const a=pt(k/n);if(k<n)boxM(mb,[(a[0]+pt((k+1)/n)[0])/2,(a[1]+pt((k+1)/n)[1])/2,0],[.02,.02,.22],23,4);bulbM(mb,[a[0],a[1]-.07,(k%2?.2:-.2)],.035,24,2,0)}
 for(const sx of[-W,W])for(let k=0;k<4;k++){boxM(mb,[sx,.3+k*.3,0],[.02,.02,.22],23,4);bulbM(mb,[sx,.42+k*.3,k%2?.24:-.24],.03,24,2,0)}return mb.build()}
function benchMesh(){const mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);for(const z of[-.14,0,.14])B([0,.45,z],[.8,.022,.06],0);for(const y of[.68,.86])B([0,y,-.24],[.8,.06,.02],0);for(const x of[-.7,.7]){B([x,.22,.14],[.035,.22,.035],4);B([x,.48,-.24],[.035,.48,.035],4);B([x,.43,-.04],[.03,.02,.22],4)}return mb.build()}
function lboxMesh(){const mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);B([0,.5,0],[.035,.52,.035],4);B([.02,1.1,0],[.2,.09,.105],6);B([.02,1.2,0],[.22,.016,.125],4);B([.08,1.26,.118],[.05,.035,.008],3);B([0,-.05,0],[.07,.07,.07],1);return mb.build()}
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
 const dome=(c,r,S,T)=>{const base=mb.v.length/12;for(let q=0;q<=T;q++){const ph=q/T*1.8;for(let i=0;i<=S;i++){const a=i/S*6.28318,n=[Math.cos(a)*Math.sin(ph),Math.cos(ph),Math.sin(a)*Math.sin(ph)],w=1+.07*Math.sin(a*3+1)*Math.sin(ph)+.05*Math.sin(a*5+ph*4);mb.vert([c[0]+n[0]*r[0]*w,c[1]+n[1]*r[1]*w,c[2]+n[2]*r[2]*w],v3.norm([n[0]/r[0],n[1]/r[1],n[2]/r[2]]),i/S,1-q/T*.7,28,0,0,1)}}for(let q=0;q<T;q++)for(let i=0;i<S;i++){const p=base+q*(S+1)+i;mb.quad(p,p+1,p+S+2,p+S+1)}};
 const rwin=(x,y,z,r)=>{blobM(mb,[x-.03,y,z],[.06,r+.09,r+.09],23,4,10);blobM(mb,[x,y,z],[.07,r,r],23,3,10)};
 if(type===3){   // a house that is part of its hill: a stepped stone front with a round door and round windows, a bay, turrets and chimneys coming out of the earth above it
  const lf=(x,y,z,r)=>blobM(mb,[x,y,z],[r,r*.7,r],22,3,6);
  dome([-1.6,-.5,0],[3.7,4,4.2],18,9);B([1.2,.45,0],[1.35,.85,2.75],1);B([1.2,1.65,0],[1.35,.45,2.1],1);B([1,2.3,0],[1.35,.3,1.1],9);
  blobM(mb,[2.55,1,0],[.1,1.02,.8],23,4,12);blobM(mb,[2.62,1,0],[.06,.9,.68],23,0,12);bulbM(mb,[2.7,1,.42],.05,26,2,0);for(const sz of[-1,1]){B([2.6,1,sz*.92],[.09,1.12,.09],4);rwin(2.58,1.15,sz*1.9,.4);B([2.72,.6,sz*1.9],[.13,.08,.44],0);lf(2.76,.78,sz*1.9,.3);lamp(2.78,1.75,sz*1.25)}B([2.6,2.14,0],[.1,.09,1.05],4);rwin(2.38,2.5,0,.24);
  B([3.05,-.1,0],[.5,.1,.85],1);B([3.75,-.28,0],[.4,.1,.95],1);B([4.4,-.46,0],[.4,.1,1.05],1);
  B([.2,3,-.9],[.75,.55,.9],1);B([.2,3.6,-.9],[.86,.07,1.02],9);rwin(.98,3.05,-1.3,.25);rwin(.98,3.05,-.5,.25);
  for(const t of[[-.9,1.7,.6,2.2,3.7],[-2.2,-1.9,.5,2.2,3.45]]){ringP(mb,[[t[2],t[3],0],[t[2],t[4],1]],10,23,1,2,t[0],t[1]);blobM(mb,[t[0],t[4],t[1]],[t[2]+.1,.5,t[2]+.1],23,2,10);B([t[0],t[4]+.55,t[1]],[.03,.14,.03],4);rwin(t[0]+t[2],t[4]-.5,t[1],.2)}
  for(const q of[[-2.4,.4,.26,3.6],[-.6,.3,.2,3.9],[-1.9,-.6,.22,3.7]]){B([q[0],q[3],q[1]],[q[2],.8,q[2]],1);B([q[0],q[3]+.82,q[1]],[q[2]+.06,.06,q[2]+.06],9);ringP(mb,[[q[2]*.55,q[3]+.85,0],[q[2]*.7,q[3]+1.2,1]],8,23,1,2,q[0],q[1])}
  for(const q of[[2.7,.25,2.6,.5],[2.75,.2,-2.7,.45],[2.3,1.6,2.3,.5],[2.3,1.7,-2.3,.45],[1.9,2.6,1.3,.45],[1.7,2.75,-1.5,.4],[.4,3.3,1,.6],[-.2,3.7,-.9,.5],[-1.5,3.3,-.6,.55],[-.9,2.9,2.4,.5],[-2.6,2.7,-2.3,.5],[1,3.6,-1.8,.35],[2.45,2.75,.6,.3]])lf(q[0],q[1],q[2],q[3])}
 else if(type===4){   // a small one-room hut with a stack of firewood under the eave
  B([0,-.5,0],[2,.8,1.8],1);B([0,1.2,0],[1.9,1,1.7],0);roofZ(-2.35,2.45,2.3,2.05,3.85);for(const x of[1.9,-1.9])triP(mb,[x,2.2,-1.7],[x,2.2,1.7],[x,3.55,0],23,0,[x,0,0]);
  B([1.93,1.1,-.55],[.05,.9,.42],4);win(1.9,1.4,.8,.4,.45,0);win(0,1.4,1.7,.45,.4,2);win(-1.9,1.4,0,.4,.4,1);lamp(2.05,1.95,.05);B([-.9,3.4,-.8],[.28,1.1,.28],1);B([2.4,.2,-.55],[.45,.1,.6],1);
  for(let r=0;r<4;r++)for(let k=0;k<3;k++)B([-1.25+k*.95+(r%2)*.1,.42+r*.26,1.9],[.44,.115,.115],4)}
 else if(type===5){   // a tall narrow house: plaster below, a timber floor jutting out above with a balcony
  B([0,-.4,0],[2.2,.9,2.2],1);B([0,1.5,0],[2.05,1.1,2.05],6);B([.15,3.55,0],[2.35,1,2.3],0);roofZ(-2.6,2.9,2.8,4.5,7.1);for(const x of[2.5,-2.2])triP(mb,[x,4.55,-2.3],[x,4.55,2.3],[x,6.75,0],23,0,[x,0,0]);
  B([3,2.6,0],[.5,.06,1.7],0);for(const sz of[-1,1]){B([3.45,3.05,sz*1.65],[.05,.45,.05],4);B([3.45,1.2,sz*1.65],[.07,1.4,.07],4)}B([3.45,3.5,0],[.05,.05,1.7],4);for(let k=-3;k<=3;k++)B([3.45,3.05,k*.42],[.03,.42,.03],4);
  B([2.1,1.3,0],[.05,1,.5],4);win(2.05,1.7,1.3,.4,.55,0);win(2.05,1.7,-1.3,.4,.55,0);B([2.52,3.5,0],[.04,.85,.42],4);win(2.5,3.7,1.35,.38,.5,0);win(2.5,3.7,-1.35,.38,.5,0);win(2.5,5.5,0,.3,.35,0);win(0,1.7,2.05,.5,.5,2);win(.2,3.7,2.3,.5,.45,2);win(0,1.7,-2.05,.5,.5,3);win(-2.2,3.7,0,.5,.45,1);
  lamp(2.25,2.25,.85);B([-1.2,6.1,1.1],[.33,1.9,.33],1);B([2.6,.2,0],[.5,.1,.7],1);
  for(const z of[-1.1,0,1.1]){B([3.52,3.42,z],[.12,.09,.42],0);blobM(mb,[3.54,3.62,z],[.26,.2,.44],22,3,6);blobM(mb,[3.6,3.1,z+.2],[.14,.32,.2],22,3,6)}blobM(mb,[3.1,2.85,1.5],[.3,.3,.3],22,3,6)}
 else if(type===6){   // a two storey home: plaster below, timber above set back behind a terrace with planters, a lean-to at the side
  B([0,-.4,0],[2.8,.9,2.3],1);B([0,1.5,0],[2.65,1.1,2.15],6);B([-.5,3.6,0],[2.1,1,2.15],0);roofZ(-2.95,1.95,2.65,4.5,6.5);for(const x of[1.6,-2.6])triP(mb,[x,4.55,-2.15],[x,4.55,2.15],[x,6.2,0],23,0,[x,0,0]);
  B([2.35,2.64,0],[.75,.06,2.35],0);for(const sz of[-1,1]){B([3.02,1.2,sz*2.25],[.07,1.42,.07],4);B([3.02,3.1,sz*2.25],[.05,.45,.05],4);B([2.3,3.5,sz*2.3],[.75,.04,.04],4);for(let k=0;k<4;k++)B([1.75+k*.42,3.1,sz*2.3],[.03,.42,.03],4)}B([3.02,3.5,0],[.05,.05,2.3],4);for(let k=-5;k<=5;k++)B([3.02,3.1,k*.42],[.03,.42,.03],4);
  for(const z of[-1.6,-.5,.6,1.7]){B([3.1,3.42,z],[.12,.09,.44],0);blobM(mb,[3.12,3.64,z],[.26,.22,.46],22,3,6);blobM(mb,[3.18,3.05,z-.15],[.13,.36,.2],22,3,6)}blobM(mb,[2.3,2.95,2.05],[.3,.4,.3],22,3,6);blobM(mb,[2.2,2.95,-2],[.28,.36,.28],22,3,6);
  B([2.68,1.3,-.7],[.05,1,.5],4);win(2.65,1.7,.9,.55,.55,0);B([1.63,3.5,.7],[.04,.85,.4],4);win(1.6,3.7,-1,.5,.5,0);win(1.6,5.35,0,.28,.3,0);win(0,1.7,2.15,.5,.5,2);win(-.6,3.7,2.15,.5,.45,2);win(0,1.7,-2.15,.5,.5,3);win(-.6,3.7,-2.15,.5,.45,3);win(-2.65,1.7,0,.5,.5,1);win(-2.6,3.7,0,.45,.45,1);
  B([-.8,.9,2.95],[1.5,.95,.8],0);quadP(mb,[-2.45,1.85,3.85],[.85,1.85,3.85],[.85,2.55,2.15],[-2.45,2.55,2.15],23,2,3.3,1.9,[0,.9,.4]);win(-.8,1.1,3.75,.4,.35,2);
  lamp(2.85,2.2,.1);lamp(1.8,4.3,-.1);B([-1.6,5.7,-1],[.33,1.7,.33],1);B([3.2,.2,-.7],[.5,.1,.7],1);B([3.9,0,-.7],[.4,.1,.8],1)}
 else if(type===7){   // a round stone tower house under a cone of shingles, with a porch and a lean-to
  ringP(mb,[[2.15,-.9,0],[2.1,.5,.4],[2,4.3,1.6]],14,23,1,5);ringP(mb,[[2.55,4.2,0],[1.4,5.6,.6],[.06,7.2,1.2]],14,23,2,4);B([1.95,1.05,0],[.12,1.05,.5],4);rwin(2.03,3.2,0,.36);win(0,2.2,2.02,.35,.45,2);win(0,2.2,-2.02,.35,.45,3);win(-2.02,3.2,0,.35,.45,1);
  B([2.6,2.3,0],[.65,.05,.95],0);for(const z of[-.82,.82])B([3.12,1.1,z],[.06,1.2,.06],4);B([2.75,-.05,0],[.65,.1,.85],1);lamp(2.35,2,.95);B([-.9,5.9,.6],[.25,1.1,.25],1);
  B([-.3,.7,2.55],[1.3,.8,.7],0);quadP(mb,[-1.75,1.5,3.35],[1.15,1.5,3.35],[1.15,2.2,1.85],[-1.75,2.2,1.85],23,2,2.9,1.7,[0,.9,.4]);blobM(mb,[2.2,.3,1.5],[.4,.35,.4],22,3,6);blobM(mb,[2.2,.3,-1.5],[.36,.3,.36],22,3,6)}
 else if(type===8){   // a cabin up on posts with a deck round it and steps down
  for(const x of[-1.9,1.9,3])for(const z of[-1.8,1.8])B([x,.4,z],[.1,1.45,.1],4);B([.55,1.85,0],[2.65,.08,2.15],0);B([-.3,3,0],[1.8,1.05,1.7],0);roofZ(-2.4,1.95,2.2,4,5.5);for(const x of[1.5,-2.1])triP(mb,[x,4.05,-1.7],[x,4.05,1.7],[x,5.3,0],23,0,[x,0,0]);
  B([1.53,2.9,-.5],[.04,.92,.4],4);win(1.5,3.1,.7,.4,.45,0);win(-.3,3.1,1.7,.45,.4,2);win(-.3,3.1,-1.7,.45,.4,3);win(-2.1,3.1,0,.4,.4,1);B([3.15,2.75,.45],[.04,.04,1.7],4);for(let k=0;k<5;k++)B([3.15,2.35,-1.2+k*.83],[.035,.42,.035],4);for(const z of[-2.1,2.1]){B([1.6,2.75,z],[1.6,.04,.04],4);for(let k=0;k<4;k++)B([.2+k*.95,2.35,z],[.035,.42,.035],4)}
  for(let k=0;k<7;k++)B([3.35+k*.3,1.78-k*.3,-1.65],[.17,.04,.45],0);lamp(1.72,3.7,.2);B([-1.2,5,.9],[.24,1,.24],1);for(const z of[.2,1.5]){B([3.2,2.95,z],[.12,.08,.4],0);blobM(mb,[3.2,3.14,z],[.24,.2,.42],22,3,6)}}
 else if(type===9){   // an A-frame: the roof comes down to the ground on both sides, the front is all gable
  B([0,-.5,0],[2.9,.7,2.7],1);roofZ(-2.7,2.9,2.95,.15,5.4);for(const x of[2.5,-2.5])triP(mb,[x,.2,-2.65],[x,.2,2.65],[x,5.05,0],23,0,[x,0,0]);B([2.53,1.2,0],[.04,1,.45],4);win(2.5,1.3,1.25,.35,.45,0);win(2.5,1.3,-1.25,.35,.45,0);win(2.5,3.3,0,.42,.45,0);win(-2.5,2,0,.5,.6,1);
  B([3.5,.15,0],[.95,.06,2],0);B([4.65,-.05,0],[.3,.1,.8],1);for(const z of[-1.9,1.9])B([4.35,.55,z],[.05,.4,.05],4);lamp(2.66,2.45,.95);B([-1,4.6,1.25],[.28,1.3,.28],1);for(const z of[-1.25,1.25]){B([2.62,.78,z],[.12,.08,.4],0);blobM(mb,[2.64,.95,z],[.2,.17,.4],22,3,6)}}
 else if(type===10){   // a long low cottage side on to the way: two doors, a porch on posts, a dormer, two chimneys
  const roofX=(z0,z1,ex,ey,ry)=>{for(const s of[-1,1])quadP(mb,[s*ex,ey,z1],[s*ex,ey,z0],[0,ry,z0],[0,ry,z1],23,2,(z1-z0),Math.hypot(ex,ry-ey),[s,.5,0])};
  B([0,-.4,0],[2.2,.9,4.1],1);B([0,1.4,0],[2.05,1,3.95],6);roofX(-4.4,4.4,2.7,2.2,4.6);for(const z of[3.95,-3.95])triP(mb,[-2.05,2.4,z],[2.05,2.4,z],[0,4.3,z],23,6,[0,0,z]);
  B([2.08,1.2,-1.6],[.04,1,.45],4);B([2.08,1.2,2.1],[.04,1,.42],4);win(2.05,1.5,.3,.5,.5,0);win(2.05,1.5,-3.1,.4,.5,0);win(2.05,1.5,3.25,.35,.5,0);win(-2.05,1.5,2,.5,.5,1);win(-2.05,1.5,-2,.5,.5,1);win(0,1.5,3.95,.5,.5,2);win(0,1.5,-3.95,.5,.5,3);
  quadP(mb,[2.05,2.5,-2.9],[2.05,2.5,-.3],[3.35,2.05,-.3],[3.35,2.05,-2.9],23,2,2.6,1.4,[.3,.9,0]);for(const z of[-2.8,-.4])B([3.25,1,z],[.06,1.1,.06],4);B([2.7,-.02,-1.6],[.7,.1,1.4],1);B([1.2,3.15,1.2],[.6,.42,.6],6);B([1.2,3.62,1.2],[.72,.06,.72],2);win(1.8,3.15,1.2,.35,.28,0);
  B([0,4.7,-2.5],[.3,.9,.3],1);B([0,4.6,2.8],[.26,.8,.26],1);lamp(2.22,2.1,-.75);lamp(2.22,2.1,2.9);for(const z of[.3,3.25]){B([2.18,.95,z],[.12,.08,.45],0);blobM(mb,[2.2,1.12,z],[.2,.17,.44],22,3,6)}}
 else if(type===0){B([0,-.6,0],[3.2,1,3],1);B([4.1,.33,0],[1,.08,2.7],0);for(const z of[-2.5,2.5])B([5,-.45,z],[.08,.75,.08],4);for(const s of[-1,1]){B([5.05,.95,s*1.7],[.04,.04,1],4);for(const z of[.72,1.7,2.68])B([5.05,.68,s*z],[.04,.28,.04],4)}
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
function bridgeMesh(open){const mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);B([0,-.18,0],[.95,.18,.52],1);for(const s of[-1,1])B([s*.86,.17,0],[.11,.2,.52],9);if(!open)B([0,-1.75,0],[.95,1.4,.52],1);return mb.build()}
function pierMesh(){const mb=new MB(),n=12,R=2.6,ry=1.9,y0=-.42-ry,P=k=>{const a=k/n*3.14159;return [Math.cos(a)*R,y0+Math.sin(a)*ry]};
 for(let k=0;k<n;k++){const a=P(k),b=P(k+1);quadP(mb,[-.96,a[1],a[0]],[.96,a[1],a[0]],[.96,b[1],b[0]],[-.96,b[1],b[0]],23,1,3,.7,[0,-1,0]);for(const s of[-1,1])quadP(mb,[s*.97,a[1],a[0]],[s*.97,b[1],b[0]],[s*.97,.05,b[0]],[s*.97,.05,a[0]],23,9,.7,1.5,[s,0,0])}
 for(const s of[-1,1])boxM(mb,[0,y0-1,s*(R+.3)],[.97,1.6,.34],23,1);return mb.build()}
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

// ---------------------------------------------------------------- enchanted places: ruins of old stone, arches of living root
// a box with any three half-axes (ax x ay must point along az)
function oboxM(mb,c,ax,ay,az,part,e1){const F=[[ax,ay,az],[v3.mul(ax,-1),az,ay],[ay,az,ax],[v3.mul(ay,-1),ax,az],[az,ax,ay],[v3.mul(az,-1),ay,ax]];
 for(const [n,u,v] of F){const P=(a,b)=>[c[0]+n[0]+u[0]*a+v[0]*b,c[1]+n[1]+u[1]*a+v[1]*b,c[2]+n[2]+u[2]*a+v[2]*b],nn=v3.norm(n),su=v3.len(u)*1.2,sv=v3.len(v)*1.2;
  const a=mb.vert(P(-1,-1),nn,0,0,part,e1,0,1),b=mb.vert(P(1,-1),nn,su,0,part,e1,0,1),d=mb.vert(P(1,1),nn,su,sv,part,e1,0,1),e=mb.vert(P(-1,1),nn,0,sv,part,e1,0,1);mb.quad(a,b,d,e)}}
// a stone drum: eight sides, slightly out of true
function drumM(mb,c,r,h,rot,tilt){const S=8,base=mb.v.length/12,ty=tilt||0;for(const top of[0,1])for(let j=0;j<=S;j++){const a=j/S*6.28318+rot,x=Math.cos(a)*r,z=Math.sin(a)*r;mb.vert([c[0]+x,c[1]+(top?h:0)+(top?x*ty:0),c[2]+z],[Math.cos(a),0,Math.sin(a)],j/S*3,top?h*1.2:0,23,1,0,top?1:.7)}
 for(let j=0;j<S;j++){const a=base+j;mb.quad(a,a+S+1,a+S+2,a+1)}const cc=mb.vert([c[0],c[1]+h,c[2]],[0,1,0],.5,.5,23,1,0,1),rb=mb.v.length/12;for(let j=0;j<=S;j++){const a=j/S*6.28318+rot,x=Math.cos(a)*r,z=Math.sin(a)*r;mb.vert([c[0]+x,c[1]+h+x*ty,c[2]+z],[0,1,0],.5+x,.5+z,23,1,0,1)}for(let j=0;j<S;j++)mb.i.push(cc,rb+j+1,rb+j)}
function ruinArchMesh(){const R=rng(9113),rr=(a,b)=>a+(b-a)*R(),mb=new MB();
 for(const s of[-1,1]){let y=-.5;for(let k=0;k<5;k++){const h=rr(.24,.31);boxM(mb,[s*(1.98+rr(-.04,.04)),y+h,rr(-.03,.03)],[.4+rr(-.03,.03),h,.52+rr(-.03,.03)],23,1);y+=h*2}
  boxM(mb,[s*2.9,-.1,rr(-.1,.1)],[.5,.42,.46],23,1);if(s<0)boxM(mb,[s*2.85,.62,.05],[.36,.3,.4],23,1)}
 const n=9;for(let k=0;k<n;k++){const a=(k+.5)/n*3.14159,ca=Math.cos(a),sa=Math.sin(a),rad=1.93+rr(-.03,.03),c=[ca*rad,2.25+sa*rad,rr(-.03,.03)],t=3.14159*1.93/n*.5+.02;
  oboxM(mb,c,[ca*.3,sa*.3,0],[-sa*t,ca*t,0],[0,0,.5+(k===4?.06:0)],23,1)}
 // what is left of the wall above the arch, higher on one side
 boxM(mb,[1.75,3.62,0],[.62,.32,.44],23,1);boxM(mb,[2.05,4.2,.02],[.34,.26,.42],23,1);boxM(mb,[-1.95,3.5,0],[.42,.26,.44],23,1);boxM(mb,[.55,4.62,0],[.5,.2,.44],23,1);
 return mb.build()}
function ruinColMesh(broken){const R=rng(9127+broken*31),rr=(a,b)=>a+(b-a)*R(),mb=new MB();boxM(mb,[0,-.2,0],[.46,.32,.46],23,1);let y=.12;const nd=broken?2+broken%2:6;
 for(let k=0;k<nd;k++){const h=rr(.46,.58),last=k===nd-1;drumM(mb,[rr(-.025,.025),y,rr(-.025,.025)],.29-k*.008,h,rr(0,6),broken&&last?rr(.25,.5):0);y+=h}
 if(!broken){boxM(mb,[0,y+.07,0],[.36,.07,.36],23,1);boxM(mb,[0,y+.24,0],[.44,.1,.44],23,1)}else{drumM(mb,[.75,-.22,.3],.28,.5,1,.1);oboxM(mb,[-.6,-.05,.55],[.3,.05,.1],[-.03,.2,0],[-.08,0,.26],23,1)}
 return mb.build()}
function ruinBlockMesh(){const R=rng(9151),rr=(a,b)=>a+(b-a)*R(),mb=new MB();oboxM(mb,[0,.1,0],[.5,.08,.1],[-.05,.3,0],[-.1,0,.42],23,1);oboxM(mb,[.9,0,.5],[.3,.1,.2],[-.08,.24,0],[-.16,0,.24],23,1);
 // a fallen drum lying on its side
 {const S=8,base=mb.v.length/12,c=[-.85,.16,-.45];for(const e of[0,1])for(let j=0;j<=S;j++){const a=j/S*6.28318;mb.vert([c[0]+(e?.55:0),c[1]+Math.cos(a)*.3,c[2]+Math.sin(a)*.3+(e?.2:0)],[0,Math.cos(a),Math.sin(a)],j/S*3,e*.7,23,1,0,.85)}for(let j=0;j<S;j++){const a=base+j;mb.quad(a,a+1,a+S+2,a+S+1)}}
 return mb.build()}
function ruinWallMesh(){const R=rng(9173),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),top=x=>2.9-Math.abs(x+.6)*.75+.5*Math.sin(x*2.1);
 for(let row=0;row<8;row++){const y=-.45+row*.42,off=row%2?.42:0;for(let k=-3;k<=3;k++){const x=k*.84+off;if(y+.2>top(x))continue;if(row>=2&&row<=4&&Math.abs(x-.5)<.5)continue;boxM(mb,[x+rr(-.02,.02),y+.21,rr(-.03,.03)],[.41,.2,.3+rr(-.02,.03)],23,1)}}
 // the lintel over the window and a few stones that fell out
 boxM(mb,[.5,2.08,0],[.72,.14,.33],23,1);oboxM(mb,[1.4,-.2,.9],[.4,.06,.08],[-.04,.2,0],[-.06,0,.3],23,1);oboxM(mb,[-1.9,-.22,.8],[.3,.1,-.2],[-.05,.2,0],[.2,0,.3],23,1);return mb.build()}
// roots that rise on one side of the path, go over it and come down on the other
function rootArchMesh(seed){const R=rng(seed*733+11),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),n=16;
 for(let q=0;q<6;q++){const rx=rr(2.05,2.6),ry=rr(2.5,3.05),z0=rr(-.5,.5),zs=q<4?rr(-.2,.2):(q===4?.55:-.55),p1=rr(0,6),p2=rr(0,6),rad=q<2?rr(.17,.24):rr(.07,.14),pts=[];
  for(let k=0;k<=n;k++){const t=k/n,a=-.22+t*(3.14159+.44),ca=Math.cos(a),sa=Math.sin(a),fl=Math.pow(Math.abs(ca),6)*.9;
   pts.push({p:[-ca*rx*(1+.07*Math.sin(a*3+p1))-Math.sign(ca)*fl,sa*ry*(1+.06*Math.sin(a*2+p2))-.25,z0+zs*(t*2-1)+.16*Math.sin(a*2.5+p1)],r:rad*(1+.9*Math.pow(Math.abs(ca),3))})}
  tube(mb,pts,q<2?7:5,0,.5,{ao:(t,p)=>.55+.45*sat(p[1]/2.4)});
  // thin rootlets that hang from the roof
  if(q<4)for(let h=0;h<3;h++){const o=pts[5+Math.floor(R()*7)].p,L=rr(.3,.95),dx=rr(-.12,.12),dz=rr(-.12,.12);tube(mb,[{p:[o[0],o[1],o[2]],r:.022},{p:[o[0]+dx*.5,o[1]-L*.5,o[2]+dz*.5],r:.015},{p:[o[0]+dx,o[1]-L,o[2]+dz],r:.006}],3,0,1)}}
 return mb.build()}
// ---- the gardens: clipped shapes, a leafy cover for the arches, flowering shrubs, timber steps and walls, edging
function gquad(mb,c,ax,ay,n,part,e1){const P=(sx,sy)=>[c[0]+ax[0]*sx+ay[0]*sy,c[1]+ax[1]*sx+ay[1]*sy,c[2]+ax[2]*sx+ay[2]*sy];const a=mb.vert(P(-.5,-.5),n,0,0,part,e1,.4,1),b=mb.vert(P(.5,-.5),n,1,0,part,e1,.4,1),d=mb.vert(P(.5,.5),n,1,1,part,e1,.4,1),e=mb.vert(P(-.5,.5),n,0,1,part,e1,.4,1);mb.quad(a,b,d,e)}
function gleaf(mb,R,p,out,size,shape){const rr=(a,b)=>a+(b-a)*R(),ay=v3.norm([out[0]*.5+rr(-1,1),out[1]*.5+rr(-1.1,.5),out[2]*.5+rr(-1,1)]),ax=v3.norm(v3.cross(ay,[rr(-.4,.4)+out[0],out[1]+.3,rr(-.4,.4)+out[2]]));card(mb,[p[0]-ay[0]*size*.25,p[1]-ay[1]*size*.25,p[2]-ay[2]*size*.25],v3.mul(ax,size*.95),v3.mul(ay,size),4+shape,v3.norm([out[0],out[1]+.45,out[2]]),rr(.3,.8),rr(.55,1),17)}
function gbloom(mb,R,p,out,size){const rr=(a,b)=>a+(b-a)*R(),n=v3.norm([out[0],out[1]+.6,out[2]]),ax=v3.norm(v3.cross(n,[rr(-1,1),rr(-.2,.2),rr(-1,1)])),ay=v3.cross(n,ax);gquad(mb,p,v3.mul(ax,size),v3.mul(ay,size),[0,1,0],9,4)}
const GAW=1.75,GAH=2.9,garchPt=s=>{const leg=1.25,arc=4.9,T=leg*2+arc,d=s*T;if(d<leg)return[[-GAW,d,0],[-1,0,0]];if(d>T-leg)return[[GAW,T-d,0],[1,0,0]];const a=3.14159*(1-(d-leg)/arc);return[[Math.cos(a)*GAW,leg+Math.sin(a)*(GAH-leg),0],v3.norm([Math.cos(a)*(GAH-leg),Math.sin(a)*GAW,0])]};
function gvineMesh(seed){const R=rng(seed*311+17),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),thin=rr(.25,.6),shape=seed%2;
 for(let k=0;k<330;k++){const s=R(),q=garchPt(s),h=q[0][1];if(Math.abs(s-thin)<.05&&R()<.6)continue;const o=rr(-.04,.2),z=rr(-.3,.3);gleaf(mb,R,[q[0][0]+q[1][0]*o,h+q[1][1]*o,z],q[1],rr(.13,.25),R()<.8?shape:1-shape)}
 for(let t=0;t<12;t++){const s=rr(.2,.8),q=garchPt(s),z=rr(-.26,.26),len=rr(.25,.75);for(let k=0;k<len/.09;k++)gleaf(mb,R,[q[0][0]-q[1][0]*.05+rr(-.03,.03),q[0][1]-.05-k*.09,z+rr(-.03,.03)],[0,-.3,z>0?1:-1],rr(.1,.17),shape)}
 for(let k=0;k<34;k++){const s=rr(.06,.94),q=garchPt(s),o=rr(.12,.24);gbloom(mb,R,[q[0][0]+q[1][0]*o,q[0][1]+q[1][1]*o,rr(-.32,.32)],q[1],rr(.1,.17))}return mb.build()}
function gvspanMesh(seed){const R=rng(seed*419+5),rr=(a,b)=>a+(b-a)*R(),mb=new MB();for(const s of[.17,.3,.41,.5,.59,.7,.83]){if(R()<.18)continue;const q=garchPt(s+rr(-.02,.02)),sag=rr(.06,.22);for(let k=0;k<26;k++){const z=.25+k/26*1.5+rr(-.04,.04),dy=-sag*Math.sin((z-.25)/1.5*3.14159);
   gleaf(mb,R,[q[0][0]+rr(-.07,.07),q[0][1]+dy+rr(-.05,.05),z],q[1],rr(.12,.22),seed%2);if(R()<.07)gbloom(mb,R,[q[0][0]+q[1][0]*.1,q[0][1]+dy+q[1][1]*.1,z],q[1],rr(.09,.15));if(R()<.1)for(let d=1;d<4;d++)gleaf(mb,R,[q[0][0],q[0][1]+dy-d*.09,z],[0,-.3,0],.12,seed%2)}}return mb.build()}
function topiMesh(kind){const mb=new MB();if(kind===0)blobM(mb,[0,.4,0],[.44,.42,.44],22,3,12);else if(kind===1){blobM(mb,[0,.5,0],[.36,.56,.36],22,3,12);blobM(mb,[0,1,0],[.2,.42,.2],22,3,10)}
 else{tube(mb,[{p:[0,0,0],r:.035},{p:[0,1.2,0],r:.025}],5,0,1);blobM(mb,[0,.36,0],[.36,.3,.36],22,3,12);blobM(mb,[0,.86,0],[.27,.22,.27],22,3,10);blobM(mb,[0,1.25,0],[.18,.16,.18],22,3,10)}return mb.build()}
function hedgeMesh(){const mb=new MB();boxM(mb,[0,.2,0],[.52,.21,.17],22,4);return mb.build()}
function rhodMesh(seed){const R=rng(seed*733+3),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),B=[[0,.75,0,.75]];for(let k=0;k<4;k++){const a=k*1.57+rr(0,.8);B.push([Math.cos(a)*rr(.4,.65),rr(.45,.8),Math.sin(a)*rr(.4,.65),rr(.42,.6)])}
 for(const b of B){tube(mb,[{p:[0,0,0],r:.03},{p:[b[0]*.5,b[1]*.6,b[2]*.5],r:.02},{p:[b[0],b[1],b[2]],r:.01}],4,0,1);const n=Math.floor(b[3]*b[3]*150);for(let k=0;k<n;k++){const d=v3.norm([rr(-1,1),rr(-.5,1),rr(-1,1)]),r=b[3]*rr(.7,1),p=[b[0]+d[0]*r,Math.max(.08,b[1]+d[1]*r*.8),b[2]+d[2]*r];
   if(R()<.16)gbloom(mb,R,[p[0]+d[0]*.05,p[1]+d[1]*.05,p[2]+d[2]*.05],d,rr(.14,.24));else gleaf(mb,R,p,d,rr(.17,.3),0)}}return mb.build()}
function gstepMesh(){const mb=new MB();boxM(mb,[0,-.09,.19],[1.3,.09,.05],23,0);for(const sx of[-1.26,1.26])boxM(mb,[sx,-.1,0],[.05,.12,.25],23,0);boxM(mb,[0,-.13,-.03],[1.22,.12,.2],23,5);return mb.build()}
function gwallMesh(){const mb=new MB();for(let j=0;j<4;j++)boxM(mb,[0,-.115-.235*j,(j%2)*.012],[.515,.11,.06],23,0);boxM(mb,[.44,-.42,.085],[.05,.54,.035],23,0);return mb.build()}
function solarMesh(){const mb=new MB();boxM(mb,[0,.12,0],[.008,.13,.008],23,4);boxM(mb,[0,.3,0],[.035,.008,.035],23,4);bulbM(mb,[0,.265,0],.024,24,2,0);return mb.build()}
function kerbMesh(){const mb=new MB();boxM(mb,[0,.02,0],[.54,.06,.055],23,1);return mb.build()}
function gclumpMesh(seed){const R=rng(seed*521+9),rr=(a,b)=>a+(b-a)*R(),mb=new MB();for(let k=0;k<18;k++){const a=R()*6.283,r=rr(.03,.24),d=[Math.cos(a),.5,Math.sin(a)];gleaf(mb,R,[d[0]*r,rr(.03,.2),d[2]*r],d,rr(.1,.17),seed%2)}
 for(let k=0;k<20;k++){const a=R()*6.283,r=Math.sqrt(R())*.27,d=[Math.cos(a)*r*2,1,Math.sin(a)*r*2];gbloom(mb,R,[Math.cos(a)*r,.13+.24*(1-r*r*13)+rr(-.03,.05),Math.sin(a)*r],d,rr(.08,.13))}return mb.build()}
// ---- the light festival: tubes and bulbs of part 29, whose colour comes from the instance; e1 = kind of light (0 steady, 1 falling drop, 2 twinkle, 3 flow, 4 flow in a hue of its own) + a share of the colour spread
function ftube(mb,pts,S,e1,vs){const b0=mb.v.length;tube(mb,pts,S,29,vs||1);for(let k=b0;k<mb.v.length;k+=12)mb.v[k+9]=e1}
function fmetMesh(seed){const R=rng(seed*91+5),mb=new MB();for(let k=0;k<8;k++){const a=R()*6.28,d=Math.sqrt(R())*1.5,x=Math.cos(a)*d,z=Math.sin(a)*d,y0=-R()*.9,L=.7+R()*.9,ho=R()*.99;tube(mb,[{p:[x,.5,z],r:.004},{p:[x,y0,z],r:.004}],3,25,1);ftube(mb,[{p:[x,y0,z],r:.022},{p:[x,y0-L,z],r:.022}],5,1+ho,1/L)}return mb.build()}
function fneonMesh(seed){const R=rng(seed*37+3),mb=new MB();for(let k=0;k<3;k++){const y0=.3+k*.55,p1=R()*6.28,p2=R()*6.28,a1=.12+R()*.2,f1=1.5+R()*2,pts=[];for(let i=0;i<=40;i++){const t=i/40,e=Math.sin(t*3.14159);pts.push({p:[t*6,y0+e*(a1*Math.sin(t*f1*6.28+p1)+.1*Math.sin(t*9+p2)),e*.25*Math.sin(t*5+p2)],r:.028})}ftube(mb,pts,5,(k/3)*.99,1)}return mb.build()}
function fwrapMesh(){const mb=new MB(),n=150;for(let i=0;i<n;i++){const t=i/n,a=t*6.28318*11,r=.42-.12*t,y=.15+t*4.2;bulbM(mb,[Math.cos(a)*r,y,Math.sin(a)*r],.028,29,2+((i*.618)%1)*.99,0)}return mb.build()}
function ffibMesh(){const R=rng(31),mb=new MB();for(let k=0;k<70;k++){const a=R()*6.28,d=1+R()*1.8,h=2.2+R()*1.6,pts=[],ns=8;for(let i=0;i<=ns;i++){const t=i/ns,rr=d*(1-(1-t)*(1-t));pts.push({p:[Math.cos(a)*rr,-h*t*t,Math.sin(a)*rr],r:.011})}ftube(mb,pts,3,2+R()*.99,1/(d+h))}return mb.build()}
function fskyMesh(){const mb=new MB();ringP(mb,[[.2,0,0],[.3,.42,.6],[.29,.58,.85],[.2,.66,.95],[.01,.68,1]],10,29,7,1);ringP(mb,[[.2,0,0],[.06,.03,0]],10,29,7,1);return mb.build()}   // a paper sky lantern
// a palm (long arching fronds on a tall thin trunk) or a tree fern (a wide flat crown on a short shaggy one)
function fpalmMesh(seed,fernK){const R=rng(seed*613+(fernK?77:5)),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),H=fernK?rr(1.7,2.4):rr(3,3.8),bx=rr(-.15,.15),pts=[];
 for(let k=0;k<=6;k++){const t=k/6;pts.push({p:[bx*t*t,-.3+(H+.3)*t,rr(-.03,.03)],r:(fernK?.095:.07)*(1.3-.4*t)})}
 tube(mb,pts,7,0,1);const nf=fernK?15:12;
 for(let f=0;f<nf;f++){const an=f*2.4+rr(0,.5),up=f%3===0,len=fernK?rr(1.6,2.3):rr(2.6,3.5),dir=[Math.cos(an),0,Math.sin(an)],rise=up?rr(1,1.4):rr(.45,.8),droop=up?rr(.8,1):rr(.75,1.05);
  strip(mb,arch([bx+dir[0]*.06,H,dir[2]*.06],dir,len,rise,droop,7),u=>len*(fernK?.3:.2)*(.25+.75*Math.sin(Math.min(1,u*1.08)*2.9))+.03,[0,1,0],2,dir,1,1)}
 return mb.build()}
function fdroneMesh(){const mb=new MB();bulbM(mb,[0,0,0],.5,29,8,0);return mb.build()}   // one light of a drone display
function fstakeMesh(){const mb=new MB();boxM(mb,[0,.1,0],[.006,.11,.006],23,4);bulbM(mb,[0,.24,0],.035,29,0,0);return mb.build()}
function fflwrMesh(){const mb=new MB();boxM(mb,[0,.13,0],[.006,.14,.006],23,4);for(let k=0;k<5;k++){const a=k*1.2566;bulbM(mb,[Math.cos(a)*.075,.3,Math.sin(a)*.075],.042,29,0,0)}bulbM(mb,[0,.315,0],.03,29,.5,0);return mb.build()}
function fspotMesh(){const mb=new MB();boxM(mb,[0,.07,0],[.07,.07,.09],23,4);bulbM(mb,[0,.15,0],.05,29,0,0);return mb.build()}
// a picture drawn in tubes of light on two thin posts: a butterfly, a flower, a star
function fpicMesh(kind){const mb=new MB(),C=1.35,line=(f,n,e1,r)=>{const pts=[];for(let i=0;i<=n;i++){const q=f(i/n);pts.push({p:[q[0],C+q[1],0],r:r||.022})}ftube(mb,pts,5,e1,1)};
 for(const sx of[-.45,.45])boxM(mb,[sx,.45,-.04],[.015,.45,.015],23,4);
 if(kind===0){for(const s of[-1,1]){line(t=>{const a=t*6.28318,r=.5*Math.abs(Math.sin(a));return[s*(.04+r*Math.abs(Math.cos(a*.5-.5))*1.1),r*Math.sin(a*.5+.2)*1.1+.05]},50,0);line(t=>{const a=t*6.28318,r=.34*Math.abs(Math.sin(a));return[s*(.04+r*Math.abs(Math.cos(a*.5+.4))),-.1-r*Math.sin(a*.5+.3)*1.1]},40,.33)}line(t=>[0,-.4+t*.8],6,.66,.03);for(const s of[-1,1])line(t=>[s*t*.2,.4+t*.28-t*t*.1],6,.66,.012)}
 else if(kind===1){line(t=>{const a=t*6.28318,r=.2+.36*Math.abs(Math.cos(a*2.5));return[Math.cos(a)*r,Math.sin(a)*r+.05]},90,0);line(t=>{const a=t*6.28318;return[Math.cos(a)*.11,Math.sin(a)*.11+.05]},20,.5);line(t=>[.05*Math.sin(t*5),-.9+t*.45],8,.25,.02)}
 else{line(t=>{const k=Math.min(9.999,t*10),i=Math.floor(k),f=k-i,P=j=>{const a=j*.6283+1.5708,r=j%2?.24:.58;return[Math.cos(a)*r,Math.sin(a)*r]},A=P(i),B=P(i+1);return[A[0]+(B[0]-A[0])*f,A[1]+(B[1]-A[1])*f+.05]},60,0);line(t=>{const a=t*6.28318;return[Math.cos(a)*.75,Math.sin(a)*.75+.05]},48,.4,.014)}
 return mb.build()}
// an abstract work in neon tubes on two thin posts: bars, zigzags, waves, rings and arcs in many colours (0 to 3 and 6), an eye with lashes (4), two faces drawn in one line each (5)
function fabsMesh(v){const R=rng(300+v*17),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),C=1.55,
  line=(f,n,e1,r)=>{const pts=[];for(let i=0;i<=n;i++){const q=f(i/n);pts.push({p:[q[0],C+q[1],q[2]||0],r:r||.024})}ftube(mb,pts,5,e1,1)},
  poly=(P,e1,r,z)=>line(t=>{const k=Math.min(P.length-1.0001,t*(P.length-1)),i=Math.floor(k),f=k-i;return[P[i][0]+(P[i+1][0]-P[i][0])*f,P[i][1]+(P[i+1][1]-P[i][1])*f,z||0]},(P.length-1)*5,e1,r),
  seg=(x,y,a,L)=>[[x-Math.cos(a)*L/2,y-Math.sin(a)*L/2],[x+Math.cos(a)*L/2,y+Math.sin(a)*L/2]],
  el=(k,x,y,a,L,e1,z)=>{const S=seg(x,y,a,L),nx=-Math.sin(a),ny=Math.cos(a),at=t=>[S[0][0]+(S[1][0]-S[0][0])*t,S[0][1]+(S[1][1]-S[0][1])*t];
   if(k===0)poly(S,e1,.028,z);                                                                                         // a bar
   else if(k===1){const n=4+Math.floor(R()*4),w=.09+R()*.08,P=[];for(let i=0;i<=n;i++){const p=at(i/n),s=i%2?1:-1;P.push([p[0]+nx*w*s,p[1]+ny*w*s])}poly(P,e1,.024,z)}   // a zigzag
   else if(k===2){const n=2.5+Math.floor(R()*3),w=.08+R()*.07;line(t=>{const p=at(t),s=Math.sin(t*6.28318*n)*w;return[p[0]+nx*s,p[1]+ny*s,z]},40,e1)}   // a wave
   else if(k===3){const r=L*.32,a0=R()*6.28,sw=R()<.5?6.28318:3.4+R()*2;line(t=>[x+Math.cos(a0+t*sw)*r,y+Math.sin(a0+t*sw)*r,z],36,e1,.028)}   // a ring or an open arc
   else if(k===4){const w=.07;line(t=>{const q=t*2,h=q<1?q:2-q,p=at(h),s=q<1?1:-1,c=Math.min(1,Math.min(h,1-h)*8+.25);return[p[0]+nx*w*s*c,p[1]+ny*w*s*c,z]},40,e1)}   // a long loop
   else{const r=L*.5;for(let j=0;j<3;j++)line(t=>[x+Math.cos(a+(t-.5)*1.9)*r*(1-j*.26),y+Math.sin(a+(t-.5)*1.9)*r*(1-j*.26),z],18,(e1+j*.06)%1,.022)}};   // arcs one inside the other
 for(const sx of[-.5,.5])boxM(mb,[sx,.42,-.06],[.016,.42,.016],23,4);boxM(mb,[0,.84,-.06],[.52,.012,.012],23,4);
 if(v===4){line(t=>[-.85+t*1.7,.5*Math.sin(t*3.14159)],28,0,.028);line(t=>[-.85+t*1.7,-.5*Math.sin(t*3.14159)],28,0,.028);
  for(let i=0;i<11;i++){const t=(i+.5)/11,x=-.85+t*1.7,y=.5*Math.sin(t*3.14159),L=.16+.16*Math.sin(t*3.14159),dx=(t-.5)*.5;for(const s of[-1,1])poly([[x,s*(y+.07)],[x+dx*L*2,s*(y+.07+L)]],s>0?.08:.14,.02)}
  line(t=>[Math.cos(t*6.28318)*.3,Math.sin(t*6.28318)*.3],30,.55,.028);line(t=>[Math.cos(.6+t*5.1)*.14,Math.sin(.6+t*5.1)*.14],18,.8,.026)}
 else if(v===5){poly([[-.75,.7],[-.3,.78],[-.22,.2],[-.4,-.05],[-.25,-.12],[-.3,-.4],[-.55,-.75],[-.8,-.5],[-.82,.3],[-.75,.7]],0,.028);                                    // a face seen from the front
  poly([[-.66,.42],[-.52,.5],[-.38,.42],[-.52,.34],[-.66,.42]],.12,.022);line(t=>[-.52+Math.cos(t*6.28318)*.04,.42+Math.sin(t*6.28318)*.04],10,.5,.02);poly([[-.62,-.38],[-.5,-.32],[-.42,-.4],[-.5,-.47],[-.62,-.38]],.9,.022);
  poly([[.05,.85],[.5,.6],[.72,.1],[.5,-.1],[.62,-.3],[.45,-.42],[.5,-.62],[.2,-.82],[-.12,-.5],[-.05,.1],[.18,.45],[.05,.85]],.3,.028,.03);                              // and one in profile, laid over it
  line(t=>[.34+Math.cos(t*6.28318)*.1,.34+Math.sin(t*6.28318)*.1],16,.62,.024,.03);poly([[.02,-.02],[.2,.08],[.38,-.02],[.2,-.1],[.02,-.02]],.72,.02,.03);poly([[.22,-.5],[.34,-.46],[.42,-.52]],.95,.022,.03);
  line(t=>[.62+.16*Math.sin(t*9),.62-t*1.3],22,.82,.022,-.03);poly([[-.2,.82],[.0,.6],[-.1,.42],[.08,.22]],.45,.022,-.03)}
 else if(v===6){el(3,-.38,.42,0,.9,.14,0);el(0,-.12,.2,1.05,.75,.42,.03);el(0,.1,.12,1.25,.9,.33,-.03);el(1,.55,.45,-.5,.7,0,0);el(2,-.5,-.25,.25,.7,.36,.03);el(4,-.05,-.42,.5,.95,.88,-.03);el(1,.5,-.45,1.3,.6,.02,.03);el(0,.3,-.15,0,.4,.36,0)}
 else{const n=6+v,K=[[1,2,0,3,4,5],[2,2,1,0,4,3],[0,0,4,1,3,5],[5,3,2,1,0,4]][v];for(let i=0;i<n;i++){const k=K[i%6],x=rr(-.6,.6),y=rr(-.55,.6),a=rr(-1.5,1.5),L=rr(.55,1.15);el(k,x,y,a,L,(i/n+R()*.05)%1,(i%3-1)*.035)}}
 return mb.build()}
// a short post and the rope that runs from it to the next one, 3 m on
function fropeMesh(){const mb=new MB();boxM(mb,[0,.42,0],[.028,.44,.028],23,0);const pts=[];for(let i=0;i<=8;i++){const t=i/8;pts.push({p:[0,.76-.1*Math.sin(t*3.14159),t*3],r:.014})}tube(mb,pts,4,23,1);return mb.build()}
function ffountMesh(){const mb=new MB();ftube(mb,[{p:[0,0,0],r:.07},{p:[0,2.5,0],r:.05},{p:[0,5,0],r:.02}],6,1,1/5);for(let k=0;k<16;k++){const a=k/16*6.28318,d=1.2+(k%3)*.5,pts=[];for(let i=0;i<=10;i++){const t=i/10;pts.push({p:[Math.cos(a)*d*t,4.8+.5*Math.sin(t*1.2)-4.9*t*t,Math.sin(a)*d*t],r:.02})}ftube(mb,pts,3,1+((k*.37)%1)*.99,1/5)}
 for(let k=0;k<12;k++){const a=k/12*6.28318+.2,pts=[];for(let i=0;i<=8;i++){const t=i/8;pts.push({p:[Math.cos(a)*(.4+1.5*t),.1+2.2*t-2.3*t*t,Math.sin(a)*(.4+1.5*t)],r:.016})}ftube(mb,pts,3,1+((k*.61)%1)*.99,1/2.5)}return mb.build()}
function flaserMesh(){const R=rng(53),mb=new MB();for(let k=0;k<7;k++){const yw=(k/6-.5)*1.1+(R()-.5)*.1,pt=.02+R()*.26,L=30+R()*14,d=[Math.cos(yw)*Math.cos(pt),Math.sin(pt),Math.sin(yw)*Math.cos(pt)];ftube(mb,[{p:[0,0,0],r:.012},{p:[d[0]*L*.5,d[1]*L*.5,d[2]*L*.5],r:.012},{p:[d[0]*L,d[1]*L,d[2]*L],r:.016}],3,5+(k/7)*.99,1)}return mb.build()}
// a moving light: three wide beams from one lamp, seen only in mist like the lasers; the instance sweeps and nods it
// the laser pond's kind: a wide flat fan of beams from one box on the ground, all in one plane, like a hand of cards held up
function flfanMesh(){const R=rng(977),mb=new MB(),N=4;for(let k=0;k<N;k++){const a=(k/(N-1)-.5)*1.25,pt=.3,L=39+R()*5,d=[Math.cos(a)*Math.cos(pt),Math.cos(a)*Math.sin(pt)+Math.sin(a)*.32,Math.sin(a)],dl=Math.hypot(d[0],d[1],d[2]);for(let q=0;q<3;q++)d[q]*=L/dl;ftube(mb,[{p:[0,.3,0],r:.012},{p:[d[0]*.5,.3+d[1]*.5,d[2]*.5],r:.026},{p:[d[0],.3+d[1],d[2]],r:.04}],3,5+(k/N)*.99,1)}
 // the flat sheet of light between the outer beams: it shows a slice of the smoke it cuts through (u = 5 marks it for the shader)
 {const NA=14,NR=4,L=38,pt=.3,id=[];for(let j=0;j<=NR;j++)for(let i=0;i<=NA;i++){const a=(i/NA-.5)*1.29,d=[Math.cos(a)*Math.cos(pt),Math.cos(a)*Math.sin(pt)+Math.sin(a)*.32,Math.sin(a)],dl=Math.hypot(d[0],d[1],d[2]),r=L*j/NR;id.push(mb.vert([d[0]/dl*r,.3+d[1]/dl*r,d[2]/dl*r],[0,1,0],Math.cos(a)*r/dl,Math.sin(a)*r/dl,29,5.87,0,1))}   // uv = where the point lies in the fan's own plane, so the shader can work out its exact angle and distance
  for(let j=0;j<NR;j++)for(let i=0;i<NA;i++){const a=id[j*(NA+1)+i],b=id[j*(NA+1)+i+1],c=id[(j+1)*(NA+1)+i+1],e=id[(j+1)*(NA+1)+i];mb.quad(a,b,c,e);mb.quad(a,e,c,b)}}
 boxM(mb,[0,.15,0],[.22,.15,.3],23,4);return mb.build()}
function fmoveMesh(){const R=rng(131),mb=new MB();for(let k=0;k<3;k++){const yw=(k-1)*.55+(R()-.5)*.2,pt=.38+R()*.45,L=24+R()*8,d=[Math.cos(yw)*Math.cos(pt),Math.sin(pt),Math.sin(yw)*Math.cos(pt)];ftube(mb,[{p:[0,.3,0],r:.025},{p:[d[0]*L*.5,.3+d[1]*L*.5,d[2]*L*.5],r:.08},{p:[d[0]*L,.3+d[1]*L,d[2]*L],r:.15}],5,5+(k/3)*.99,1)}boxM(mb,[0,.15,0],[.2,.15,.2],23,4);return mb.build()}
// ---- light festival, second round
// a small lantern that hangs from (x,y,z) on a cord: round, square or tear shaped
function flant(mb,x,y,z,s,k,cord){const P=[[[.02,0],[.4,-.1],[.5,-.5],[.4,-.9],[.02,-1]],[[.02,0],[.36,-.06],[.36,-1],[.02,-1.02]],[[.02,0],[.2,-.15],[.5,-.72],[.32,-1],[.02,-1]]][k%3];
 if(cord>0)tube(mb,[{p:[x,y+cord,z],r:.005},{p:[x,y,z],r:.005}],3,25,1);ringP(mb,P.map(q=>[q[0]*s,y-.04*s+q[1]*s,.5]),k%3===1?4:7,11,.5,1,x,z);boxM(mb,[x,y-.02*s,z],[.3*s,.035*s,.3*s],23,4);boxM(mb,[x,y-1.07*s,z],[.26*s,.03*s,.26*s],23,4)}
// 6 m of sagging rope hung with lanterns of mixed shapes and drops
function flropeMesh(seed){const R=rng(seed*71+9),mb=new MB(),sag=t=>-.22*Math.sin(t*3.14159),pts=[];for(let i=0;i<=12;i++){const t=i/12;pts.push({p:[t*6,sag(t),0],r:.016})}tube(mb,pts,4,23,1);
 for(let i=0;i<30;i++){const t=(i+.5)/30;bulbM(mb,[t*6,sag(t)-.03-((i*.618)%1)*.05,((i*.37)%1-.5)*.05],.02,29,2+((i*.618)%1)*.99,0)}
 for(let k=0;k<40+seed*8;k++){const t=R(),a=R()*6.28;gleaf(mb,R,[t*6,sag(t)-R()*R()*.3,Math.sin(a)*.04],[Math.cos(a)*.5,-.6,Math.sin(a)],.07+R()*.07,seed%2)}return mb.build()}
// leaves and a foot of moss on a slim post
function bivyMesh(seed){const R=rng(seed*57+11),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),top=rr(1.5,2.35),tw=rr(1.5,3.2),a0=rr(0,6.28);
 for(let k=0;k<64;k++){const t=R(),a=a0+t*6.28*tw+rr(-.5,.5),y=.05+t*top;gleaf(mb,R,[Math.cos(a)*.06,y,Math.sin(a)*.06],[Math.cos(a),.3,Math.sin(a)],rr(.07,.13),seed%2)}
 for(let k=0;k<46;k++){const a=rr(0,6.28),y=rr(0,.5)*rr(.3,1);gleaf(mb,R,[Math.cos(a)*.055,y,Math.sin(a)*.055],[Math.cos(a),.6,Math.sin(a)],rr(.03,.055),1)}return mb.build()}
// a timber frame over the path, 3 m of rail to the next one: lanterns on cords, small lights wound up the posts, leaves climbing them
// tunnels of light over the festival path, in pieces 2 m long: 0 close hoops of neon, 1 arches of single bulbs, 2 a net of tiny bulbs in winding bands of colour
// tree boardwalks: 2 m of hung deck with rails and netting; a round platform about a trunk with its braces and hanger ropes; a woven lantern on an arm
function ftwdeckMesh(){const mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);for(let k=0;k<8;k++)B([(k%2?.012:-.01),-.03,.125+k*.25],[.78-(k%3)*.015,.022,.112],0);
 for(const sx of[-.66,.66]){B([sx,-.1,1],[.05,.05,1],4);const rx=sx*1.24;B([rx,.5,.03],[.03,.58,.03],4);B([rx,1.06,1],[.03,.028,1],0);B([rx,.56,1],[.014,.014,1],4);B([rx,.06,1],[.014,.014,1],4);for(let i=0;i<10;i++)B([rx,.56,.2+i*.2],[.005,.5,.005],4)}return mb.build()}
function ftwplatMesh(){const mb=new MB(),RO=2,S=18;ringP(mb,[[.42,0,0],[RO,0,1]],S,23,0,6);ringP(mb,[[RO,0,0],[RO,-.14,.2]],S,23,4,6);ringP(mb,[[RO,-.14,1],[.42,-.14,0]],S,23,4,6);
 for(let k=0;k<8;k++){const a=k/8*6.283+.2,c=Math.cos(a),s=Math.sin(a);tube(mb,[{p:[c*.4,-.2,s*.4],r:.05},{p:[c*1.9,-.18,s*1.9],r:.04}],4,23,1);tube(mb,[{p:[c*1.5,-.2,s*1.5],r:.04},{p:[c*.42,-1.5,s*.42],r:.04}],4,23,1)}
 // the rail runs round the far side only: the walk passes on the near side (x<0)
 const A0=-2.05,A1=2.05,NP=9;for(let i=0;i<=NP;i++){const a=mix(A0,A1,i/NP);boxM(mb,[Math.cos(a)*1.93,.52,Math.sin(a)*1.93],[.03,.56,.03],23,4)}
 for(const yy of[1.06,.56,.08]){const pts=[];for(let i=0;i<=18;i++){const a=mix(A0,A1,i/18);pts.push({p:[Math.cos(a)*1.93,yy,Math.sin(a)*1.93],r:yy>1?.03:.014})}tube(mb,pts,4,yy>1?23:25,1)}
 for(let i=0;i<40;i++){const a=mix(A0,A1,(i+.5)/40);boxM(mb,[Math.cos(a)*1.93,.56,Math.sin(a)*1.93],[.005,.5,.005],23,4)}
 for(const sz of[-1,1])for(const dx of[-.93,.93]){const pts=[];for(let i=0;i<=6;i++){const u=i/6;pts.push({p:[mix(-.3,-1.75+dx,u),mix(5.2,1.08,u)-1.1*Math.sin(u*3.1416)*.6,sz*6.5*u],r:.012})}tube(mb,pts,3,25,1)}
 boxM(mb,[0,5.2,0],[.5,.05,.5],23,4);return mb.build()}
function ftwlantMesh(){const mb=new MB(),AX=1.25,Y0=-2.5,HH=1.15,RM=.42,P=(t,a)=>{const r=RM*Math.pow(Math.sin(3.1416*Math.pow(mix(.06,.97,t),.8)),.85);return[AX+Math.cos(a)*r,Y0+HH*t,Math.sin(a)*r]};
 tube(mb,[{p:[.2,0,0],r:.03},{p:[AX+.1,.06,0],r:.022}],4,23,1);tube(mb,[{p:[AX,.05,0],r:.006},{p:[AX,Y0+HH,0],r:.006}],3,25,1);
 for(let k=0;k<11;k++)for(const sg of[-1,1]){const pts=[];for(let i=0;i<=9;i++){const t=i/9;pts.push({p:P(t,k/11*6.283+sg*t*3.6),r:.011})}ftube(mb,pts,3,0,1)}
 for(const t of[.03,.5,.97]){const pts=[];for(let i=0;i<=12;i++)pts.push({p:P(t,i/12*6.283),r:.012});ftube(mb,pts,3,0,1)}
 bulbM(mb,[AX,Y0+HH*.48,0],.15,29,0,0);return mb.build()}
function ftunMesh(kind){const R=rng(kind*53+9),mb=new MB(),RR=2.05,CY=.55,A0=-.24,A1=3.14159+.24,P=(a,z,r)=>[Math.cos(a)*(r||RR),CY+Math.sin(a)*(r||RR),z];
 if(kind===0){for(let k=0;k<4;k++){const z=.25+k*.5,pts=[];for(let i=0;i<=26;i++)pts.push({p:P(mix(A0,A1,i/26),z),r:.032});ftube(mb,pts,5,(k/4)*.99,1);for(const a of[A0,A1])boxM(mb,[Math.cos(a)*RR,.03,z],[.07,.05,.07],23,4)}}
 else if(kind===1){for(let k=0;k<2;k++){const z=.5+k,pts=[];for(let i=0;i<=20;i++)pts.push({p:P(mix(A0,A1,i/20),z,RR+.02),r:.008});tube(mb,pts,3,25,1);for(let i=0;i<34;i++)bulbM(mb,P(mix(A0,A1,(i+.5)/34),z),.034,29,(i%3===0?2:0)+(k?.495:0),R())}}
 else if(kind===3){for(let k=0;k<4;k++){const z=.25+k*.5;for(const sd of[-1,1]){const F=[sd*1.75,.05,z],T=[-sd*.25,3.9,z],at=t=>[F[0]+(T[0]-F[0])*t+sd*.05,F[1]+(T[1]-F[1])*t,z+.03];tube(mb,[{p:F,r:.02},{p:T,r:.02}],3,25,1);for(let j=0;j<3;j++){const a=.06+j*.31;ftube(mb,[{p:at(a),r:.03},{p:at(a+.125),r:.03},{p:at(a+.25),r:.03}],5,((k*3+j)%4)/4*.99,1)}}}}   // an A-frame of poles that cross at the top, each carrying lengths of light tube
 else{for(let k=0;k<2;k++){const z=k,pts=[];for(let i=0;i<=20;i++)pts.push({p:P(mix(A0,A1,i/20),z,RR+.03),r:.012});tube(mb,pts,3,25,1)}for(let i=0;i<5;i++){const a=mix(A0,A1,i/4);tube(mb,[{p:P(a,0,RR+.03),r:.008},{p:P(a,2,RR+.03),r:.008}],3,25,1)}
  for(let k=0;k<10;k++)for(let i=0;i<30;i++){const t=(i+R()*.7)/30,z=(k+R()*.8)*.2,a=mix(A0,A1,t);bulbM(mb,P(a,z),.017,29,(R()<.3?2:0)+Math.floor(((t*2+z*.25)%1)*6)/6*.99,R())}}
 return mb.build()}
// things people leave about a village: 0 a length of post-and-rail fence (2 m), 1 a barrel, 2 a stack of firewood, 3 a stone well under a small roof
function vpropMesh(k){const mb=new MB(),B=(c,h,q)=>boxM(mb,c,h,23,q);
 if(k===0){B([0,.5,0],[.055,.58,.055],4);B([0,.78,1],[.028,.045,1.03],0);B([0,.44,1],[.028,.045,1.03],0)}
 else if(k===1){ringP(mb,[[.25,0,0],[.31,.22,.3],[.33,.42,.5],[.31,.62,.7],[.25,.84,1]],10,23,0,3);ringP(mb,[[.26,.82,0],[.005,.8,1]],10,23,0,1);for(const y of[.14,.7])ringP(mb,[[.3+(y<.4?.0:.0),y-.03,0],[.31,y+.03,1]],10,23,4,1)}
 else if(k===2){for(const z of[-1.05,1.05])B([0,.55,z],[.06,.6,.06],4);for(let r=0;r<4;r++)for(let q=0;q<5;q++)B([(r%2)*.04,.14+r*.25,-.8+q*.4+(r%2)*.05],[.42,.11,.17],4)}
 else if(k===3){   // an old stone well: weathered posts, a crossbeam, a winch, a bucket on its rope and another on the ground
  ringP(mb,[[.78,-.25,0],[.78,.75,1],[.6,.75,1.2],[.6,.1,1.8]],12,23,1,4);for(const z of[-.88,.88]){B([0,1.15,z],[.075,1.42,.075],4);B([0,2.25,z*.8],[.04,.04,.2],4)}B([0,2.55,0],[.09,.08,1.15],4);B([0,1.85,0],[.055,.055,.92],0);B([0,1.85,1.02],[.03,.15,.03],4);B([.1,1.72,1.02],[.1,.03,.03],4);
  B([0,1.4,.1],[.012,.42,.012],4);ringP(mb,[[.11,.78,0],[.15,1.02,1]],8,23,0,1,0,.1);ringP(mb,[[.12,0,0],[.16,.27,1]],8,23,0,1,1,.45);for(const q of[[.72,.74,.2],[-.5,.76,-.5],[.1,.74,-.74],[-.7,.3,.5]])blobM(mb,[q[0],q[1],q[2]],[.2,.08,.2],22,3,6)}
 else{   // a fire pit for a sitting area: a ring of stones round crossed logs
  for(let i=0;i<9;i++){const a=i/9*6.283;blobM(mb,[Math.cos(a)*.6,.07,Math.sin(a)*.6],[.17+(i%3)*.02,.13,.15],23,5,6)}for(let i=0;i<4;i++){const a=i*.8+.3;boxM(mb,[Math.cos(a)*.05,.12+i*.05,Math.sin(a)*.05],[.34*Math.abs(Math.cos(a))+.05,.05,.34*Math.abs(Math.sin(a))+.05],23,4)}bulbM(mb,[0,.16,0],.13,26,2,0)}
 return mb.build()}
function fpergMesh(){const R=rng(77),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);const strand=(x,y,z,n)=>{for(let i=0;i<n;i++){const a=R()*6.28;gleaf(mb,R,[x+Math.cos(a)*.03,y-i*.085-R()*.03,z+Math.sin(a)*.03],[Math.cos(a),-.7,Math.sin(a)],.06+R()*.06,i%2)}};
 for(const s of[-1,1]){B([s*1.3,1.2,0],[.06,1.35,.06],4);B([s*1.3,2.5,1.5],[.04,.045,1.5],0);B([s*1.12,2.3,0],[.14,.03,.04],0);
  for(let i=0;i<46;i++){const t=i/46,a=t*6.28*6+s;bulbM(mb,[s*1.3+Math.cos(a)*.1,.2+t*2.3,Math.sin(a)*.1],.02,29,2+((i*.618)%1)*.99,0)}
  for(let i=0;i<22;i++){const t=(i+.5)/22;bulbM(mb,[s*1.3,2.42-.12*Math.sin(t*3.14159),t*3],.02,29,2+((i*.37)%1)*.99,0)}
  for(let k=0;k<44;k++){const t=R(),a=t*9+rr(-.5,.5)+s,y=.05+t*2.4;gleaf(mb,R,[s*1.3+Math.cos(a)*.09,y,Math.sin(a)*.09],[Math.cos(a),.3,Math.sin(a)],rr(.08,.14),0)}
  for(let k=0;k<26;k++){const a=rr(0,6.28),y=rr(0,.45)*rr(.3,1);gleaf(mb,R,[s*1.3+Math.cos(a)*.08,y,Math.sin(a)*.08],[Math.cos(a),.6,Math.sin(a)],rr(.03,.055),1)}}
 B([0,2.58,0],[1.55,.05,.07],0);B([0,2.58,.5],[1.5,.035,.04],0);for(const s of[-1,1])B([s*1.3,1.2,2.94],[.06,1.35,.06],4);B([0,2.58,2.94],[1.55,.05,.07],0);for(const z of[0,2.94]){for(let i=0;i<26;i++){const t=(i+.5)/26;bulbM(mb,[-1.3+t*2.6,2.5-.1*Math.sin(t*3.14159),z+((i*.37)%1-.5)*.06],.02,29,2+((i*.618)%1)*.99,0)}for(let k=0;k<46;k++){const t=R(),a=R()*6.28;gleaf(mb,R,[-1.4+t*2.8,2.6-R()*R()*.45,z+Math.sin(a)*.07],[Math.cos(a)*.5,-.5,Math.sin(a)],rr(.08,.14),k%2)}}
 for(const s of[-1,1]){for(let k=0;k<30;k++){const t=R(),a=R()*6.28;gleaf(mb,R,[s*1.3+Math.cos(a)*.05,2.52-R()*R()*.35,t*3],[Math.cos(a),-.5,Math.sin(a)*.5],rr(.07,.12),k%2)}for(let k=0;k<9;k++)strand(s*(1.3+rr(-.04,.04)),2.46,rr(.1,2.9),3+Math.floor(R()*7))}
 for(const z of[0,2.94])for(let k=0;k<8;k++){const x=rr(-1.25,1.25);strand(x,2.52,z+rr(-.05,.05),2+Math.floor(R()*(Math.abs(x)>.8?7:3)))}return mb.build()}
// a bare tree dressed in tubes of light: 0 lines that climb the trunk and run out along every branch, 1 and 2 a fan of lines from the head of the trunk
function fntreeMesh(kind){const R=rng(kind*131+23),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),H=kind?3.1:5.6,tr=y=>.3-.14*sat(y/H),nb=kind?8:7,tp=[];
 for(let i=0;i<=8;i++){const y=-.4+(H+.4)*i/8;tp.push({p:[Math.sin(y*.8+kind)*.06,y,Math.cos(y*.6+kind)*.05],r:tr(y)})}tube(mb,tp,7,0,.5);
 for(let b=0;b<nb;b++){const a=b/nb*6.28+rr(-.25,.25),h0=kind?H-rr(.1,.5):1.9+(b/nb)*3.3+rr(-.2,.2),L=kind?rr(2.3,3.4):rr(2.6,4.6),rise=kind?rr(2.2,3.6):rr(.8,2.6),wob=rr(0,6.28),pts=[],ns=9;
  for(let i=0;i<=ns;i++){const t=i/ns,r=L*(kind?Math.pow(t,1.25):t),aa=a+.22*Math.sin(t*4+wob)*t;pts.push([Math.cos(aa)*r,h0+rise*(kind?t:t*t*.7+t*.3)+.12*Math.sin(t*7+wob),Math.sin(aa)*r])}
  tube(mb,pts.map((p,i)=>({p,r:.1*(1-i/ns*.75)+.012})),5,0,1);
  const lp=[];if(!kind){const r0=tr(0)+.03;for(let i=0;i<=5;i++){const y=.03+(h0-.2)*i/5,rq=tr(y)+.03,aq=a+(1-i/5)*.9*(b%2?1:-1);lp.push({p:[Math.cos(aq)*rq,y,Math.sin(aq)*rq],r:.042})}}
  else lp.push({p:[Math.cos(a)*(tr(h0)+.03),h0-.5,Math.sin(a)*(tr(h0)+.03)],r:.05});
  for(let i=1;i<=ns;i++){const q=pts[i],rd=.1*(1-i/ns*.75)+.03;lp.push({p:[q[0],q[1]+rd,q[2]],r:kind?.05:.042})}ftube(mb,lp,5,(b/nb)*.99,1);
  if(!kind&&R()<.55){const i0=4+Math.floor(R()*3),o=pts[i0],a2=a+rr(.5,1)*(R()<.5?-1:1),l2=rr(.9,1.8),fp=[],fl=[];for(let i=0;i<=5;i++){const t=i/5,p=[o[0]+Math.cos(a2)*l2*t,o[1]+l2*(kind?1:.6)*t,o[2]+Math.sin(a2)*l2*t];fp.push({p,r:.045*(1-t*.7)+.01});fl.push({p:[p[0],p[1]+.045*(1-t*.7)+.03,p[2]],r:.036})}tube(mb,fp,4,0,1);ftube(mb,fl,5,(b/nb)*.99,1)}}
 return mb.build()}
// art for the pond: a half ring of light that its mirror completes, a glowing ball afloat, a lotus of light
function fringMesh(){const mb=new MB(),pts=[];for(let i=0;i<=28;i++){const a=i/28*3.4-.13;pts.push({p:[Math.cos(a)*1.6,Math.sin(a)*1.6,0],r:.05})}ftube(mb,pts,6,0,1);return mb.build()}
function forbMesh(){const mb=new MB(),pr=[];for(let j=0;j<=8;j++){const ph=j/8*3.14159;pr.push([Math.sin(ph)*.5,.42-Math.cos(ph)*.5,j/8])}const b0=mb.v.length;lathe(mb,pr,16,29,6,()=>1);for(let k=b0;k<mb.v.length;k+=12)mb.v[k+9]=0;return mb.build()}
function flotusMesh(){const mb=new MB();for(let L=0;L<3;L++){const n=[9,7,5][L],tilt=[1.15,.7,.3][L],len=[1.25,1.05,.8][L];for(let k=0;k<n;k++){const a=k/n*6.28318+L*.35,ct=Math.cos(tilt),st=Math.sin(tilt),pts=[];
   for(let i=0;i<=16;i++){const t=i/16,u=Math.sin(t*3.14159),w=(t<.5?1:-1)*.3*len*Math.pow(Math.sin(t*6.28318)*(t<.5?1:-1),.8),d=.12+len*u*st,y=.05+len*u*ct+.25*u*u*st;pts.push({p:[Math.cos(a)*d-Math.sin(a)*w,y,Math.sin(a)*d+Math.cos(a)*w],r:.022})}ftube(mb,pts,4,L*.33,1)}}
 const c=[];for(let i=0;i<=12;i++){const a=i/12*6.28318;c.push({p:[Math.cos(a)*.14,.3,Math.sin(a)*.14],r:.03})}ftube(mb,c,4,.9,1);return mb.build()}
// more pictures drawn in light: a moon with a star, a spiral, a mushroom, a heart
function fpic2Mesh(kind){const mb=new MB(),C=1.35,line=(f,n,e1,r)=>{const pts=[];for(let i=0;i<=n;i++){const q=f(i/n);pts.push({p:[q[0],C+q[1],0],r:r||.022})}ftube(mb,pts,5,e1,1)};
 for(const sx of[-.45,.45])boxM(mb,[sx,.45,-.04],[.015,.45,.015],23,4);
 if(kind===0){line(t=>{const a=.9+t*4.5;return[Math.cos(a)*.6-.1,Math.sin(a)*.6+.05]},40,0);line(t=>{const a=1.25+t*3.8;return[Math.cos(a)*.47+.1,Math.sin(a)*.5+.05]},32,0);
  line(t=>{const k=Math.min(9.999,t*10),i=Math.floor(k),f=k-i,P=j=>{const a=j*.6283+1.5708,r=j%2?.07:.18;return[Math.cos(a)*r+.42,Math.sin(a)*r+.4]},A=P(i),B=P(i+1);return[A[0]+(B[0]-A[0])*f,A[1]+(B[1]-A[1])*f]},40,.5,.016)}
 else if(kind===1){line(t=>{const a=t*6.28318*3.5,r=.05+t*.62;return[Math.cos(a)*r,Math.sin(a)*r+.05]},110,0);line(t=>{const a=t*6.28318*3.5+3.14159,r=.05+t*.62;return[Math.cos(a)*r,Math.sin(a)*r+.05]},110,.5)}
 else if(kind===2){line(t=>{const a=t*3.14159;return[Math.cos(a)*.62,Math.sin(a)*.5+.1]},30,0);line(t=>[-.62+t*1.24,.1+.05*Math.sin(t*3.14159*4)],24,0);line(t=>[-.12-.04*Math.sin(t*3),.1-t*.75],10,.4);line(t=>[.12+.04*Math.sin(t*3),.1-t*.75],10,.4);line(t=>[-.16+t*.32,-.65],4,.4);
  for(const q of[[-.3,.32,.07],[.05,.42,.09],[.33,.28,.06]])line(t=>{const a=t*6.28318;return[q[0]+Math.cos(a)*q[2],q[1]+Math.sin(a)*q[2]]},12,.75,.016)}
 else{line(t=>{const a=t*6.28318,s=Math.sin(a);return[.6*s*s*s,.045*(13*Math.cos(a)-5*Math.cos(2*a)-2*Math.cos(3*a)-Math.cos(4*a))+.1]},70,0);line(t=>{const a=t*6.28318,s=Math.sin(a);return[.36*s*s*s,.027*(13*Math.cos(a)-5*Math.cos(2*a)-2*Math.cos(3*a)-Math.cos(4*a))+.1]},50,.4,.016)}
 return mb.build()}
// a bird drawn in light, to mount on a trunk
function fbirdMesh(){const mb=new MB(),line=(f,n,e1,r)=>{const pts=[];for(let i=0;i<=n;i++){const q=f(i/n);pts.push({p:[q[0],q[1],0],r:r||.02})}ftube(mb,pts,5,e1,1)};
 line(t=>{const a=t*6.28318;return[Math.cos(a)*.34*(1+.25*Math.cos(a)),Math.sin(a)*.2-.05*Math.cos(a)]},36,0);line(t=>{const a=t*6.28318;return[.4+Math.cos(a)*.12,.22+Math.sin(a)*.12]},16,0);
 line(t=>[.5+t*.16,.24-t*.05],2,.3,.016);line(t=>[.66-t*.16,.19+t*.01],2,.3,.016);line(t=>[-.12+t*.3-.1*Math.sin(t*3.14159),.02+.3*Math.sin(t*3.14159)],14,.6);line(t=>[-.05+t*.2-.1*Math.sin(t*3.14159),.0+.18*Math.sin(t*3.14159)],10,.6,.015);
 for(const k of[-1,0,1])line(t=>[-.36-t*.42,-.02+k*.09*t-.05*t],4,.8,.016);for(const s of[-.04,.08])line(t=>[s+.02*t,-.2-t*.16],2,.3,.012);
 boxM(mb,[0,-.38,.0],[.3,.018,.018],23,0);boxM(mb,[0,-.38,-.5],[.02,.02,.5],23,4);return mb.build()}
// a flower of light thrown on the ground
function fprojMesh(){const mb=new MB(),line=(f,n,e1,r)=>{const pts=[];for(let i=0;i<=n;i++){const q=f(i/n);pts.push({p:[q[0],.004,q[1]],r:(r||.02)*.55})}ftube(mb,pts,3,e1,1)};
 line(t=>{const a=t*6.28318,r=.3+.62*Math.abs(Math.cos(a*3));return[Math.cos(a)*r,Math.sin(a)*r]},120,0);line(t=>{const a=t*6.28318+.5236,r=.2+.36*Math.abs(Math.cos(a*3));return[Math.cos(a)*r,Math.sin(a)*r]},90,.33);
 line(t=>{const a=t*6.28318;return[Math.cos(a)*.13,Math.sin(a)*.13]},16,.66);line(t=>{const a=t*6.28318;return[Math.cos(a)*1.05,Math.sin(a)*1.05]},48,.66,.012);
 for(let k=0;k<12;k++){const a=k/12*6.28318+.26;line(t=>[Math.cos(a)*(1.12+t*.14),Math.sin(a)*(1.12+t*.14)],1,.5,.014)}return mb.build()}
// beams of light that stand up into the sky
function fbeamMesh(){const R=rng(97),mb=new MB();for(let k=0;k<5;k++){const a=k/5*6.28+R(),pt=1.05+R()*.4,L=85,d=[Math.cos(a)*Math.cos(pt),Math.sin(pt),Math.sin(a)*Math.cos(pt)];ftube(mb,[{p:[0,.3,0],r:.03},{p:[d[0]*L*.5,d[1]*L*.5,d[2]*L*.5],r:.07},{p:[d[0]*L,d[1]*L,d[2]*L],r:.11}],4,(k/5)*.99,1)}boxM(mb,[0,.15,0],[.25,.15,.25],23,4);return mb.build()}
// a timber pavilion with eight posts, open towards +x, strung with bulbs
function fpavMesh(){const mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k),se=(b0,e)=>{for(let k=b0;k<mb.v.length;k+=12)mb.v[k+9]=e};let b0=mb.v.length;
 lathe(mb,[[0,.32,0],[2.9,.32,.5],[2.9,.2,.6],[2.7,-.7,1]],8,23,6,()=>1);se(b0,0);b0=mb.v.length;lathe(mb,[[3.25,2.72,0],[3.2,2.8,.1],[1.3,3.75,.6],[.25,4.25,.9],[0,4.6,1]],8,23,8,()=>1);se(b0,2);b0=mb.v.length;lathe(mb,[[3.2,2.7,0],[0,2.95,1]],8,23,8,()=>1);se(b0,0);
 const P=k=>{const a=(k+.5)/8*6.28318;return[Math.cos(a)*2.65,Math.sin(a)*2.65]};
 for(let k=0;k<8;k++){const p=P(k),q=P(k+1);B([p[0],1.5,p[1]],[.075,1.25,.075],4);if(k!==7){for(const y of[.75,1.2])tube(mb,[{p:[p[0],y,p[1]],r:.035},{p:[q[0],y,q[1]],r:.035}],4,23,1)}
  for(let i=0;i<9;i++){const t=(i+.5)/9,e=1.17;bulbM(mb,[(p[0]+(q[0]-p[0])*t)*e,2.66-.22*Math.sin(t*3.14159),(p[1]+(q[1]-p[1])*t)*e],.045,29,((k*9+i)*.618%1)*.99,0)}
  for(let i=0;i<7;i++){const t=(i+.5)/7;bulbM(mb,[p[0]*(1-t)*.95,2.6-.35*Math.sin(t*3.14159)+.1*t,p[1]*(1-t)*.95],.035,29,((k*7+i)*.37%1)*.99,0)}}
 flant(mb,0,2.55,0,.4,0,.35);B([3.3,.1,0],[.4,.1,.7],0);return mb.build()}
// 2 m of handrail for a boardwalk, with a curtain of small lights hanging from it
function frailMesh(){const R=rng(41),mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);B([0,.5,0],[.035,.52,.035],4);B([0,1,1],[.03,.03,1],0);B([0,.55,1],[.018,.02,1],0);
 for(let i=0;i<17;i++){const z=.06+i/17*1.9,n=3+Math.floor(R()*4),ph=R();for(let k=0;k<n;k++)bulbM(mb,[(R()-.5)*.02,.93-k*.13-R()*.03,z],.017,29,2+((ph+k*.31)%1)*.99,0)}return mb.build()}
// 2 m of covered bridge: posts, rails and a pitched timber roof, a lantern under the ridge
function fcoverMesh(){const R=rng(53),rr=(a,b)=>a+(b-a)*R(),mb=new MB(),B=(c,h,k)=>boxM(mb,c,h,23,k);const strand=(x,y,z,n)=>{for(let i=0;i<n;i++){const a=R()*6.28;gleaf(mb,R,[x+Math.cos(a)*.03,y-i*.085-R()*.03,z+Math.sin(a)*.03],[Math.cos(a),-.7,Math.sin(a)],.06+R()*.06,i%2)}};for(const s of[-1,1]){B([s*.78,1.05,0],[.05,1.15,.05],4);B([s*.78,2.2,1],[.045,.05,1],0);B([s*.78,.85,1],[.025,.035,1],0);B([s*.78,.45,1],[.02,.025,1],0);
  quadP(mb,[s*1.05,2.12,0],[s*1.05,2.12,2],[0,2.9,2],[0,2.9,0],23,2,2,1.3,[s*.6,1,0]);quadP(mb,[s*1.05,2.1,0],[s*1.05,2.1,2],[0,2.88,2],[0,2.88,0],23,0,2,1.3,[-s*.6,-1,0])}
 B([0,2.2,0],[.8,.04,.04],0);B([0,2.88,1],[.04,.04,1],0);for(const s of[-1,1]){for(let k=0;k<8;k++)strand(s*1.05,2.12,rr(.05,1.95),3+Math.floor(R()*8));for(let k=0;k<40;k++){const t=R(),u=R()*R(),a=R()*6.28;gleaf(mb,R,[s*(1.05-u*.9),2.15+u*.67,t*2],[Math.cos(a)*.6,.7,Math.sin(a)*.6],rr(.07,.13),k%2)}for(let k=0;k<26;k++){const t=R(),a=t*8+s;gleaf(mb,R,[s*.78+Math.cos(a)*.08,.1+t*2,Math.sin(a)*.08],[Math.cos(a),.3,Math.sin(a)],rr(.07,.12),0)}}
 for(let k=0;k<5;k++)strand(rr(-.7,.7),2.16,rr(-.03,.03),2+Math.floor(R()*3));return mb.build()}
