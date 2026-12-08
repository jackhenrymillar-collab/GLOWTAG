// ---------------------------------------------------------------- the land: one height function, water bodies per stretch
const WP={pud:0,wbig:.5,theme:.7,hills:.45,mounds:.6,wind:.5,wfreq:.6,wmix:.5,tmush:.5,clog:.5,treeD:1,place:0,plen:.4,lm:.5};
let SEG=56;
const path=z=>(Math.sin(z*.045)*3.2+Math.sin(z*.019+1.3)*5.5+Math.sin(z*.083+2.1)*1.5)*WP.wind*1.4+fwig(z);
// the light festival: its path winds more and rolls over low hills
const fwig=z=>{const f=placeW(z,14),b=placeW(z,15),v=placeW(z,7);return(v>0?v*((Math.sin(z*.15+.9)*2.1+Math.sin(z*.33+.2)*.8)*.6+9*Math.sin(3.14159265*z/SEG)):0)+(f>0?f*((Math.sin(z*.17+.6)*2.3+Math.sin(z*.31)*.9)*.55+13*Math.sin(3.14159265*z/SEG)+fisT(z)):0)+(b>0?b*(Math.sin(z*.12+1.1)*3.6+Math.sin(z*.27+.4)*1.4):0)},fweave=z=>{const f=placeW(z,14);return f>0?f*13*Math.sin(3.14159265*z/SEG):0},fhill=z=>{const f=placeW(z,14);return f>0?f*(Math.sin(z*.047+1.3)*2.4+Math.sin(z*.085+2)*1.3+Math.sin(z*.21+.5)*.45):0};
// festival hills beside the path: mounds and high ground rise a few metres off the way, never on the pond's side, so the path runs in gullies and round hills
const fmound=(x,z)=>{const f=placeW(z,14);if(f<=0)return 0;const s=Math.floor(z/SEG),sL=flakeSeg(s)?s:flakeSeg(s-1)?s-1:-1,sdF=sL>=0?(ih(sL+7000,3,1701)<.5?1:-1):s%2?-1:1,X=x-path(z),zl=z-s*SEG,im=fimmSeg(s),cross=sL<0&&(ih(s,38,77)<.45||fcpSeg(s)||fdrSeg(s)),one=cross?(fisSeg(s)?sstep(50,60,Math.abs(X)):sstep(26,36,Math.abs(X))):Math.max(sstep(4,14,X*sdF),sstep(36,46,-X*sdF)),dA=fdrA(s),dB=fdrSeg(s),fI=fisAt(s),a=fI>=0?mix(sstep(4,14,Math.abs(X)),sstep(92,102,Math.abs(X)),sstep(2,8,fI===s?zl:SEG-zl)):dA||dB?mix(sstep(4,14,Math.abs(X)),sstep(36,48,Math.abs(X)),sstep(2,8,dA?zl:SEG-zl)):mix(sstep(4,14,Math.abs(X)),one,sstep(2,8,Math.min(zl,SEG-zl))),n0=vnoise(x*.04,z*.04,61),n=im?.42+.58*n0:n0;return f*(im?sstep(3.4,11,Math.abs(X)):a)*n*Math.sqrt(n)*10*.95};
// the village: its way swings round its ponds and rolls over low hills; hills and gullies lie a few metres off the way, so some houses stand high and others sit down in a hollow
const vweave=z=>{const f=placeW(z,7);return f>0?f*9*Math.sin(3.14159265*z/SEG):0},vhill=z=>{const f=placeW(z,7);return f>0?f*(Math.sin(z*.052+.4)*2.1+Math.sin(z*.097+1.7)*1.1+Math.sin(z*.19+.8)*.4):0},vmound=(x,z)=>{const f=placeW(z,7);if(f<=0)return 0;return f*sstep(4.5,15,Math.abs(x-path(z)))*(vnoise(x*.045,z*.045,71)-.4)*9};
// places that shape their own ground (village, gardens, light festival) keep to their own hills: the Hills and Mounds faders do not act there
const ownW=z=>{const L=placeLen(),f=z/L,i=Math.floor(f),u=(f-i)*L,B=11,o=q=>{const p=placeId(q);return p===7||p===13||p===14?1:0},c=o(i);if(u<B)return mix(o(i-1),c,sstep(-B,B,u));if(u>L-B)return mix(c,o(i+1),sstep(-B,B,u-L));return c},hillsAt=z=>{const o=ownW(z);return o>0?mix(WP.hills,.45,o):WP.hills},moundsAt=z=>{const o=ownW(z);return o>0?mix(WP.mounds,.5,o):WP.mounds};
// the leafy trail: how far into it z is (0 outside, 1 well inside), and the banks that roll gently up from both sides of its path
const flfW=z=>{const s=Math.floor(z/SEG);if(!fleafSeg(s))return 0;const zl=z-s*SEG;return sstep(0,6,zl)*(1-sstep(SEG-6,SEG,zl))},fbank=(x,z)=>{const w=flfW(z);return w>0?w*1.25*sstep(.9,4.8,Math.abs(x-path(z))):0};
const baseH=(x,z)=>((vnoise(x*.035,z*.035,1)-.5)*4.2+(vnoise(x*.09,z*.09,2)-.5)*1.4+(vnoise(z*.0065,.5,3)-.5)*5.5)*hillsAt(z)*1.6-gdip(x,z)+fhill(z)-3.6*ftwW(z)+fmound(x,z)*(1-.7*ftwW(z))+fbank(x,z)+vhill(z)+vmound(x,z);
// the gardens step down in terraces of 10 m: a flat, then a flight of four steps on the path and a timber wall beside it; the land rises again as they end
const GTL=8,GSR=.45,GSH=.18;const gsteps=(i,k)=>4+Math.floor(ih(i*64+k,3,1305)*7);   // each terrace ends in a flight of 4 to 10 steps
function gardT(z){const L=placeLen(),i=Math.floor(z/L);if(i<1||placeId(i)!==13)return null;const zl=z-i*L,k=Math.floor(zl/GTL),kmax=Math.floor(.8*L/GTL),n=gsteps(i,k);return{i,k,u:zl-k*GTL,z0:i*L+k*GTL,key:i*64+k,kmax,e:zl/L,n,fl:k<kmax?GTL-n*GSR:GTL,T:Math.ceil(n/4)}}
let gcumC=new Map(),gcum=[0];function gcumT(i){let c=gcumC.get(i);if(c)return c;const kmax=Math.floor(.8*placeLen()/GTL);c=[0];for(let k=0;k<kmax;k++)c.push(c[k]+gsteps(i,k)*GSH);gcumC.set(i,c);return c}
function gdrop(i){while(gcum.length<=i){const n=gcum.length,c=n-1>=1&&placeId(n-1)===13?gcumT(n-1):null;gcum.push(gcum[n-1]+(c?c[c.length-1]:0))}return gcum[Math.max(0,i)]}
const gtierU=(t,j)=>t.fl+(j+.5)/t.T*t.n*GSR;   // where the j-th retaining wall of a flight stands
function gdip(x,z){const base=gdrop(Math.floor(z/placeLen())),t=gardT(z);if(!t)return base;const c=gcumT(t.i);if(t.k>=t.kmax)return base+c[t.kmax];const onp=1-sstep(1.3,1.8,Math.abs(x-path(z))),fp=sat((t.u-t.fl)/(t.n*GSR));let ft=0;for(let j=0;j<t.T;j++){const uj=gtierU(t,j);ft+=sstep(uj-.15,uj+.15,t.u)}return base+c[t.k]+t.n*GSH*mix(ft/t.T,fp,onp)}
// each terrace is one kind of garden, never the same twice running, with its own beds: {off from the path, z, half sizes, planting style, edging, squared-off}
const gkind=t=>ih(t.key,2,1301)<.22?3:(Math.floor(ih(t.i,7,1301)*8)+t.k*3+(ih(t.key,1,1301)<.3?1:0))%8;let gbCache=new Map();
function gbeds(t){let b=gbCache.get(t.key);if(b)return b;b=[];const r=n=>ih(t.key,n,1310),gk=gkind(t),fs=t.fl/7,add=(off,u,rx,rz0,st,ed,sq)=>{const rz=rz0*Math.max(.6,fs);b.push({off,z:t.z0+u*fs,rx,rz,st,ed,sq,id:b.length,hue:r(40+b.length)})};
 if(gk===0){for(const sd of[-1,1]){const rx=1+r(sd+2)*.7;add(sd*(1.65+rx),3.5,rx,3.1,0,r(sd+5)<.5?0:1,1);add(sd*(7+r(sd+8)*2.5),2+r(sd+11)*3,1.3+r(sd+14)*.7,1.3+r(sd+17)*.6,r(sd+20)<.5?3:2,0,0)}}
 else if(gk===1){const sd=r(1)<.5?-1:1;add(sd*(8.5+r(2)*2),3.5,1.8,1.6,1,1,0);add(-sd*(9+r(3)*2),3.5,1.5,1.5,Math.floor(r(4)*4),0,0)}
 else if(gk===2){for(const sd of[-1,1]){add(sd*5.4,3.5,1.6,1.6,1,1,0);add(sd*(9.6+r(sd+2)),3.5,1.4,1.7,Math.floor(r(sd+5)*4),Math.floor(r(sd+8)*2),0)}}
 else if(gk===3){for(const sd of[-1,1]){add(sd*2.6,3.5,.75,3.2,1,0,1);add(sd*(6.5+r(sd+2)*2.5),3.5,1.5,1.7,Math.floor(r(sd+5)*4),Math.floor(r(sd+8)*2),0)}}
 else if(gk===4){const sd=r(1)<.5?-1:1;add(sd*(7+r(2)*2),3.5,1.9,1.9,2,0,0);add(-sd*(5+r(3)*2),2+r(4)*3,1.6,1.3,0,1,0)}
 else if(gk===5){for(let q=0;q<6;q++){const sd=q%2?1:-1;add(sd*(3.7+((q*5+Math.floor(r(6)*3))%3)*2.7+r(q+7)*.5),1.5+(q>>1)*2.1+r(q+13)*.5,1+r(q+19)*.8,.9+r(q+25)*.6,Math.floor(r(q+31)*4),Math.floor(r(q+37)*3),0)}}
 else if(gk===6){const sd=r(1)<.5?-1:1;add(sd*6.2,3.5,3.6,3,9,0,0);add(-sd*(4.6+r(2)),3.5,1.9,2.6,3,0,0)}
 else{for(const sd of[-1,1])add(sd*(6.3+r(sd+2)),3.5,3.6,3.2,4,2,1)}
 gbCache.set(t.key,b);return b}
