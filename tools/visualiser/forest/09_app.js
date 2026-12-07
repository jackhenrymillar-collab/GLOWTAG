// ---------------------------------------------------------------- controls. key: [default, label, card, drawing]
const P={
 gill:[.7,'Gill light','c-emit','gill'],rim:[.6,'Rim light','c-emit','rim'],spots:[.45,'Spots','c-emit','spots'],cap:[.25,'Cap glow','c-emit','capglow'],glow:[.5,'Light reach','c-emit','glow'],fglow:[.5,'Glow in the mist','c-emit','rings'],ember:[.5,'Embers','c-emit','ember'],mglow:[.5,'How much','c-mglow','bars'],
 moon:[.5,'Moonlight','c-light','stars'],dark:[.5,'Darkness','c-light','dark'],fog:[.35,'Mist','c-light','mist'],gmist:[.5,'Ground mist','c-light','gmist'],wmist:[.6,'Mist over water','c-light','gmist'],shafts:[.4,'God rays','c-light','shafts'],stars:[.7,'Stars','c-light','stars'],
 mush:[.6,'Mushrooms','c-shape','count'],size:[.5,'Mushroom size','c-shape','size'],mheight:[.5,'Mushroom height','c-shape','mheight'],sizevar:[.5,'Size variety','c-shape','count'],trees:[.6,'Trees','c-shape','tree'],theight:[.5,'Tree height','c-shape','treeh'],logs:[.6,'Logs and stumps','c-shape','rock'],tmush:[.5,'Mushrooms on trees','c-shape','count'],clog:[.5,'Covered logs','c-shape','rock'],
 grass:[.7,'Grass','c-under','grass'],fern:[.6,'Ferns','c-under','fern'],litter:[.7,'Twigs, cones, leaf piles, roots','c-under','fern'],dew:[.5,'Dew on leaves and grass','c-under','glit'],shrub:[.5,'Shrubs','c-under','shrub'],plants:[.6,'Flowers','c-under','count'],moss:[.6,'Moss','c-under','moss'],rocks:[.5,'Rocks','c-under','rock'],relief:[.5,'Bump depth','c-under','hill'],
 wfreq:[.6,'How often','c-water','water'],wmix:[.5,'Ponds or creeks','c-water','mix'],lily:[.7,'Lilies','c-water','lily'],fire:[.6,'Fireflies over water','c-water','glit'],refl:[.8,'Reflections','c-water','refl'],rip:[.35,'Ripples','c-water','rip'],wglow:[.4,'Water glow','c-water','rings'],lantern:[.5,'Lanterns','c-water','glow'],
 ggrass:[.4,'Glowing grass','c-gplant','grass'],gflower:[.5,'Glowing flowers','c-gplant','count'],roots:[.5,'Glowing roots','c-gplant','bend'],ivyd:[.55,'Ivy on trees','c-gplant','tree'],ivy:[.5,'Ivy glow','c-gplant','glow'],vines:[.5,'Hanging vines','c-gplant','vine'],vinecol:[0,'Vine lights: amber to colour','c-gplant','hue'],plen:[.4,'Place length','c-place','speed'],ptheme:[.7,'Place colours (0 is off)','c-place','hue'],wbig:[.5,'Large waters','c-water','water'],fish:[.6,'Glowing fish in lakes','c-water','glow'],lm:[.5,'Landmarks','c-place','count'],canopy:[.35,'Canopy','c-light','tree'],
 pbs:[.35,'Breathe speed','c-pulse','speed'],pbd:[.5,'Breathe depth','c-pulse','dark'],pdim:[.12,'Dimmed level','c-pulse','dark'],pspd:[.4,'Shockwave speed','c-pulse','rings'],ptail:[.5,'Afterglow','c-pulse','glow'],
 bfly:[.6,'Butterflies','c-creat','fly'],life:[.6,'Frogs, dragonflies, bats','c-creat','fly'],leaves:[.5,'Falling leaves','c-creat','count'],walk:[1,'Boardwalks and stepping stones','c-place','speed'],boughs:[.6,'Boughs over the path','c-place','tree'],back:[.6,'Far backdrop','c-place','glow'],moth:[.6,'Moths','c-creat','fly'],flies:[.6,'Fireflies','c-creat','glit'],
 bloom:[.35,'Haze glow','c-spore','rings'],dof:[.3,'Soft focus','c-spore','dotsz'],spores:[.5,'Spores','c-spore','dots'],sporesz:[.4,'Spore size','c-spore','dotsz'],sporedrift:[.35,'Drift','c-spore','drift'],
 hills:[.45,'Hills','c-motion','hill'],mounds:[.6,'Mounds and hollows','c-motion','moss'],wind:[.5,'Winding path','c-motion','bend'],speed:[.3,'Speed','c-motion','speed'],eye:[.45,'Eye height','c-motion','eye'],tilt:[.5,'Look up','c-motion','tilt'],sway:[.4,'Sway','c-motion','sway'],bob:[.25,'Footsteps','c-motion','bob'],
 music:[.6,'With music','c-music','bars'],mhit:[.4,'Hits send a wave','c-music','rings'],mlunge:[.35,'Hits push forward','c-music','speed'],mhigh:[.5,'Highs sparkle','c-music','glit'],mmid:[.5,'Mids sway','c-music','sway'],mloud:[.4,'Loudness walks faster','c-music','speed'],
 hue:[.5,'Hue','c-colour','hue'],spread:[.6,'Colour range','c-colour','spread'],sat:[.85,'Saturation','c-colour','sat'],hdrift:[0,'Hue drift','c-colour','drift'],mcol:[.3,'Colour on hits','c-colour','rings'],
 capw0:[.5,'Domes','c-shape','mush'],capw1:[.5,'Flats','c-shape','mush'],capw2:[.5,'Cones','c-shape','mush'],capw3:[.5,'Parasols','c-shape','mush'],capw4:[.5,'Funnels','c-shape','mush'],capw5:[.5,'Bells','c-shape','mush'],capw6:[.5,'Puffballs','c-shape','mush'],capw7:[.5,'Morels','c-shape','mush'],
 dens:[.75,'Density of everything','c-shape','count'],
 sharp:[.5,'Sharpness','c-spore','size']};
const V={};for(const k in P)V[k]=P[k][0];
const MDKEEP={plank:1,stone:1,bpost:1,strs:1,strs2:1,lamppost:1,string:1,string2:1,hlamp:1,tubel:1,tarch:1,tarch2:1,tvault:1,tvault2:1,fmet:1,fmet2:1,fneon:1,fneon2:1,fwrap:1,ffib:1,fstake:1,fflwr:1,fspot:1,fpic0:1,fpic1:1,fpic2:1,frope:1,ffount:1,flaser:1,kerb:1};   // built things and the tunnel's vault stay whole under the master density
const REGEN={ptheme:1,wbig:1,lm:1,plen:1,trees:1,logs:1,hills:1,mounds:1,wind:1,wfreq:1,wmix:1,size:1,sizevar:1,tmush:1,clog:1,mheight:1,theight:1,capw0:1,capw1:1,capw2:1,capw3:1,capw4:1,capw5:1,capw6:1,capw7:1};
/*OLD_DRAW*/
Object.assign(HINT,{fglow:'the halo each light leaves in the mist',moon:'how strong the moon is: it casts the shadows and the god rays',relief:'how far moss, leaves and pebbles stand up from the floor',dof:'far and very near things go softly out of focus',bloom:'the soft halo round anything bright',glow:'how far each cap lights the ground, stems and trunks round it',plants:'small flowers in patches',refl:'how mirror-like the water is',size:'how big the mushrooms grow',lm:'how often you pass a one-off sight: a fairy ring, standing stones, an ancient tree, a fallen giant, a stone arch',canopy:'high leaves overhead, with gaps where the moon comes through',pdim:'how dark the beat and shockwave lights rest between hits',ptail:'how long a light stays lit after the beat or the wave passes',pspd:'how fast the wave of light travels out from you',tmush:'oyster fans, hoof brackets, little caps and thin tiers growing out of the bark',clog:'how often a fallen trunk is almost covered in mushrooms'});
let regenT=0;
function buildFaders(){let n=0;for(const k in P){const [d,lab,box]=P[k];const el=document.createElement('div');el.className='fd';el.title=HINT[k]||'';el.dataset.i=n++;
 el.innerHTML=`<svg class="gl" viewBox="0 0 34 24"></svg><div class="fb"><div class="t"><b>${lab}</b><i></i></div><div class="tr"><div class="v"></div><div class="k"></div></div></div>`;document.getElementById(box).appendChild(el);
 const tr=el.querySelector('.tr');const set=e=>{const r=tr.getBoundingClientRect();V[k]=Math.min(1,Math.max(0,(e.clientX-r.left)/r.width));show(k);if(REGEN[k])regenT=performance.now()+350};
 el.addEventListener('pointerdown',e=>{el.setPointerCapture(e.pointerId);set(e);el.onpointermove=set});el.addEventListener('pointerup',()=>{el.onpointermove=null});
 el.addEventListener('dblclick',()=>{V[k]=LOOKS[look].v?.[k]??P[k][0];show(k);if(REGEN[k])regenT=performance.now()+350});P[k].el=el;show(k)}}
function show(k){const el=P[k].el;if(!el)return;const v=V[k];el.querySelector('.v').style.width=(v*100)+'%';el.querySelector('.k').style.left=(v*100)+'%';
 el.querySelector('i').textContent=k==='hue'?Math.round(v*360)+'°':Math.round(v*100)+'%';el.querySelector('.gl').innerHTML=G[P[k][3]](v)}