// how much of a bed lies under a spot: [mulch, gravel]
let GB_m=0,GB_g=0;function gbedAt(x,z){GB_m=0;GB_g=0;const t=gardT(z);if(!t)return;const dp=Math.abs(x-path(z));if(t.k<t.kmax&&dp>1.75&&dp<13)GB_m=sstep(t.fl-.9,t.fl-.7,t.u)*(1-sstep(gtierU(t,t.T-1)-.3,gtierU(t,t.T-1)-.1,t.u));
 for(const b of gbeds(t)){const dx=(x-path(b.z)-b.off)/b.rx,dz=(z-b.z)/b.rz,e=b.sq?Math.sqrt(Math.sqrt(dx*dx*dx*dx+dz*dz*dz*dz)):Math.hypot(dx,dz),v=1-sstep(.92,1.06,e);if(b.st===9)GB_g=Math.max(GB_g,v);else GB_m=Math.max(GB_m,v)}}
let segCache=new Map();
// places: stretches of the walk that each have their own trees, floor, growth and air
const PLACES=[
 {n:'grove',th:[.5,1],ft:[1,1,1],bk:1,haze:1,tree:1,mush:1,fern:1,shrub:1,grass:1,flower:1,rock:1,log:1,ms:1,rs:1,tk:[.12,.08,.26,.34,.1,.04,.06],fog:1,mist:1,moon:1,moss:0},
 {n:'pine hollow',th:[.12,.3],ft:[.75,.9,1.25],bk:0.8,haze:1,tree:1.7,mush:.3,fern:.12,shrub:.08,grass:.15,flower:.08,rock:.6,log:1.3,ms:.55,rs:1,tk:[.04,0,.86,0,0,.1,0],fog:1.5,mist:1.3,moon:.55,moss:-.7},
 {n:'clearing',th:[.88,.35],ft:[1.15,1.05,.9],bk:0.35,haze:0.4,tree:.1,mush:.45,fern:.35,shrub:.45,grass:2.2,flower:3,rock:.5,log:.4,ms:.55,rs:.8,tk:[0,.1,.15,.35,.3,0,.1],fog:.4,mist:.4,moon:1.15,moss:.5},
 {n:'fern gully',th:[.38,.3],ft:[.75,1.15,.95],bk:1.8,haze:0.8,tree:.9,mush:.7,fern:3,shrub:1.6,grass:1.2,flower:.5,rock:.8,log:1,ms:.8,rs:1,tk:[.1,.7,0,.1,0,.05,.05],fog:1,mist:1.3,moon:.75,moss:.8},
 {n:'giant grove',th:[.68,.4],ft:[1.1,.85,1.25],bk:0.7,haze:0.42,tree:.28,mush:1.6,fern:.6,shrub:.3,grass:.8,flower:1,rock:.5,log:.5,ms:1.65,rs:1,tk:[.25,.1,.1,.35,.1,.05,.05],fog:.5,mist:.6,moon:.7,moss:.2},
 {n:'boulder field',th:[.02,.28],ft:[.9,.95,1.12],bk:1.4,haze:0.5,tree:.55,mush:.6,fern:.8,shrub:.6,grass:.9,flower:.6,rock:4,log:.8,ms:.8,rs:2.3,tk:[.4,0,.25,.1,.05,.1,.1],fog:.6,mist:.6,moon:1,moss:.5},
 {n:'swamp',th:[.3,.22],ft:[.68,1.1,.5],bk:0.15,haze:0.65,tree:.85,mush:.8,fern:1,shrub:.4,grass:1.9,flower:.3,rock:.3,log:3.2,ms:.7,rs:.8,tk:[.2,.15,0,.05,0,.4,.2],fog:1.4,mist:2.4,moon:.5,moss:.6},
 {n:'village',th:[.06,.3],ft:[1.2,1,.8],bk:.45,haze:.6,tree:.6,mush:.45,fern:.5,shrub:.7,grass:1,flower:1.8,rock:.3,log:.2,ms:.7,rs:.7,tk:[.1,0,.2,.45,.25,0,0],fog:.6,mist:.6,moon:.9,moss:.3},
 {n:'pools',th:[.42,.3],ft:[.85,1.15,.8],bk:.6,haze:.7,tree:1,mush:.8,fern:1.5,shrub:.9,grass:1.3,flower:.8,rock:.9,log:.8,ms:.9,rs:1,tk:[.12,.1,.2,.38,.12,.04,.04],fog:.8,mist:1.1,moon:.9,moss:.7},
 {n:'tree tunnel',th:[.2,.25],ft:[1.05,1.15,.7],bk:.3,haze:.8,tree:1.5,mush:.5,fern:1.6,shrub:1,grass:.9,flower:.4,rock:.3,log:.5,ms:.6,rs:.8,tk:[.05,0,0,.65,.3,0,0],fog:1.1,mist:.9,moon:.5,moss:.9},
 // the enchanted places: only met in the enchanted form (or when picked by name)
 {n:'ruins',th:[.55,.4],ft:[1,1.05,1.1],bk:.5,haze:.7,tree:.7,mush:1.1,fern:1.2,shrub:.8,grass:1.2,flower:1.4,rock:1.6,log:.4,ms:.9,rs:1,tk:[.2,.05,.1,.45,.1,0,.1],fog:.8,mist:.9,moon:1.1,moss:.9},
 {n:'root tunnels',th:[.78,.35],ft:[1.05,.9,1.2],bk:.6,haze:.8,tree:1.3,mush:1.3,fern:1.4,shrub:.6,grass:.8,flower:.8,rock:.4,log:.8,ms:.8,rs:.8,tk:[.45,.05,0,.2,0,0,.3],fog:1,mist:1,moon:.6,moss:.8},
 {n:'springs',th:[.48,.3],ft:[.8,1.15,1.15],bk:.4,haze:.7,tree:.5,mush:.5,fern:1.6,shrub:.8,grass:1.5,flower:1.6,rock:1.2,log:.4,ms:.8,rs:1,tk:[.1,.3,.05,.4,.15,0,0],fog:.7,mist:1.3,moon:1.1,moss:.8},
 // gardens: an open park of beds and lawns on a slow slope, the forest standing well back
 {n:'gardens',th:[.5,1],ft:[1.05,1.05,1],bk:.12,haze:.35,tree:1,mush:.0001,fern:1,shrub:1,grass:1.6,flower:1,rock:.2,log:.05,ms:.4,rs:.6,tk:[.1,0,.15,.5,.25,0,0],fog:.35,mist:.4,moon:1.25,moss:.4},
 // light festival: a forest park at night, dressed with lights by people: clear gravel paths, placed trees, a large still pond
 {n:'light festival',th:[.7,.5],ft:[.95,1,1.15],bk:.5,haze:.7,tree:1.1,mush:.0001,fern:.35,shrub:.25,grass:1,flower:.3,rock:.3,log:.1,ms:.4,rs:.7,tk:[.1,0,.35,.4,.15,0,0],fog:.9,mist:1.1,moon:.45,moss:.3},
 // boardwalk: one long lake of coves and headlands, the walk on boards along its shore between the forest and the water
 {n:'boardwalk',th:[.45,.35],ft:[.85,1.1,.95],bk:.6,haze:.6,tree:1.3,mush:.9,fern:1.5,shrub:1,grass:1.3,flower:.8,rock:.7,log:.8,ms:.9,rs:1,tk:[.15,.1,.25,.35,.1,.03,.02],fog:.8,mist:1.2,moon:1,moss:.7}];const NP=10,NPA=PLACES.length;