function choice(id,cb){const box=document.getElementById(id);box.addEventListener('click',e=>{const s=e.target.closest('[data-v]');if(!s)return;box.querySelectorAll('[data-v]').forEach(x=>x.classList.toggle('on',x===s));cb(s.dataset.v)})}
/*OLD_THEME*/
/*OLD_PICKS*/
// look: moon colour, sky top, sky low, sky fill, ground fill, mist near, mist far, ray colour
const LOOKS=[
 {id:'night',name:'night',note:'deep blue night: moonlight through the trees, caps lit at the rim and gills',v:{},e:{moon:[.5,.66,1],mk:1.5,skyA:[.004,.008,.022],skyB:[.02,.045,.09],ambS:[.02,.034,.062],ambG:[.006,.008,.01],fog:[.03,.06,.11],fog2:[.012,.026,.055],shaft:[.5,.68,1],capDark:.85,exp:1.45,hue:.56}},
 {id:'fairy',name:'fairy',note:'soft glowing caps in violet mist',v:{cap:.7,spots:.7,rim:.35,gill:.6,dark:.35,fog:.5,gmist:.6,shafts:.4,stars:.3,spread:.5,sat:.7,bloom:.6,fglow:.8},e:{moon:[.8,.6,1],mk:1.3,skyA:[.02,.01,.05],skyB:[.09,.05,.14],ambS:[.06,.04,.1],ambG:[.015,.01,.02],fog:[.11,.07,.17],fog2:[.05,.03,.1],shaft:[.9,.7,1],capDark:.1,exp:1.3,hue:.8}},
 {id:'dusk',name:'dusk',note:'warm rose mist with the last light coming low through the trunks',v:{cap:.4,spots:.5,rim:.5,fog:.5,gmist:.7,shafts:.6,stars:.1,dark:.2,spread:.4,sat:.75,bloom:.45,moon:.7},e:{moon:[1,.55,.3],mk:2.4,low:1,skyA:[.05,.04,.1],skyB:[.5,.2,.14],ambS:[.12,.07,.09],ambG:[.03,.018,.015],fog:[.3,.14,.11],fog2:[.2,.08,.09],shaft:[1,.6,.35],capDark:.45,exp:1.1,hue:.93}},
 {id:'black',name:'blacklight',note:'near black, only the lit parts show, colours pushed hard',v:{dark:.92,fog:.2,gmist:.3,shafts:.1,bloom:.6,sat:1,spread:.85,spots:.9,cap:.4,stars:.4,moon:.15,fglow:.7},e:{moon:[.4,.3,1],mk:.6,skyA:[.002,.001,.008],skyB:[.01,.004,.03],ambS:[.008,.004,.02],ambG:[.002,.001,.004],fog:[.02,.008,.05],fog2:[.006,.002,.02],shaft:[.5,.3,1],capDark:.6,exp:1.5,hue:.75,spotK:2.2}},
 {id:'neon',name:'neon',note:'every edge traced in neon light',v:{dark:.85,fog:.25,gmist:.2,shafts:.15,bloom:.6,sat:.95,stars:.5,cap:.3,moon:.2},e:{moon:[.5,.7,1],mk:.6,skyA:[.002,.004,.012],skyB:[.008,.02,.04],ambS:[.006,.01,.02],ambG:[.002,.003,.004],fog:[.012,.03,.05],fog2:[.004,.01,.02],shaft:[.4,.8,1],capDark:.8,exp:1.4,hue:.52,neon:1}}];
// [mushrooms, trees, size, plants, water, hills]
const FORMS=[
 {id:'grove',name:'grove',note:'a mix of big mushrooms, trees and undergrowth',f:[1,1,1,1,0,1]},
 {id:'woods',name:'woods',note:'tall trees close together, small things lit at their feet',f:[.45,1.7,.75,1.1,-.1,1]},
 {id:'meadow',name:'meadow',note:'open ground full of flowers, grass and little mushrooms',f:[.5,.22,.55,1.6,-.1,.6]},
 {id:'giants',name:'giants',note:'huge caps overhead, you walk between the stems',f:[1.5,.3,1.9,.7,0,.8]},
 {id:'marsh',name:'marsh',note:'pools of still water between the mounds, mirroring the lights',f:[.8,.6,.9,.9,.5,.7]},
 {id:'enchanted',name:'enchanted',note:'a fairy tale walk: mushrooms line the path, past old ruins, root tunnels and clear steaming springs',f:[1.25,.9,1.05,1.3,0,.8]}];
let look=0,form=0,t=0,scale=1,quality='auto',qT=0,qAuto=2,NOTAA=false;
const QLV=[{s:.6,taa:false,shadow:true,shEvery:4,ao:0,pom:0,steps:0,ssr:18,shaftSteps:14},{s:.8,taa:true,shadow:true,shEvery:3,ao:.8,pom:8,steps:0,ssr:28,shaftSteps:20},{s:1,taa:true,shadow:true,shEvery:2,ao:1,pom:12,steps:5,ssr:40,shaftSteps:28},{s:1.25,taa:true,shadow:true,shEvery:1,ao:1,pom:20,steps:10,ssr:56,shaftSteps:40}];
const QL={get auto(){return QLV[qAuto]},low:QLV[0],medium:QLV[1],high:QLV[2],xhigh:QLV[3]};
function resize(){const k=scale*QL[quality].s;const w=Math.round(1920*k),h=Math.round(1080*k);if(cv.width!==w||cv.height!==h){cv.width=w;cv.height=h}}
// ---------------------------------------------------------------- music
const M={swell:0,eLo:0,eHi:0,lo:0,mi:0,hi:0,loud:0,hit:0,src:'demo',an:null,buf:null,lastHit:0};
function demo(tt){const bpm=124,b=tt*bpm/60,beat=Math.floor(b),ph=b-beat,bar=Math.floor(b/4)%16;
 const kick=bar%8<7||ph<.5?Math.exp(-ph*7):0;const off=Math.exp(-((b+.5)%1)*14);const pad=.5+.5*Math.sin(tt*.21)*Math.sin(tt*.07+1);
 const breakd=(bar>=12&&bar<14)?.25:1;return{lo:kick*breakd*.95,mi:(.35+.45*pad)*(bar>=8?1:.7),hi:off*.6*breakd+.1*Math.random()*breakd}}
function music(dt){let s={lo:0,mi:0,hi:0};
 if(M.src==='demo')s=demo(t);else if(M.src==='file'&&M.an){const a=M.an,d=M.buf;a.getByteFrequencyData(d);const band=(f0,f1)=>{const n=a.frequencyBinCount,hz=a.context.sampleRate/2/n;let x=0,c=0;for(let i=Math.floor(f0/hz);i<Math.min(n,f1/hz);i++){x+=d[i];c++}return c?x/c/255:0};
  s={lo:Math.min(1,band(30,140)*1.3),mi:Math.min(1,band(300,2500)*1.5),hi:Math.min(1,band(5000,14000)*2.4)}}
 const sm=(a,b,up,dn)=>a+(b-a)*Math.min(1,dt*(b>a?up:dn));
 const prevLo=M.lo;M.lo=sm(M.lo,s.lo,18,4);M.mi=sm(M.mi,s.mi,3,1);M.hi=sm(M.hi,s.hi,14,3);M.loud=sm(M.loud,(s.lo+s.mi+s.hi)/3,2,.6);M.swell=sm(M.swell,Math.min(1,M.loud*1.6),.45,.22);M.eLo=sm(M.eLo,s.lo,5,1.4);M.eHi=sm(M.eHi,s.hi,6,1.8);
 M.hit=0;if(s.lo>.6&&s.lo-prevLo>.18&&t-M.lastHit>.25){M.hit=s.lo;M.lastHit=t}
 const lamp=(id,v)=>{const e=document.getElementById(id);e.style.background=`color-mix(in srgb,var(--th) ${Math.round(v*100)}%,transparent)`};
 lamp('mL',M.lo);lamp('mM',M.mi);lamp('mH',M.hi);lamp('mB',t-M.lastHit<.12?1:0)}
document.getElementById('file').addEventListener('change',e=>{const f=e.target.files[0];if(!f)return;const ac=new AudioContext();const el=new Audio(URL.createObjectURL(f));el.loop=true;
 const s=ac.createMediaElementSource(el);const an=ac.createAnalyser();an.fftSize=2048;an.smoothingTimeConstant=.6;s.connect(an);an.connect(ac.destination);el.play();M.an=an;M.buf=new Uint8Array(an.frequencyBinCount);M.src='file'});