// the festival is set out in sections of 12 m, each one kind of display with its own pair of colours
const FHP=[[.62,.78],[.36,.47],[.9,.97],[.08,0],[.78,.36],[.6,.07],[.5,.85],[.12,.55]];
const fimmSeg=s=>festSeg(s)&&!flakeSeg(s)&&!flakeSeg(s-1)&&(s&1)===1&&!fisSeg(s-1)&&!ftwSeg(s-1)&&ih(s,5,1750)<.5,fimmK=k=>fimmSeg(Math.floor((k*12+6)/SEG)),fleafSeg=s=>festSeg(s)&&!flakeSeg(s)&&!flakeSeg(s-1)&&(s&1)===1&&!fisSeg(s-1)&&!ftwSeg(s-1)&&ih(s,5,1750)>=.5&&ih(s,5,1750)<.75,fleafK=k=>fleafSeg(Math.floor((k*12+6)/SEG)),FLH=[0,.333,.66,.15,0,.66],fpn=z=>{const s=Math.floor(z/SEG);if(!fleafSeg(s))return 1;const zl=z-s*SEG;return 1-.36*sstep(0,5,zl)*(1-sstep(SEG-5,SEG,zl))};   // the leafy trail's path is narrower

const fkind=k=>fleafK(k)?14:fimmK(k)?(k%2?13:0):(k*5+Math.floor(ih(Math.floor(k/28),1,1500)*14))%14;   // every fourteen sections in a row show all fourteen displays (11 the mist show, 12 the great lit tree, 13 the walk under hanging lights of two colours)
// runs of three sections share a theme when Place colours is up: one colour only, or two; the hanging lights walk is always two
const FH1=[.33,.6,0,.1,.78,.5,.9],FH2=[[0,.62],[.33,.85],[.1,.6]];
const fhue=(k,n)=>{if(fleafK(k))return FLH[Math.floor(ih(k,n,1821)*6)%6];if(fimmK(k)){const s=Math.floor((k*12+6)/SEG);return ih(s,6,1750)<.6?FH1[Math.floor(ih(s,7,1750)*7)%7]:FH2[Math.floor(ih(s,8,1750)*3)%3][n&1]}const g=Math.floor(k/3),h=ih(g,3,1505),m=fkind(k)===13?2:WP.theme>.25?(h<.3?1:h<.45?2:0):0;if(m===1)return FH1[Math.floor(ih(g,4,1505)*7)%7];if(m===2)return FH2[fkind(k)===13?0:Math.floor(ih(g,5,1505)*3)%3][n&1];return fhue0(k,n)},fhue0=(k,n)=>ih(k,n+10,1502)<WP.theme*1.3?FHP[Math.floor(ih(k,1,1501)*8)%8][n&1]:ih(k,n,1503);
// which cap kind a random number picks, by the amounts set for each kind (all zero = all alike)
function capK(u){if(WP.cap)return WP.cap-1;const w=WP.capw;let t=0;if(w)for(let k=0;k<8;k++)t+=w[k];if(!(t>0))return Math.min(7,Math.floor(u*8));let a=u*t;for(let k=0;k<8;k++){a-=w[k];if(a<0)return k}return 7}
let placeCache=new Map();const placeLen=()=>70+WP.plen*130;
function placeId(i){if(WP.place)return WP.place-1;if(i<=0)return WP.ench?10:0;let t=placeCache.get(i);if(t!==undefined)return t;let lo=i;while(lo>1&&!placeCache.has(lo-1))lo--;
 for(let k=lo;k<=i;k++){const p=k<=1?0:placeCache.get(k-1);if(WP.ench){t=10+Math.floor(ih(k,3,556)*3)%3;if(t===p)t=10+(t-10+1+Math.floor(ih(k,5,556)*2))%3;placeCache.set(k,t);continue}t=Math.floor(ih(k,3,555)*(NP+3))%(NP+3);if(t===(p>=13?p-13+NP:p))t=(t+1+Math.floor(ih(k,5,555)*(NP+1)))%(NP+3);if(t>=NP)t=t-NP+13;placeCache.set(k,t)}return t}