// ---------------------------------------------------------------- the walk
const W={cz:12,v:0,imp:0,hueK:0,drift:0,waves:[[99,0],[99,0],[99,0],[99,0]],wi:0,pe:{fog:1,mist:1,moon:1,haze:1,init:0,ft:[1,1,1]},pn:'grove',sh:Array.from({length:24},()=>[999,0]),si:0,beat:0,gy:null,ty:null};
const CAM={pos:[0,1,0],tgt:[0,1,1],up:[0,1,0],fwd:[0,0,1],ground:0};
function groundAt(z){const x=path(z);const h=height(x,z);return Math.max(h,H_wl>-90&&H_wd<0?H_wl+(V.walk>.02?.14:0):-99,deckY(z)+.04)}
function applyWorld(){const F=FORMS[form].f;WP.hills=V.hills*F[5];WP.mounds=V.mounds;WP.wind=V.wind;WP.wfreq=Math.min(1,V.wfreq+Math.max(0,F[4]));WP.wmix=V.wmix;WP.wbig=V.wbig;WP.theme=V.ptheme;WP.mh=V.mheight<.5?.5+V.mheight:1+(V.mheight-.5)*2.4;WP.th=V.theight<.5?.6+V.theight*.8:1+(V.theight-.5)*1.6;WP.size=(.45+V.size*1.1)*F[2];WP.sizevar=V.sizevar;WP.plen=V.plen;WP.lm=V.lm;WP.place=placeLock;WP.ench=form===5?1:0;WP.capw=[V.capw0,V.capw1,V.capw2,V.capw3,V.capw4,V.capw5,V.capw6,V.capw7];WP.tmush=V.tmush;WP.clog=V.logs>0?V.clog:0;WP.treeD=Math.min(1,V.trees*1.25*F[1]);WP.wpick=wpick;WP.cap=capKind;WP.tree=treeKind;clearChunks();W.gy=null}
/* shockwave speed in metres a second: as it was up to the middle of the fader, then rising fast to 120 */
function shockSpeed(p){const q=Math.max(p-.5,0);return 5+p*30+q*q*340}
function tick(dt){t+=dt;music(dt);const mu=V.music;{let f=0,m=0,mo=0,hz=0;const cnt={},ft=[0,0,0];for(let q=0;q<8;q++){const p=placeAt(path(W.cz+8),W.cz+8,(q+.5)/8);for(let i=0;i<3;i++)ft[i]+=p.ft[i]/8;f+=p.fog;m+=p.mist;mo+=p.moon;hz+=p.haze;cnt[p.n]=(cnt[p.n]||0)+1}const k=W.pe.init&&!GT.paused?Math.min(1,dt*.6):1;W.pe.init=1;for(let i=0;i<3;i++)W.pe.ft[i]+=(1+(ft[i]-1)*V.ptheme-W.pe.ft[i])*k;W.pe.haze+=(hz/8-W.pe.haze)*k;W.pe.fog+=(f/8-W.pe.fog)*k;W.pe.mist+=(m/8-W.pe.mist)*k;W.pe.moon+=(mo/8-W.pe.moon)*k;W.pn=Object.keys(cnt).sort((a,b)=>cnt[b]-cnt[a])[0]}
 const want=(.1+V.speed*V.speed*5)*(1-mu*V.mloud*.6+mu*V.mloud*M.loud*3.2);W.v+=(want-W.v)*Math.min(1,dt*1.2);
 if(M.hit){W.imp+=M.hit*mu*V.mlunge*1.6;W.waves[W.wi]=[-3,M.hit];W.wi=(W.wi+1)%4;{let far=0,near=1e9;for(let i=0;i<W.sh.length;i++){if(W.sh[i][0]>W.sh[far][0])far=i;near=Math.min(near,W.sh[i][0])}if(near>1)W.sh[far]=[-2,Math.min(1,.45+M.hit*.6)]}W.beat=1;W.stv=1;W.hueK+=M.hit*mu*V.mcol*.12}
 W.imp*=Math.exp(-dt*2.6);W.hueK*=Math.exp(-dt*1.2);W.drift+=dt*V.hdrift*.05;W.cz+=(W.v+W.imp)*dt;for(const w of W.waves){w[0]+=dt*4;w[1]*=Math.exp(-dt*.5)}for(const w of W.sh)w[0]+=dt*shockSpeed(V.pspd);W.beat*=Math.exp(-dt/(.03+V.ptail*V.ptail*1.96));W.stv=(W.stv||0)*Math.exp(-dt/1.4);W.startle=(W.startle||0)+(W.stv-(W.startle||0))*Math.min(1,dt*3.5);
 const z=W.cz,eye=.3+V.eye*1.5+V.eye*V.eye*V.eye*2.9;let g=0;for(let k=0;k<9;k++)g+=groundAt(z-2+k*.8);g/=9;let g2=0;for(let k=0;k<4;k++)g2+=groundAt(z+4+k*1.2);g2/=4;
 if(W.gy===null){W.gy=g;W.ty=g2}const kk=Math.min(1,dt*1.4);W.gy+=(g-W.gy)*kk;W.ty+=(g2-W.ty)*kk;
 const bob=V.bob*.03*Math.sin(z*3.1)*eye;CAM.ground=W.gy;CAM.pos=[path(z),Math.max(W.gy+eye+bob,groundAt(z)+.22),z];
 const tx=path(z+6),ty=W.ty+eye+(V.tilt-.5)*5-.25;CAM.tgt=[tx,mix(CAM.pos[1],ty,.75),z+6];CAM.fwd=v3.norm(v3.sub(CAM.tgt,CAM.pos));const roll=V.bob*.01*Math.sin(z*1.55)-(path(z+3)-path(z))*.01;CAM.up=[Math.sin(roll),Math.cos(roll),0];if(window.GT&&GT.cam){CAM.pos=[GT.cam[0],groundAt(GT.cam[2])+GT.cam[1],GT.cam[2]];CAM.tgt=[GT.cam[3],CAM.pos[1]+GT.cam[4],GT.cam[5]];CAM.fwd=v3.norm(v3.sub(CAM.tgt,CAM.pos))}}
function ENV(){const L=LOOKS[look].e,F=FORMS[form].f,mu=V.music;const pe=W.pe;const amb=1-V.dark*.9,mk=L.mk*V.moon*2*pe.moon;const sc=(c,k)=>[c[0]*k,c[1]*k,c[2]*k];
 const yaw=Math.atan2(CAM.fwd[0],CAM.fwd[2]);const el=L.low?.24:.42,az=yaw+(look%2?-.62:.62);const moonD=v3.norm([Math.sin(az)*Math.cos(el),Math.sin(el),Math.cos(az)*Math.cos(el)]);
 const dm0=V.mush*1.3*F[0],dm=dm0<1?dm0:1+(dm0-1)*4.2,dt=Math.min(1,V.trees*1.25*F[1]),pl=Math.min(1,F[3]);
 const dens={fern:V.fern*1.3*pl,shrub:V.shrub*1.4*pl,rock:V.rocks*1.6,rock2:V.rocks*1.6,rock3:V.rocks*1.6,rock4:V.rocks*1.6,log:V.logs*1.5,stump:V.logs*1.5,pad:V.lily*1.3,lily:V.lily*1.3,flower:V.plants*1.4*pl,lantern:V.lantern*1.2,bfly:V.bfly*1.2,moth:V.moth*1.2,vine:V.vines*1.4,frog:V.life*1.5,dfly:V.life*1.5,bat:V.life*1.5,plank:V.walk*2,stone:V.walk*2,bough:V.boughs*1.5,bough2:V.boughs*1.5};
 for(let k=0;k<8;k++)dens['m'+k]=dm;dens.canopy=dens.canopy2=V.canopy*1.3;for(const n of['hosta','bigleaf','fiddle','horsetail','cattail','cushion'])dens[n]=dens.fern;dens.bramble=dens.sapling=dens.shrub;dens.foxglove=dens.flower;dens.hollow=V.logs*1.5;dens.bpost=dens.strs=dens.strs2=dens.lamppost=dens.string=dens.string2=dens.hlamp=dens.tubel=dens.fmet=dens.fmet2=dens.fneon=dens.fneon2=dens.fwrap=dens.ffib=dens.fstake=dens.fflwr=dens.fspot=dens.fpic0=dens.fpic1=dens.fpic2=dens.ffount=dens.flaser=V.lantern*3;dens.tarch=dens.tarch2=dens.tvault=dens.tvault2=V.boughs*2.5;dens.twig=dens.cone=dens.leafpile=dens.proot=V.litter*1.5;for(const ty of TYPES)if(ty[0]==='g')dens[ty]=V.grass*V.grass*pl;window.GDENS=V.grass*V.grass*pl;for(const ty of TYPES)if(ty[0]==='i')dens[ty]=V.ivyd*1.25;for(let k=0;k<7;k++){dens['t'+k+'a']=dt;dens['t'+k+'b']=dt;dens['t'+k+'c']=dt;dens['t'+k+'d']=dt}
 const md=V.dens<=.75?.03+.97*Math.pow(V.dens/.75,1.8):1+(V.dens-.75)*1.6;for(const k in dens)if(!MDKEEP[k])dens[k]*=md;window.GDENS*=md;
 return{moonD,moonC:sc(L.moon,mk*.5*(.35+.65*amb)),skyA:sc(L.skyA,amb*1.6),skyB:sc(L.skyB,amb*1.4),ambSky:sc(L.ambS,amb*3.2),ambGnd:sc(L.ambG,amb*3.2),fogC:sc(L.fog,amb*1.3*pe.haze).map((v,i)=>v*pe.ft[i]),fogC2:sc(L.fog2,amb*1.3*pe.haze).map((v,i)=>v*pe.ft[i]),shaftC:sc(L.shaft,mk*.5*pe.haze),
  fogD:(.0035+V.fog*V.fog*.075)*pe.fog,mistD:V.gmist*V.gmist*.22*pe.mist,capDark:L.capDark,capGlow:(1-L.capDark)*.5,exposure:L.exp,neon:L.neon||0,spotK:L.spotK||1,hue:(L.hue+V.hue-.5)+W.hueK+W.drift,spread:V.spread,sat:V.sat,
  sway:V.sway*1.6*(1+mu*V.mmid*M.mi*2.5),waveAmt:mu*V.mhit*.12,mus:MSEC.map(k=>{const src=MG[k];const e=src==='lows'?M.eLo:src==='mids'?M.mi:src==='highs'?M.eHi:src==='loud'?M.swell:0;return 1+(src==='off'?0:mu*V.mglow*2.4*e)}),hiAmt:mu*V.mhigh,glowAmt:.55+V.gill*.9,lightDens:dm*md,dens,flowerGlow:V.gflower*2.2,bloomK:1}}
let last=performance.now(),fpsA=60,paused=false,dead=false;
function frameStep(dt){if(regenT&&performance.now()>regenT){regenT=0;applyWorld()}tick(dt);updateChunks(CAM.pos[2],chunks.size===0);resize();draw()}
function loop(now){const dt=Math.min(.05,(now-last)/1000);last=now;if(dead)return;if(!paused){try{frameStep(dt)}catch(e){dead=true;document.getElementById('err').textContent='This browser could not run the 3D forest: '+e.message;throw e}}
 fpsA=fpsA*.95+(1/Math.max(dt,.001))*.05;if(quality==='auto'&&!paused&&now-qT>2500){qT=now;if(fpsA<34&&qAuto>0)qAuto--;else if(fpsA<34&&scale>.5)scale*=.85}
 if(Math.random()<.05)document.getElementById('fps').textContent=Math.round(fpsA)+' fps · '+cv.width+' x '+cv.height;requestAnimationFrame(loop)}