function placeAt(x,z,rnd){return PLACES[placeId(Math.floor((z+(vnoise(x*.04,z*.04,91)-.5)*26+(rnd-.5)*18)/placeLen()))]}
// how much of place id there is at z, fading over the border so the land never steps
function placeW(z,id){const L=placeLen(),f=z/L,i=Math.floor(f),u=(f-i)*L,B=11,c=placeId(i)===id?1:0;if(u<B)return mix(placeId(i-1)===id?1:0,c,sstep(-B,B,u));if(u>L-B)return mix(c,placeId(i+1)===id?1:0,sstep(-B,B,u-L));return c}
// the pools place: still pools set lower than the trail, each crossed by a small arched stone bridge
const poolSeg=s=>s>=1&&placeId(Math.floor((s+.5)*SEG/placeLen()))===8;
const poolNear=s=>{for(let q=s-2;q<=s+2;q++)if(poolSeg(q))return true;return false};
function deckY(z){const s0=Math.floor(z/SEG);for(let s=s0-1;s<=s0+1;s++){if(!poolSeg(s))continue;const w=waterSeg(s),t=(z-w.zc)/7;if(Math.abs(t)>=1)continue;if(w.g0===undefined){w.g0=0;w.g1=0;const a=height(path(w.zc-7),w.zc-7),b=height(path(w.zc+7),w.zc+7);w.g0=a;w.g1=b}const q=1-t*t;return mix(w.g0,w.g1,(t+1)/2)+.5*q*q}return -1e9}
const segTun=s=>{const p=placeId(Math.floor((s*SEG+SEG/2)/placeLen()));return p===9||p===11};
// the springs place: every stretch has a clear, deep, steaming spring beside the path
const springSeg=s=>s>=1&&placeId(Math.floor((s+.5)*SEG/placeLen()))===12;
const gardenSeg=s=>s>=1&&placeId(Math.floor((s+.5)*SEG/placeLen()))===13;
// one stretch in four of the festival is a long lake: it takes two stretches of path, and the walk follows its shore on boards
const fdrRaw=s=>festSeg(s)&&!flakeSeg(s)&&!flakeSeg(s-1)&&(s&1)===1&&ih(s,5,1750)>=.75,fisSeg=s=>s%2===0&&festSeg(s)&&festSeg(s+1)&&!flakeSeg(s)&&!flakeSeg(s-1)&&!fdrRaw(s-1)&&(ih(s,39,77)<.7?ih(s,40,77)>=.5&&ih(s,42,77)<.65:ih(s,42,77)<.5),fisAt=s=>fisSeg(s)?s:fisSeg(s-1)?s-1:-1,fisT=z=>{const s=fisAt(Math.floor(z/SEG));if(s<0)return 0;const zl=z-s*SEG;return 6*Math.sin(zl*.08415)*sstep(3,10,zl)*(1-sstep(2*SEG-10,2*SEG-3,zl))};   // the islands: a boardwalk winding across wide water between many small islands
// tree boardwalks: two stretches where the land falls away and the walk climbs gently onto boards hung among very tall, slim trees
const ftwSeg=s=>s%2===0&&festSeg(s)&&festSeg(s+1)&&!flakeSeg(s)&&!flakeSeg(s-1)&&!fdrRaw(s-1)&&!fisSeg(s)&&!(ih(s,39,77)<.7&&ih(s,40,77)<.5)&&!(ih(s+1,5,1750)>=.5&&ih(s+1,5,1750)<.75)&&ih(s,43,77)<.7,ftwAt=s=>ftwSeg(s)?s:ftwSeg(s-1)?s-1:-1,ftwW=z=>{const s=ftwAt(Math.floor(z/SEG));if(s<0)return 0;const zl=z-s*SEG;return sstep(6,40,zl)*(1-sstep(2*SEG-40,2*SEG-6,zl))},twC=(x,z)=>{const s=ftwAt(Math.floor(z/SEG));if(s<0)return false;const zl=z-s*SEG;return zl>2&&zl<2*SEG-2&&Math.abs(x-path(z))<70};
function ftwY(z){const s=ftwAt(Math.floor(z/SEG));if(s<0)return -1e9;const zl=z-s*SEG;if(zl<3||zl>2*SEG-3)return -1e9;const w=waterSeg(s);if(w.t0===undefined){const za=s*SEG+3,zb=s*SEG+2*SEG-3;w.t0=0;w.t1=0;const a=height(path(za),za)-fhill(za),b=height(path(zb),zb)-fhill(zb);w.t0=a;w.t1=b}return mix(w.t0,w.t1,(zl-3)/(2*SEG-6))+fhill(z)+3.4*sstep(3,38,zl)*(1-sstep(2*SEG-38,2*SEG-3,zl))}
const isC=(x,z)=>{const s=fisAt(Math.floor(z/SEG));if(s<0)return false;const zl=z-s*SEG;return zl>4&&zl<2*SEG-4&&Math.abs(x-path(z))<90};
const flakeSeg=s=>s>=3&&s%4===2&&festSeg(s)&&festSeg(s+1);const fcpSeg=s=>fisSeg(s)||(festSeg(s)&&!ftwSeg(s)&&!fdrSeg(s+1)&&!flakeSeg(s)&&!flakeSeg(s-1)&&s%2===0&&!fisSeg(s-1)&&ih(s,39,77)<.7);const flzSeg=s=>fcpSeg(s)&&ih(s,39,77)<.7&&ih(s,40,77)<.5,flzHue=s=>[0,.33,.64][Math.floor(ih(s,41,77)*3)%3];   // some festival ponds are large, lie right across the path and are ringed by trees lit in strong colours; of those, some are the laser pond: a many-armed pond in thick moving mist, fans of lasers of one deep colour all round it
const fdrSeg=s=>festSeg(s)&&!flakeSeg(s)&&!flakeSeg(s-1)&&(s&1)===1&&!fisSeg(s-1)&&!ftwSeg(s-1)&&ih(s,5,1750)>=.75,fdrA=s=>festSeg(s)&&fdrSeg(s+1),drC=(x,z)=>{const s=Math.floor(z/SEG),zl=z-s*SEG;return((fdrA(s)&&zl>3)||fdrSeg(s)||(fdrSeg(s-1)&&zl<50))&&Math.abs(x-path(z))<34},drW=z=>{const s=Math.floor(z/SEG),zl=z-s*SEG;return fdrA(s)?sstep(0,10,zl):fdrSeg(s)?1:fdrSeg(s-1)?1-sstep(40,50,zl):0},skySeg=s=>flakeSeg(s)&&(s>>2)%2===1,skyZ=z=>{const s=Math.floor(z/SEG);return skySeg(s)||skySeg(s-1)};   // every second festival lake is a clearing under paper lanterns and a drone display
const vilSeg=s=>s>=1&&placeId(Math.floor((s+.5)*SEG/placeLen()))===7;const vlakeSeg=s=>{if(!vilSeg(s))return false;const L=placeLen(),i=Math.floor((s+.5)*SEG/L);return Math.floor((i+.5)*L/SEG)===s&&ih(i,3,1960)<.7};   // the middle stretch of most villages is a lake: the way runs along its near shore on boards, the houses crowd the far shore
const festSeg=s=>s>=1&&placeId(Math.floor((s+.5)*SEG/placeLen()))===14;
// the boardwalk place has one lake, kept by the stretch at the middle of the place
const bwPlace=s=>s>=1&&placeId(Math.floor((s+.5)*SEG/placeLen()))===15,bwSeg=s=>{if(s<1)return false;const L=placeLen(),i=Math.floor((s+.5)*SEG/L);return i>=1&&placeId(i)===15&&Math.floor((i+.5)*L/SEG)===s};
const segSwamp=s=>placeId(Math.floor((s*SEG+28)/placeLen()))===6;
const segOn=s=>{const pick=WP.wpick||0;return pick?s>=0:(s===0||(s>0&&(ih(s,1,77)<WP.wfreq*1.05||(WP.wfreq>0&&segSwamp(s)))))};
// very large waters: 1 lake along the path, 2 marsh of joined pools, 3 river. Never two in a row; their neighbours stay dry
const great=s=>{const pick=WP.wpick||0;if(s<5||s%5||poolNear(s)||springSeg(s-1)||springSeg(s)||springSeg(s+1)||gardenSeg(s-1)||gardenSeg(s)||gardenSeg(s+1)||festSeg(s-1)||festSeg(s)||festSeg(s+1)||bwPlace(s-1)||bwPlace(s)||bwPlace(s+1)||vilSeg(s-1)||vilSeg(s)||vilSeg(s+1))return false;if(pick)return pick===16;return WP.wfreq>0&&ih(s,41,77)<WP.wbig*.9};
const nearGreat=s=>{const c=Math.round(s/5)*5;return c!==s&&great(c)};
function bigAt(s){if(poolSeg(s)||segTun(s)||springSeg(s)||gardenSeg(s)||festSeg(s)||bwPlace(s)||vilSeg(s))return 0;if(great(s))return 4;if(nearGreat(s))return 0;if(s<2||!segOn(s))return 0;const pick=WP.wpick||0;if(pick)return pick>12&&pick<16&&s%2===0?pick-12:0;if(WP.wbig<=.01)return 0;const f=q=>q>=2&&segOn(q)&&ih(q,31,77)<WP.wbig*(segSwamp(q)?.8:.36);
 if(!f(s)||(s%2===1&&(f(s-1)||f(s+1))))return 0;return segSwamp(s)?(ih(s,32,77)<.65?2:1):1+Math.floor(ih(s,32,77)*3)%3}