// ---------------------------------------------------------------- UI wiring
let capKind=0,treeKind=0,wpick=0,placeLock=0;function setPlace(k){placeLock=k;document.querySelectorAll('#placek [data-v]').forEach(b=>b.classList.toggle('on',+b.dataset.v===k));applyWorld()}
function nextLandmark(){const L=landSpan();for(let i=Math.max(1,Math.floor(W.cz/L)-1);i<Math.floor(W.cz/L)+12;i++){const lm=landmark(i);if(lm&&lm.z>W.cz+22){W.cz=lm.z-17;W.gy=null;prevVP=null;return}}}
function nextPlace(){const L=placeLen(),i=Math.floor((W.cz+8)/L);W.cz=(i+1)*L+14;W.gy=null;prevVP=null}
const PSEC=[['mush','mushrooms'],['plants','small plants'],['ivy','ivy and roots'],['hang','vines and lanterns'],['ember','embers']],PMODES=['steady','breathe','beat','shockwave'],PMV={mush:0,plants:0,ivy:0,hang:0,ember:0};const MSEC=['rim','spots','cap','gills'],MG={rim:'off',spots:'highs',cap:'off',gills:'loud'};
function setWater(k){wpick=k;document.querySelectorAll('#pondk .pb,#creekk .pb').forEach(b=>b.classList.toggle('on',+b.dataset.k===k));document.getElementById('wany').classList.toggle('on',k===0);applyWorld();if(k)nextWater()}
function setLook(i){look=i;const L=LOOKS[i];for(const k in P){V[k]=(L.v&&k in L.v)?L.v[k]:P[k][0];show(k)}
 document.querySelectorAll('#lk .lb').forEach((b,j)=>b.classList.toggle('on',j===i));document.getElementById('look-note').textContent=L.note;regenT=performance.now()}
function setForm(i){form=i;document.querySelectorAll('#fk .lb').forEach((b,j)=>b.classList.toggle('on',j===i));document.getElementById('form-note').textContent=FORMS[i].note;regenT=performance.now()}
function nextLake(){for(let s=Math.floor(W.cz/SEG)+1;s<Math.floor(W.cz/SEG)+400;s++){const w=waterSeg(s);if(w.on&&w.big===4&&w.zc-w.rz-6>W.cz){W.cz=w.zc-w.rz-6;W.gy=null;prevVP=null;return}}}
function nextWater(){for(let s=Math.floor(W.cz/SEG);s<Math.floor(W.cz/SEG)+60;s++){const w=waterSeg(s);if(w.on&&w.zc-12>W.cz+2){W.cz=w.zc-(w.pond?w.rz+7:9);W.gy=null;prevVP=null;return}}}
choice('msrc',v=>{if(v==='file'){document.getElementById('file').click()}else M.src=v});
const fs=()=>document.body.classList.toggle('full');document.getElementById('fill').onclick=fs;
document.getElementById('bench').onclick=()=>{const out=document.getElementById('benchout');out.hidden=false;out.textContent='testing...';setTimeout(()=>{const Q=QL[quality],px=new Uint8Array(4),time=()=>{resize();draw();draw();gl.readPixels(0,0,1,1,gl.RGBA,gl.UNSIGNED_BYTE,px);const t0=performance.now();for(let i=0;i<12;i++)draw();gl.readPixels(0,0,1,1,gl.RGBA,gl.UNSIGNED_BYTE,px);return (performance.now()-t0)/12};
 const tog=(o,k,v)=>{const old=o[k];o[k]=v;const r=time();o[k]=old;return r};const R=[];const base=time();R.push(['whole frame',base]);
 const add=(n,ms)=>R.push([n,base-ms]);add('mushroom and plant lights',tog(GT,'nolights',1));add('fine light shadows',tog(Q,'steps',0));add('moon shadows and rays',tog(Q,'shadow',false));add('ground relief',tog(Q,'pom',0));add('water mirror',tog(Q,'ssr',0));add('edge smoothing',tog(Q,'taa',false));add('soft shading',tog(Q,'ao',0));add('grass',tog(V,'grass',0));add('all plants and trees',tog(GT,'noobj',1));const sc=scale;scale=sc*.5;const half=time();scale=sc;resize();add('pixels (cost of full size over half)',half);
 let tri=0;for(const t of TYPES)tri+=MESH[t].n/3*(MESH[t].count||0);
 out.textContent='Speed test, '+cv.width+' x '+cv.height+', quality '+quality+'\n'+R.map(r=>r[0].padEnd(38)+r[1].toFixed(1)+' ms').join('\n')+'\ntriangles '+(tri/1e6).toFixed(1)+' M, lights '+lightCount+'\n(click to close)'},60)};document.getElementById('benchout').onclick=e=>{e.currentTarget.hidden=true};