function waterSeg(s){let w=segCache.get(s);if(w)return w;
 const r=n=>ih(s,n,77),pick=WP.wpick||0,fl=flakeSeg(s),fl2=flakeSeg(s-1),bw=bwSeg(s)||fl,big=bw?4:bigAt(s);w={big,bw,flake:fl,sky:fl&&skySeg(s),pool:poolSeg(s),spring:springSeg(s),garden:gardenSeg(s),fest:festSeg(s)&&!fl&&!fl2,vil:vilSeg(s),murk:segSwamp(s)?1:big===2?.6:0,on:fl2||fisSeg(s-1)||ftwSeg(s)||ftwSeg(s-1)||fimmSeg(s)||fleafSeg(s)||fdrSeg(s)||fdrA(s)?false:fl?true:bwPlace(s)&&!bw?false:poolSeg(s)||springSeg(s)||gardenSeg(s)||festSeg(s)||vilSeg(s)||big===4?true:!big&&(bigAt(s-1)||bigAt(s+1)||nearGreat(s)||segTun(s)||(pick>12))?false:pick?s>=0:(s===0||(s>0&&(r(1)<WP.wfreq*1.05||(WP.wfreq>0&&placeId(Math.floor((s*SEG+28)/placeLen()))===6))))};
 if(w.on){let pond,kind;if(big){pond=big!==3;kind=0}else if(pick){pond=pick<=6;kind=(pick-1)%6}else{pond=s===0||r(2)>WP.wmix*.9;kind=Math.floor(r(12)*6)%6;if(s===0)kind=0}
  const side=r(3)<.5?-1:1;w.zc=s*SEG+(s===0?30:16+r(4)*(SEG-32));w.pond=pond;w.kind=kind;w.glow=.25;w.cur=0;w.p1=r(8)*6.28;w.p2=r(9)*6.28;
  const ell=(x,z,cx,cz,rx,rz)=>{const dx=(x-cx)/rx,dz=(z-cz)/rz,a=Math.atan2(dz,dx),l=Math.hypot(dx,dz);const k=1+.17*Math.sin(3*a+w.p1)+.09*Math.sin(5*a+w.p2);return l>k?(1-k/l)*Math.hypot(x-cx,z-cz):(l/k-1)*Math.min(rx,rz)};
  if(w.pool){w.pond=true;w.kind=0;w.depth=.7;w.bk0=.6;w.bk1=5.5;const zc0=w.zc;w.xc=path(zc0);w.rx=9;w.rz=6;const xm=w.xc,sl=(r(9)-.5)*.5,zc=x=>zc0+sl*(x-xm)+1.3*Math.sin((x-xm)*.21+w.p1)*sat(Math.abs(x-xm)/4),P=[[side*(6+r(5)*3),r(6)*2-1,3.6+r(7)*1.8,3+r(8)*1.5],[-side*(7+r(10)*4),r(11)*2-1,3+r(13)*2,2.6+r(14)*1.6]];
    w.dist=(x,z)=>{const X=x-xm;let d=Math.abs(z-zc(x))*.9-(2+.5*Math.sin(X*.3+w.p2)*sat(Math.abs(X)/3));for(const q of P)d=Math.min(d,ell(x,z,xm+q[0],zc(xm+q[0])+q[1],q[2],q[3]));const e=Math.abs(X)-17;return d+(e>0?e*.6:0)};w.box=[xm-24,zc0-14,xm+24,zc0+14];w.wlFix=baseH(xm,zc0)-1}
  else if(w.spring){w.pond=true;w.kind=0;w.depth=1.5;w.clear=1;w.glow=1;const zc=w.zc,zm=Math.min(zc-s*SEG,(s+1)*SEG-zc)-1;   // zm: room to the ends of this stretch, so two springs never share ground
    // every pool is set out from the path's own line; in most springs one or two pools lie across the path, which crosses them on a boardwalk
    const P=[];let rx=12,rz=16,off=0;w.shade=r(15);
    if(r(11)<.38){for(let k=0;k<12;k++){const cr=r(16)<.85&&(k===0||k===7),sd=k%2?1:-1,rr=(1.3+ih(s,k,623)*1.5)*(cr?1.3:1);P.push([cr?sd*rr*.3:sd*(rr*1.27+1.2+ih(s,k,621)*8),zc+(ih(s,k,622)-.5)*Math.min(34,2*(zm-4.5)),rr,rr*(.85+ih(s,k,624)*.4)])}w.depth=1.1}   // a cluster of many small springs on both sides of the path
    else{rx=8+r(5)*4;rz=Math.min(11+r(6)*6,zm/1.3);off=side*(rx*1.27+1.2);P.push([off,zc,rx,rz]);const r2=2.4+r(10)*1.6,cr=r(16)<.85;P.push([cr?-side*r2*.3:-side*(r2*1.27+1.3+r(7)*1.4),zc+Math.min(rz*.7,zm-r2*1.6),r2,r2*1.2]);
     for(let k=0;k<5;k++){const rr=1.2+ih(s,k,633)*1.4,Z=zc+(ih(s,k,632)-.5)*2*(zm-4.5);let sd=k%2?1:-1;if(sd===side&&Math.abs(Z-zc)<rz*1.3+rr+1)sd=-side;P.push([sd*(rr*1.27+1.2+ih(s,k,631)*7),Z,rr,rr*(.85+ih(s,k,634)*.4)])}}   // one large spring, a smaller one across the path and a few little ones along the stretch
    w.rx=rx;w.rz=rz;w.xc=path(zc)+off;w.dist=(x,z)=>{const X=x-path(z);let d=99;for(const q of P){const e=ell(X,z,q[0],q[1],q[2],q[3]);if(e<d)d=e}return d};
    {let a=1e9,b=-1e9,mx=0;for(let z=zc-zm;z<=zc+zm+.01;z+=4){const p=path(z);a=Math.min(a,p);b=Math.max(b,p)}for(const q of P)mx=Math.max(mx,Math.abs(q[0])+q[2]*1.3);w.box=[a-mx-1.5,zc-zm,b+mx+1.5,zc+zm]}}
  else if(w.garden){w.pond=true;w.kind=0;w.depth=.5;w.bk0=.3;w.bk1=2;w.tight=1;let rzm=9;{const t=gardT(w.zc);if(t&&t.k<t.kmax){let kb=t.k,fb=t.fl;for(const k of[t.k-1,t.k+1]){if(k<0||k>=t.kmax)continue;const f=GTL-gsteps(t.i,k)*GSR;if(f>fb){fb=f;kb=k}}w.zc=t.z0+(kb-t.k)*GTL+fb/2;rzm=fb/2-.5}}   // the pond lies on the flat of one terrace, the longest one near by, and never reaches its steps or walls
    const rx=3+r(5)*2,rz=Math.min(rx*(.8+r(6)*.5),rzm/1.27),xc=path(w.zc)+side*(rx+2.4+r(7)*2),zc=w.zc;w.rx=rx;w.rz=rz;w.xc=xc;w.wlFix=baseH(xc,zc)-.25;w.dist=(x,z)=>ell(x,z,xc,zc,rx,rz);w.box=[xc-rx*1.35-1.5,zc-rz*1.35,xc+rx*1.35+1.5,zc+rz*1.35]}   // a small lily pond beside the garden path
  else if(w.bw){const L=placeLen(),i=w.flake?s+7000:Math.floor((s+.5)*SEG/L),zc=w.flake?(s+1)*SEG:(i+.5)*L,rz=w.flake?SEG-8:L/2-12,sdB=ih(i,3,1701)<.5?-1:1,Wd=22+ih(i,4,1701)*8,p3=ih(i,5,1701)*6.28,nc=Math.max(2,Math.round(rz/11)),cv=[],hl=[];w.zc=zc;w.depth=1.3;w.rx=14;w.rz=rz;w.side=sdB;w.xc=path(zc)+sdB*Wd*.5;w.isl=[];
    for(let k=0;k<nc;k++){cv.push([-(2.5+ih(i,k,1703)*4),zc+((k+.2+ih(i,k,1702)*.6)/nc-.5)*2*(rz-6),4.5+ih(i,k,1704)*3.5,3.5+ih(i,k,1705)*3]);hl.push([7+ih(i,k,1707)*9,zc+((k+.7+ih(i,k,1706)*.5)/nc-.5)*2*(rz-6),2.5+ih(i,k,1708)*3.5])}   // coves cut into the forest side, which the boardwalk crosses; wooded islands and headlands out in the lake
    w.dist=(x,z)=>{const X=(x-path(z))*sdB,far=Wd+5*Math.sin(z*.06+p3)+2.5*Math.sin(z*.17+p3*2);let d=-Math.min(X+.35+.25*Math.sin(z*.4+p3),far-X,(rz-Math.abs(z-zc))*.8);for(const q of cv)d=Math.min(d,ell(X,z,q[0],q[1],q[2],q[3]));for(const q of hl)d=Math.max(d,q[2]-Math.hypot(X-q[0],z-q[1])*(1+.15*Math.sin(Math.atan2(z-q[1],X-q[0])*3+w.p2)));return d};
    {let a=1e9,b=-1e9;for(let z=zc-rz-1;z<=zc+rz+1.01;z+=4){const p=path(z);a=Math.min(a,p);b=Math.max(b,p)}w.box=[a-(sdB<0?Wd+10:10)-3,zc-rz-1,b+(sdB>0?Wd+10:10)+3,zc+rz+1]}}
  else if(w.vil){w.pond=true;w.kind=0;w.depth=.9;w.bk0=.6;w.bk1=6.5;const zc=s*SEG+SEG/2;w.zc=zc;const lk=vlakeSeg(s),sdF=s%2?-1:1,rz=lk?(SEG/2-3)/1.3:Math.min(11+r(5)*5,(SEG/2-3)/1.3),rx=lk?15+r(6)*3:7+r(6)*3.5,c0=vweave(zc)-sdF*(lk?rx-1.8:rx+3.2),b1=zc-rz*(.35+r(7)*.3),b2=zc+rz*(.4+r(34)*.3),cx=z=>path(z)-vweave(z)+c0,q1=3.2+r(35)*1.2,q2=2.2+r(36)*.9;w.rx=rx;w.rz=rz;w.side=sdF;w.xc=cx(zc);w.cx=cx;w.vlk=lk;   // the village pond: the way swings round it; an arm and a creek of it run under the way to smaller pools on the other side, crossed on boards
    w.dist=(x,z)=>{const X=x-path(z);if(lk)return ell(X+vweave(z)-c0,z,0,zc,rx,rz);return Math.min(ell(X+vweave(z)-c0,z,0,zc,rx,rz),ell(X,z,sdF*1.5,b1,8,2.1),ell(X,z,sdF*(6.5+q1),b1+1,q1,q1*.85),ell(X,z,sdF*2.5,b2,9.5,1.25),ell(X,z,sdF*(9.5+q2),b2-.6,q2,q2*.9))};
    {let a=1e9,b=-1e9;for(let z=zc-rz*1.3;z<=zc+rz*1.3+.01;z+=4){const p=cx(z);a=Math.min(a,p);b=Math.max(b,p)}w.box=[a-(sdF<0?rx+22:rx*1.3+2.5),zc-rz*1.3-1,b+(sdF>0?rx+22:rx*1.3+2.5),zc+rz*1.3+1]}}
  else if(w.fest){w.pond=true;w.kind=0;w.depth=1;w.glow=0;const zc=s*SEG+(fisSeg(s)?SEG:SEG/2);w.zc=zc;const sdF=s%2?-1:1,cp=fcpSeg(s),isd=cp&&fisSeg(s),rz=isd?50:Math.min(17+r(5)*4,(SEG/2-2)/1.3),cross=cp||r(38)<.45,rx=isd?84:(11+r(6)*3.5)*(cp?1.5:1.2+r(37)*.22),c0=isd?fweave(zc):cross?fweave(zc)+sdF*rx*.12:fweave(zc)-sdF*(rx+3.9),bz=zc+(r(7)-.5)*rz*.9,iz=zc+rz*(r(34)<.5?-1:1)*(.35+r(35)*.3),isl=[[c0-fweave(iz)+sdF*rx*(r(33)-.4)*.5,iz,1.8+r(36)*1.2]],cx=z=>path(z)-fweave(z)+c0;if(cp)isl.length=0;w.cp=cp;const isl2=[];if(isd){for(let k=0;k<4;k++){const rr=6+ih(s,k,2261)*2.5;isl2.push([(k%2?1:-1)*(1.7*rr+7+ih(s,k,2262)*30),zc+((k+.5)/4-.5)*2*rz*.7,rr,.8+ih(s,k,2263)*.4,2+Math.floor(ih(s,k,2264)*3),.08+ih(s,k,2265)*.12,ih(s,k,2266)*6.28,1])}for(let k=0;k<3;k++){const rr=2.4+ih(s,k,2211)*1.4;isl2.push([(k%2?1:-1)*(1.7*rr+3.6+ih(s,k,2212)),s*SEG+18.667+37.333*k,rr,.75+ih(s,k,2213)*.65,2+Math.floor(ih(s,k,2214)*3),.08+ih(s,k,2215)*.14,ih(s,k,2216)*6.28])}for(let k=0;k<46;k++){const h=ih(s,k,2221),rr=1.2+h*h*2.8;isl2.push([(k%2?1:-1)*(1.7*rr+4.5+ih(s,k,2222)*(k<8?10:70)),zc+(ih(s,k,2223)-.5)*2*rz*.85,rr,.75+ih(s,k,2224)*.65,2+Math.floor(ih(s,k,2225)*3),.08+ih(s,k,2226)*.14,ih(s,k,2227)*6.28])}}w.isd=isd;w.isl2=isl2;const lz=cp&&flzSeg(s),cov=[];if(lz)for(let k=0;k<5;k++)cov.push([(k%2?1:-1)*rx*(.7+ih(s,k,2101)*.35),zc+((k+ih(s,k,2102))/5-.5)*rz*1.5,5+ih(s,k,2103)*4.5,4+ih(s,k,2104)*3.5]);w.lz=lz;w.rx=rx;w.rz=rz;w.cross=cross;w.cu=c0-fweave(zc);w.side=sdF;w.xc=cx(zc);w.cx=cx;   // the path swings out round the pond and back, so the pond is seen from its end, along its side and from behind   // a large still pond along the path, an arm of it crossed by a bridge, built up with brick
    w.dist=(x,z)=>{const X=x-path(z);let d=Math.min(ell(X+fweave(z)-c0,z,0,zc,rx,rz),ell(X,z,-sdF*2,bz,6.5,3.6));for(const q of cov)d=Math.min(d,ell(X+fweave(z)-c0,z,q[0],q[1],q[2],q[3]));for(const q of isl)d=Math.max(d,q[2]-Math.hypot(X-q[0],z-q[1])*(1+.15*Math.sin(Math.atan2(z-q[1],X-q[0])*3+w.p2)));for(const q of isl2){const dx=(X-q[0])*q[3],dz=z-q[1];if(Math.abs(dz)>q[2]*1.4)continue;d=Math.max(d,q[2]-Math.hypot(dx,dz)*(1+q[5]*Math.sin(Math.atan2(dz,dx)*q[4]+q[6])))}return d};
    {let a=1e9,b=-1e9;for(let z=zc-rz*1.3;z<=zc+rz*1.3+.01;z+=4){const p=cx(z);a=Math.min(a,p);b=Math.max(b,p)}const xb=lz?rx*.35+9:0;w.box=[a-(sdF<0?rx+9.5:rx*1.3+2.5)-xb,zc-rz*1.3,b+(sdF>0?rx+9.5:rx*1.3+2.5)+xb,zc+rz*1.3]}}
  else if(big===4){const br=false,PLn=placeLen();if(br){w.bridge=true;w.zc=(Math.floor((s+.5)*SEG/PLn)+.5)*PLn}const rz=br?Math.min(46,PLn*.36):52+r(5)*10,rx=br?19+r(6)*4:15.5+r(6)*3.5,zc=w.zc;w.depth=1.3;w.rx=rx;w.rz=rz;w.xc=path(zc);const isl=[];for(let k=0;k<5;k++)isl.push([(k%2?1:-1)*((br?9:6.5)+ih(s,k,811)*6),zc+(ih(s,k,812)-.5)*rz*1.5,2.2+ih(s,k,813)*2.4]);w.isl=isl;const cv=[],hd=[];for(let k=0;k<7;k++)cv.push([(k%2?1:-1)*rx*(.95+ih(s,k,821)*.35),zc+((k+ih(s,k,822))/7-.5)*rz*1.7,5+ih(s,k,823)*5,5+ih(s,k,824)*6]);for(let k=0;k<5;k++)hd.push([(k%2?-1:1)*rx*(.85+ih(s,k,825)*.3),zc+((k+ih(s,k,826))/5-.5)*rz*1.6,4+ih(s,k,827)*4.5]);   // coves that open off the shore, headlands that reach into the lake, and a shore that wanders
    w.dist=(x,z)=>{const X=x-path(z);let d=ell(X,z,0,zc,rx,rz)+(vnoise(x*.09,z*.09,44)-.5)*5*sstep(3,9,Math.abs(X));for(const q of cv)d=Math.min(d,ell(X,z,q[0],q[1],q[2],q[3]));for(const q of hd)d=Math.max(d,q[2]-Math.hypot(X-q[0],z-q[1])*(1+.15*Math.sin(Math.atan2(z-q[1],X-q[0])*3+w.p1)));for(const q of isl)d=Math.max(d,q[2]-Math.hypot(X-q[0],z-q[1])*(1+.15*Math.sin(Math.atan2(z-q[1],X-q[0])*3+w.p2)));return d};
    let a=1e9,b=-1e9;for(let z=zc-rz*1.3;z<=zc+rz*1.3;z+=4){const p=path(z);a=Math.min(a,p);b=Math.max(b,p)}w.box=[a-rx*1.35-12,zc-rz*1.3,b+rx*1.35+12,zc+rz*1.3]}
  else if(big===1){const rz=15+r(5)*4,rx=8.5+r(6)*3,cu=side*(rx+1.2),zc=w.zc,pz=path(zc);w.depth=1.1;w.rx=rx;w.rz=rz;w.xc=pz+cu;
    const bz=zc+(r(7)-.5)*rz,isl=[[cu+side*rx*(r(33)-.5)*.7,zc-rz*(.25+r(34)*.3),1.6+r(35)*1.4],[cu+side*rx*(r(36)-.3)*.6,zc+rz*(.2+r(37)*.35),1.4+r(38)*1.2]];
    w.dist=(x,z)=>{const X=x-path(z);let d=Math.min(ell(X,z,cu,zc,rx,rz),ell(X,z,cu-side*rx*.75,bz,rx*.6,rz*.28));for(const q of isl)d=Math.max(d,q[2]-Math.hypot(X-q[0],z-q[1])*(1+.15*Math.sin(Math.atan2(z-q[1],X-q[0])*3+w.p2)));return d};
    w.box=[w.xc-rx*1.4-10,zc-rz*1.35,w.xc+rx*1.4+10,zc+rz*1.35]}
  else if(big===2){const zc=w.zc,P=[];for(let k=0;k<10;k++)P.push([(ih(s,k,611)-.5)*24,zc+(ih(s,k,612)-.5)*34,2.4+ih(s,k,613)*3.4,2.2+ih(s,k,614)*3]);w.depth=.32;w.rx=13;w.rz=17;w.xc=path(zc);
    w.dist=(x,z)=>{const X=x-path(z);let d=99;for(const q of P){const e=ell(X,z,q[0],q[1],q[2],q[3]);if(e<d)d=e}return d};w.box=[w.xc-26,zc-23,w.xc+26,zc+23]}
  else if(big===3){w.depth=.7;w.cur=.5;w.xc=path(w.zc);w.rz=6;const sl=(r(9)-.5)*.6,zc=x=>w.zc+sl*(x-w.xc)+3.4*Math.sin(x*.16+w.p1)+1.1*Math.sin(x*.41+w.p2),zb=x=>w.zc+sl*(x-w.xc)-3.2*Math.sin(x*.14+w.p1+.8)+1.5,px=w.xc+side*7.5,pzz=zc(px);
    const d0=(x,z)=>Math.min(Math.abs(z-zc(x))*.8-(1.7+.8*Math.sin(x*.19+w.p1)),Math.abs(z-zb(x))*.84-(.7+.3*Math.sin(x*.3+w.p2)),ell(x,z,px,pzz,4.6,3.7));const xm=w.xc;w.dist=(x,z)=>{const e=Math.abs(x-xm)-22;return d0(x,z)+(e>0?e*.6:0)};w.box=[w.xc-29,w.zc-24,w.xc+29,w.zc+24]}
  else if(pond){w.depth=.5+r(10)*.5;let rx,rz;
   if(kind===0){rx=3.6+r(5)*1.6;rz=rx*(.9+r(6)*.3)}else if(kind===1){rx=2.2+r(5);rz=8+r(6)*3}else if(kind===2){rx=6+r(5)*1.5;rz=rx}else if(kind===3){rx=3.3;rz=7.2}else if(kind===4){rx=9+r(5)*2;rz=4+r(6)}else{rx=2.3+r(5)*.6;rz=rx;w.glow=1;w.depth=.8}
   w.rx=rx;w.rz=rz;w.xc=path(w.zc)+(kind===4?side*2:side*rx*(.3+.75*r(7)));const xc=w.xc,zc=w.zc;
   if(kind===2){const ri=1.5+r(11);w.dist=(x,z)=>Math.max(ell(x,z,xc,zc,rx,rz),ri-Math.hypot(x-xc,z-zc)*(1+.15*Math.sin(Math.atan2(z-zc,x-xc)*3+w.p2)))}
   else if(kind===3){const ox=side*1.4;w.dist=(x,z)=>Math.min(ell(x,z,xc-ox,zc-3.4,3.2,3.5),ell(x,z,xc+ox,zc+3.7,2.6,3))}
   else w.dist=(x,z)=>ell(x,z,xc,zc,rx,rz);
   w.box=[xc-rx*1.35-1.5,zc-rz*1.35,xc+rx*1.35+1.5,zc+rz*1.35]}
  else{w.depth=.3+r(10)*.25;w.cur=.35;w.xc=path(w.zc);w.rz=3;
   if(kind===2||kind===3){const sd=kind===2?-1:1;const xc=z=>path(z)+sd*(3.4+1.6*Math.sin(z*.13+w.p1));
    w.dist=(x,z)=>{const e=Math.abs(z-w.zc)-19*SEG/56;return Math.abs(x-xc(z))-(.8+.35*Math.sin(z*.31+w.p1))+(e>0?e*.5:0)};w.box=[w.xc-14,w.zc-22,w.xc+14,w.zc+22]}
   else{const sl=kind===1?-.4:kind===0?.4:(r(9)-.5)*.5;const zc=x=>w.zc+sl*(x-w.xc)+1.8*Math.sin(x*.23+w.p1);
    if(kind===4){const zb=x=>w.zc+sl*(x-w.xc)-1.9*Math.sin(x*.23+w.p1+.6)+.6;w.dist=(x,z)=>Math.min(Math.abs(z-zc(x))*.86-(.5+.2*Math.sin(x*.37+w.p1*2)),Math.abs(z-zb(x))*.86-(.42+.18*Math.sin(x*.41+w.p2)))}
    else if(kind===5)w.dist=(x,z)=>Math.abs(z-zc(x))*.86-(.6+2.6*sstep(-10,9,(x-w.xc)*side)+.3*Math.sin(x*.37+w.p1*2));
    else w.dist=(x,z)=>Math.abs(z-zc(x))*.86-(.75+.4*Math.sin(x*.37+w.p1*2));
    {const d0=w.dist,xm=w.xc;w.dist=(x,z)=>{const e=Math.abs(x-xm)-17;return d0(x,z)+(e>0?e*.5:0)}}w.box=[w.xc-23,w.zc-22,w.xc+23,w.zc+22]}}
  {let lo=Math.min(baseH(w.xc,w.zc),baseH(path(w.zc),w.zc));const rx=w.pond?w.rx+2:12,rz=w.pond?w.rz+2:5;for(let k=0;k<10;k++){const a=k/10*6.283;lo=Math.min(lo,baseH(w.xc+Math.cos(a)*rx,w.zc+Math.sin(a)*rz))}w.wl=lo-.3}if(big===4){let lo=1e9;for(let z=w.zc-w.rz-2;z<=w.zc+w.rz+2;z+=4)for(const a of[-1.15,-.5,0,.5,1.15])lo=Math.min(lo,baseH(path(z)+a*w.rx,z));w.wl=lo-.3}if(w.pool||w.tight)w.wl=w.wlFix}
 segCache.set(s,w);return w}