addEventListener('keydown',e=>{if(e.key==='f'||e.key==='F'||(e.key==='Escape'&&document.body.classList.contains('full')))fs();if(e.key>='1'&&e.key<='5')setLook(+e.key-1);if(e.key===' '){paused=!paused;e.preventDefault()}});
const btn=(L,i)=>`<div class="lb" data-i="${i}" title="${L.note}"><svg viewBox="0 0 34 30">${ICON[L.id]}</svg><span>${L.name}</span></div>`;
document.getElementById('lk').innerHTML=LOOKS.map(btn).join('');document.getElementById('fk').innerHTML=FORMS.map(btn).join('');
document.getElementById('lk').addEventListener('click',e=>{const b=e.target.closest('.lb');if(b)setLook(+b.dataset.i)});
document.getElementById('fk').addEventListener('click',e=>{const b=e.target.closest('.lb');if(b)setForm(+b.dataset.i)});
const pk=(a)=>a.map(([ic,nm],i)=>`<div class="pb${i?'':' on'}" data-v="${i}" title="${nm}"><svg viewBox="0 0 34 30">${ICON[ic]}</svg><span>${nm}</span></div>`).join('');
document.getElementById('capk').innerHTML=pk(CAPS);document.getElementById('treek').innerHTML=pk(TREES);
document.getElementById('wnext').onclick=nextWater;document.getElementById('wany').onclick=()=>setWater(0);
const wk=(names,ic,o)=>names.map((nm,i)=>`<div class="pb" data-k="${i+o}" title="${nm}"><svg viewBox="0 0 34 30">${ic[i]}</svg><span>${nm}</span></div>`).join('');
document.getElementById('pondk').innerHTML=wk(PONDS,PI,1);document.getElementById('creekk').innerHTML=wk(CREEKS,CI,7);
document.getElementById('wcard').addEventListener('click',e=>{const b=e.target.closest('.pb');if(b)setWater(+b.dataset.k)});
document.getElementById('placek').innerHTML=['as they come'].concat(PLACES.map(p=>p.n)).map((n,i)=>`<span data-v="${i}"${i?'':' class="on"'}>${n}</span>`).join('');document.getElementById('placek').addEventListener('click',e=>{const sp=e.target.closest('[data-v]');if(sp)setPlace(+sp.dataset.v)});document.getElementById('pnext').onclick=nextPlace;document.getElementById('lakego').onclick=nextLake;document.getElementById('lnext').onclick=nextLandmark;setInterval(()=>{const el=document.getElementById('pnow');if(el)el.textContent='now in the '+W.pn},500);
document.getElementById('pgrid').innerHTML=PSEC.map(k=>`<div class="pr"><span class="lab">${k[1]}</span><div class="ch mg" data-s="${k[0]}">${PMODES.map((v,i)=>`<span data-v="${i}"${PMV[k[0]]===i?' class="on"':''}>${v}</span>`).join('')}</div></div>`).join('');
document.getElementById('pgrid').addEventListener('click',e=>{const sp=e.target.closest('[data-v]');if(!sp)return;const row=sp.parentElement;PMV[row.dataset.s]=+sp.dataset.v;row.querySelectorAll('[data-v]').forEach(x=>x.classList.toggle('on',x===sp))});
document.getElementById('mgrid').innerHTML=MSEC.map(k=>`<div class="pr"><span class="lab">${k}</span><div class="ch mg" data-s="${k}">${['off','lows','mids','highs','loud'].map(v=>`<span data-v="${v}"${MG[k]===v?' class="on"':''}>${v}</span>`).join('')}</div></div>`).join('');
document.getElementById('mgrid').addEventListener('click',e=>{const sp=e.target.closest('[data-v]');if(!sp)return;const row=sp.parentElement;MG[row.dataset.s]=sp.dataset.v;row.querySelectorAll('[data-v]').forEach(x=>x.classList.toggle('on',x===sp))});
choice('qual',v=>{quality=v;scale=1;qAuto=2;qT=performance.now()+3000});
choice('capk',v=>{capKind=+v;regenT=performance.now()});choice('treek',v=>{treeKind=+v;regenT=performance.now()});
cv.addEventListener('dblclick',fs);
let ready=false;
function init(){makeTextures();makeMeshes();makePrograms();buildFaders();setLook(0);setForm(0);paint();applyWorld();regenT=0;ready=true}
try{init()}catch(e){dead=true;document.getElementById('err').textContent='This browser could not start the 3D forest: '+e.message;console.error(e)}
window.GT={ff(sec,step=1/30){if(regenT){regenT=0;applyWorld()}for(let x=0;x<sec;x+=step)tick(step);updateChunks(CAM.pos[2],true);resize();for(let i=0;i<(GT.frames||5);i++)draw()},V,W,M,CAM,show,setLook,setForm,set paused(v){paused=v},set scale(v){scale=v},set quality(v){quality=v},set notaa(v){NOTAA=v},
 set cap(v){capKind=v;regenT=1},set tree(v){treeKind=v;regenT=1},rainbow(){rainbow=true;paint()},next:nextWater,nextLake,PMV,place:setPlace,nextPlace,nextLandmark,landmark,water:setWater,MG,regen(){applyWorld()},chunks,get lights(){return lightCount}};
requestAnimationFrame(loop);