// how tall trees stand at z: with places geometry on, the tallest by the great lakes
const thAt=z=>{const th=WP.th||1;if(WP.pgeo===0)return th;const s0=Math.floor(z/SEG);let f=0;for(let s=s0-4;s<=s0+4;s++){const w=waterSeg(s);if(w.on&&w.big===4)f=Math.max(f,1-sstep(w.rz+4,w.rz+24,Math.abs(z-w.zc)))}return mix(th,Math.max(th,1.8),f)};
let H_wd=9,H_wl=-99,H_m=0,H_pd=0,noPud=false;const HD=[0,0,0,0,0];
// puddles: small dips on and beside the path that hold a little water
let pudCache=new Map();
function puddle(k){let p=pudCache.get(k);if(p!==undefined)return p;p=null;if(k>1&&ih(k,1,633)<WP.pud*.6){const z=k*7+(ih(k,2,633)-.5)*5,x=path(z)+(ih(k,3,633)-.5)*3.2,r=.5+ih(k,4,633)*.6;const id=placeId(Math.floor(z/placeLen()));
  if(id!==7){pudCache.set(k,null);const sv=noPud;noPud=true;const h=height(x,z),ok=H_wd>3;noPud=sv;if(ok&&deckY(z)<-1e8)p={x,z,r,wl:h-.03,p1:ih(k,5,633)*6.28}}}pudCache.set(k,p);return p}
function height(x,z){let h=baseH(x,z);const dp=Math.abs(x-path(z)),trail=1-sstep(.5,2.4,dp);
 {const fl=Math.max(placeW(z,14),placeW(z,7))*(1-sstep(1.5,5.5,dp));if(fl>0)h=mix(h,baseH(path(z),z),fl)}
 let cw=0,cyy=0,cmT=0,cmW=0;if(!noCab&&placeW(z,7)>0){const j0=Math.round(z/CBP);for(let j=j0-2;j<=j0+2;j++){const cb=cabin(j);if(!cb)continue;const dx=x-cb.x,dz=z-cb.z,d=Math.hypot(dx,dz),r0=3.5*cb.sc;if(cb.type===3){const lx=(dx*cb.fx+dz*cb.fz)/cb.sc,lz=(-dx*cb.fz+dz*cb.fx)/cb.sc,rr=Math.hypot(lx+2.4,lz)/7.5;if(rr<1){const wm=(1-sstep(.72,1,rr))*sstep(1.8,3.5,dp);if(wm>cmW){cmW=wm;cmT=cb.y+3.5*cb.sc*(1-rr*rr)*(1-rr*rr)*(1-sstep(.2,2.4,lx)*(1-sstep(2.6,4.6,Math.abs(lz))))}}}if(d>=r0+4.5)continue;let wg=1-sstep(r0,r0+4.5,d);if(cb.type===3)wg*=sstep(-.5,2,dx*cb.fx+dz*cb.fz);if(wg>cw){cw=wg;cyy=cb.y}}}   // every house of the village stands on a levelled yard   // the festival path is level from side to side: it cuts into the slope it crosses
 {const sd=x>path(z)?1:-1,pb=placeAt(x,z,.5).bk;h+=((vnoise(z*.02,sd*3.7+10,11)-.42)*4.2*pb+(pb>1.5?.5:0))*sstep(2.2,10,dp)*(.4+hillsAt(z)*1.3)}
 const gw=Math.max(placeW(z,13),placeW(z,14)*.7,placeW(z,7)*.6);
 let m=fbm(x*.3,z*.3,5,3);m=Math.pow(sstep(.36,.72,m),1.3);const b=(fbm(x*1.25,z*1.25,9,2)-.5)*.18;
 H_m=m*(1-trail*.85)*(1-gw*.85);h+=(m*moundsAt(z)*1.25+b)*(1-trail*.85)*(1-gw*.85)-trail*.05;if(cw>0)h=mix(h,cyy,cw);if(cmW>0)h=Math.max(h,mix(h,cmT,cmW*(1-cw)));
 {const tw=placeW(z,9);if(tw>0)h+=tw*2.2*sstep(1.7,4.8,dp)*(.8+.4*vnoise(x*.15,z*.15,12))}
 H_pd=0;if(!noPud&&WP.pud>0&&dp<3.6){const k0=Math.round(z/7);for(let k=k0-1;k<=k0+1;k++){const p=puddle(k);if(!p)continue;const dx=x-p.x,dz=z-p.z,a=Math.atan2(dz,dx),q=Math.hypot(dx,dz)/(p.r*(1+.25*Math.sin(a*2+p.p1)+.12*Math.sin(a*3+p.p1*2)));if(q<1.6){h-=.1*(1-sstep(.25,1.15,q));H_pd=Math.max(H_pd,1-sstep(.7,1.6,q))}}}
 H_wd=9;H_wl=-99;const s0=Math.floor(z/SEG);let inW=false;
 for(let s=s0-2;s<=s0+2;s++){const w=waterSeg(s);if(!w.on){HD[s-s0+2]=1e9;continue}
  const d=w.dist(x,z);HD[s-s0+2]=d;if(d<=0)inW=true;if(d<H_wd){H_wd=d;H_wl=w.wl}
  if(d<=0)h=w.wl+Math.max(-w.depth,d*.5);else if(d<26){const he=h-w.wl-.16;h=w.wl+.16*sat(d/.8)+(he>0?he*sstep(w.bk0||1,w.bk1||15,d):he*(w.tight?sstep(.6,1.5,d):sstep(11,26,d)))}}
 // no ground under a water's sheet may lie below its level outside its outline, or the water would show beyond its banks
 if(!inW)for(let s=s0-2;s<=s0+2;s++){const d=HD[s-s0+2];if(d>1e8)continue;const w=waterSeg(s),B=w.box,ob=Math.max(B[0]-x,x-B[2],B[1]-z,z-B[3],0),om=w.tight?.8:6;if(ob>=om)continue;const tg=w.wl+.16*sat(d/.8);if(h<tg)h=mix(tg,h,sstep(0,om,ob))}
 return h}
// landmarks: one-off sights beside or across the path
let lmCache=new Map();const landSpan=()=>440-WP.lm*320;
function landmark(i){if(i<1||WP.lm<=.02)return null;let m=lmCache.get(i);if(m!==undefined)return m;const L=landSpan();let z=i*L+(ih(i,2,321)-.5)*L*.4;m=null;if(placeId(Math.floor(z/placeLen()))>=13){lmCache.set(i,m);return m}
 for(let t=0;t<4;t++){height(path(z),z);if(H_wd>=8.9){m={z,x:path(z),type:Math.floor(ih(i,7,321)*5)%5,seed:Math.floor(ih(i,9,321)*1e9)+7};break}z+=26}
 lmCache.set(i,m);return m}
// cabins of the village: set back in the woods, each with its own side path
let cabCache=new Map(),noCab=false;const CBP=5.6;
function cabin(j){let c=cabCache.get(j);if(c!==undefined)return c;c=null;const z=j*CBP+(ih(j,1,871)-.5)*2.4,L=placeLen();
 if(j>0&&placeId(Math.floor((z-4)/L))===7&&placeId(Math.floor((z+4)/L))===7){const sS=Math.floor(z/SEG),lkS=vlakeSeg(sS),sd=lkS&&j%3?-waterSeg(sS).side:(j%2?1:-1)*(ih(j,2,871)<.25?-1:1);let dist=6.5+ih(j,3,871)*7,x=path(z)+sd*dist,far=0;cabCache.set(j,null);const sv=noCab;noCab=true;let y=height(x,z);
  if(H_wd<=5.5){far=1;for(let k=0;k<(lkS?17:12)&&H_wd<=5.5;k++){dist+=2.5;x=path(z)+sd*dist;y=height(x,z)}}   // where the pond lies in the way the house stands on its far bank, and boards cross the water to it
  if(H_wd>5.5){const yaw=(sd>0?3.14159:0)+(ih(j,4,871)-.5)*(far?.6:1.5),fx=Math.cos(yaw),fz=-Math.sin(yaw),yb=height(x-fx*4.5,z-fz*4.5),yf=height(x+fx*4,z+fz*4),hill=(yb-yf>.8&&ih(j,9,871)<.62)||ih(j,9,871)<.2,type=hill?3:[0,1,2,4,5,6,7,8,9,10,5,6,7,9][Math.floor(ih(j,6,871)*14)%14],sc=type===4?.6+ih(j,7,871)*.2:type===3?.82+ih(j,7,871)*.28:.72+ih(j,7,871)*.4,zp=z+fz*dist*.9+(ih(j,5,871)-.5)*3;
   y=hill?Math.min(y,yf+.15):(y+yb+yf)/3;c={x,z,y,yaw,sd,type,sc,hue:ih(j,8,871),dx:x+fx*3.6*sc,dz:z+fz*3.6*sc,px:path(zp)+sd*1.2,pz:zp,fx,fz,far,lake:far&&lkS?1:0}}noCab=sv}
 cabCache.set(j,c);return c}
const worldReset=()=>{pudCache=new Map();gbCache=new Map();gcum=[0];gcumC=new Map();cabCache=new Map();SEG=Math.round(56-14*Math.min(1,Math.max(0,(WP.wfreq-.6)/.4)));segCache=new Map();placeCache=new Map();lmCache=new Map()};

// how much of the festival's mist show is around z (0 to 1): thickens the cloud mist there
function flzW(z){let a=0;for(let k=-2;k<=4;k++){const q=z+k*3;if(placeW(q,14)>.5&&flzSeg(Math.floor(q/SEG)))a++}return a/7}
function fshow(z){let a=0;for(let k=-2;k<=4;k++){const q=z+k*3;if(placeW(q,14)>.5){const kq=fkind(Math.floor(q/12));a+=flzSeg(Math.floor(q/SEG))?.22:kq===11?1:kq===14?.1:0}}return a/7}
