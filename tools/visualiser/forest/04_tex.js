// ---------------------------------------------------------------- texture maps, painted once at start-up: colour + height, then bump + roughness + crevice shade
const TEXN=1024,CUTN=512,NMAT=7,NCUT=7;
const TG=`uniform int uLayer;out vec4 o;
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
vec2 h22(vec2 p){vec3 q=fract(vec3(p.xyx)*vec3(.1031,.1030,.0973));q+=dot(q,q.yzx+33.33);return fract((q.xx+q.yz)*q.zy);}
float pn(vec2 p,vec2 per,float sd){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);
 float a=h21(mod(i,per)+sd),b=h21(mod(i+vec2(1,0),per)+sd),c=h21(mod(i+vec2(0,1),per)+sd),d=h21(mod(i+vec2(1,1),per)+sd);return mix(mix(a,b,f.x),mix(c,d,f.x),f.y);}
float pf(vec2 uv,vec2 per,int oct,float sd){float a=.5,r=0.,n=0.;for(int k=0;k<oct;k++){r+=a*pn(uv*per,per,sd+float(k)*13.);n+=a;a*=.5;per*=2.;}return r/n;}
vec3 pw(vec2 uv,vec2 per,float sd){vec2 p=uv*per,i=floor(p),f=fract(p);float d1=9.,d2=9.,id=0.;
 for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){vec2 o2=vec2(x,y),c=mod(i+o2,per);vec2 r=o2+h22(c+sd)*.9+.05-f;float d=dot(r,r);if(d<d1){d2=d1;d1=d;id=h21(c+sd+3.7);}else if(d<d2)d2=d;}
 return vec3(sqrt(d1),sqrt(d2),id);}
mat2 rot(float a){float c=cos(a),s=sin(a);return mat2(c,-s,s,c);}
// a pointed leaf lying along +x from the origin; >0 inside
float leaf(vec2 q,float len,float wid){float t=q.x/len;if(t<=0.||t>=1.)return -1.;return wid*pow(4.*t*(1.-t),.75)*(1.25-.5*t)-abs(q.y);}
`;
const TEX_A=TG+`
vec4 moss(vec2 uv){float lump=pf(uv,vec2(6.),4,1.);vec3 w1=pw(uv,vec2(26.),2.),w2=pw(uv,vec2(64.),3.),w3=pw(uv,vec2(150.),4.);
 float tuft=1.-smoothstep(0.,.8,w1.x),fine=1.-smoothstep(0.,.85,w2.x),tiny=1.-smoothstep(0.,.9,w3.x);
 float h=lump*.4+tuft*.28*(.4+lump)+fine*.2+tiny*.12;float g=pf(uv,vec2(11.),3,5.);
 vec3 c=mix(vec3(.035,.075,.02),vec3(.13,.27,.055),smoothstep(.15,.8,h));c=mix(c,vec3(.34,.43,.10),smoothstep(.6,.95,h)*(.35+.65*g));
 c*=.75+.5*w1.z;c=mix(c,vec3(.07,.19,.11),smoothstep(.5,.8,g)*.45);c*=.5+.5*smoothstep(0.,.55,fine)*(.6+.4*tiny);return vec4(c,h);}
vec4 litter(vec2 uv){float sn=pf(uv,vec2(40.),4,9.);vec3 col=vec3(.07,.05,.035)*(.5+.9*sn);float hgt=sn*.16;
 for(int L=0;L<8;L++){float per=6.+float(L)*2.;float sd=float(L)*31.;vec2 p=uv*per,i=floor(p),f=fract(p);
  for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){vec2 o2=vec2(x,y),c=mod(i+o2,vec2(per));if(h21(c+sd+9.1)<.22)continue;
   vec2 q=rot(h21(c+sd+2.3)*6.283)*(f-o2-h22(c+sd));float len=.45+.45*h21(c+sd+4.4),wid=len*(.13+.17*h21(c+sd+5.5));q.x+=len*.5;
   float d=leaf(q,len,wid);if(d<=0.)continue;float e=smoothstep(0.,.035,d);
   float lh=.2+float(L)*.085+.1*e+.05*h21(c+sd+6.6)+.05*pn(uv*30.,vec2(30.),sd);
   if(lh>hgt){float k=h21(c+sd+7.7);vec3 lc=k<.3?vec3(.30,.17,.07):k<.55?vec3(.42,.27,.09):k<.75?vec3(.20,.10,.05):k<.9?vec3(.46,.21,.06):vec3(.33,.31,.10);
    lc*=.5+.5*h21(c+sd+8.8);lc=mix(lc,vec3(dot(lc,vec3(.33))),.25);float rib=smoothstep(.014,0.,abs(q.y));float vn=smoothstep(.25,0.,abs(fract((q.x-abs(q.y)*1.4)*14.)-.5))*smoothstep(0.,.04,abs(q.y));
    lc=mix(lc,lc*.5,rib);lc*=1.-.18*vn;lc*=.7+.3*e;lc*=.85+.3*pn(uv*220.,vec2(220.),3.);col=lc;hgt=lh-rib*.035-vn*.01;}}}
 return vec4(col,clamp(hgt,0.,1.));}
vec4 soil(vec2 uv){float n=pf(uv,vec2(9.),5,21.),g=pf(uv,vec2(110.),3,22.);vec3 w=pw(uv,vec2(20.),23.),w2=pw(uv,vec2(55.),24.);
 float peb=(1.-smoothstep(0.,.42,w.x))*step(.86,w.z)+(1.-smoothstep(0.,.4,w2.x))*step(.93,w2.z)*.5;float h=n*.45+g*.18+peb*.4;
 vec3 c=mix(vec3(.045,.033,.025),vec3(.15,.105,.07),n)*(.6+.7*g);vec3 pc=mix(vec3(.20,.20,.20),vec3(.34,.29,.22),fract(w.z*7.3))*(.55+.7*g);c=mix(c,pc,smoothstep(.05,.3,peb));
 float tw=smoothstep(.02,0.,abs(pf(uv,vec2(7.),2,27.)-.5))*step(.5,pf(uv,vec2(3.),2,28.));c=mix(c,vec3(.17,.11,.06),tw*.8);return vec4(c,clamp(h+tw*.15,0.,1.));}
vec4 bark(vec2 uv){float wob=pf(uv,vec2(4.),3,31.);vec2 q=vec2(uv.x+(wob-.5)*.1,uv.y);
 float f1=abs(pf(q,vec2(12.,2.),4,32.)-.5)*2.,f2=abs(pf(q,vec2(28.,5.),3,33.)-.5)*2.;vec3 w=pw(q,vec2(9.,3.),36.);
 float h=smoothstep(.02,.38,f1)*.55+smoothstep(0.,.5,f2)*.22+smoothstep(.02,.2,w.y-w.x)*.15+pf(uv,vec2(70.),2,34.)*.1;
 vec3 c=mix(vec3(.022,.018,.015),vec3(.21,.165,.12),h*h);c*=.75+.5*pf(uv,vec2(5.,3.),3,35.);c=mix(c,vec3(.25,.24,.2),smoothstep(.75,.95,h)*.35);return vec4(c,h);}
vec4 rock(vec2 uv){float n=pf(uv,vec2(5.),6,41.),r=1.-abs(pf(uv,vec2(8.),5,42.)-.5)*2.;vec3 w=pw(uv,vec2(7.),43.);float crack=smoothstep(.06,0.,w.y-w.x);
 float h=n*.5+r*.35+pf(uv,vec2(90.),2,44.)*.12-crack*.3;vec3 c=mix(vec3(.10,.10,.11),vec3(.33,.32,.30),n)*(.7+.5*pf(uv,vec2(60.),3,45.));
 float li=smoothstep(.62,.72,pf(uv,vec2(9.),4,46.));c=mix(c,vec3(.36,.40,.28),li*.6);float li2=smoothstep(.7,.76,pf(uv,vec2(13.),3,47.));c=mix(c,vec3(.45,.30,.10),li2*.5);c*=1.-crack*.7;return vec4(c,clamp(h,0.,1.));}
vec4 capskin(vec2 uv){float fib=pf(uv,vec2(90.,5.),3,51.),n=pf(uv,vec2(14.),4,52.);vec3 w=pw(uv,vec2(40.,26.),53.);float h=fib*.35+n*.4+(1.-smoothstep(0.,.6,w.x))*.2;
 vec3 c=vec3(.86,.84,.80)*(.72+.2*fib+.14*n);return vec4(c,h);}
vec4 stemskin(vec2 uv){float fib=pf(uv,vec2(70.,3.),4,61.),n=pf(uv,vec2(10.,6.),3,62.);float h=fib*.6+n*.3;vec3 c=mix(vec3(.50,.45,.36),vec3(.86,.82,.72),fib*.7+n*.3);
 c*=1.-.35*smoothstep(.62,.8,pf(uv,vec2(16.,8.),3,63.));return vec4(c,h);}
void main(){vec2 uv=gl_FragCoord.xy/float(${TEXN});
 o=uLayer==0?moss(uv):uLayer==1?litter(uv):uLayer==2?soil(uv):uLayer==3?bark(uv):uLayer==4?rock(uv):uLayer==5?capskin(uv):stemskin(uv);o.rgb=sqrt(max(o.rgb,0.));}`;
const TEX_N=`uniform sampler2DArray uA;uniform int uLayer;out vec4 o;
float H(ivec2 p){return texelFetch(uA,ivec3(p&${TEXN-1},uLayer),0).a;}
void main(){ivec2 p=ivec2(gl_FragCoord.xy);float st=uLayer==0?5.:uLayer==1?4.:uLayer==2?4.5:uLayer==3?7.:uLayer==4?6.:uLayer==5?1.6:3.;
 float dx=(H(p+ivec2(1,0))-H(p-ivec2(1,0)))+.5*(H(p+ivec2(2,0))-H(p-ivec2(2,0))),dy=(H(p+ivec2(0,1))-H(p-ivec2(0,1)))+.5*(H(p+ivec2(0,2))-H(p-ivec2(0,2)));
 vec3 n=normalize(vec3(-dx*st,-dy*st,1.));float h=H(p),av=0.;for(int k=0;k<12;k++){float a=float(k)*2.4,r=2.+float(k)*1.3;av+=H(p+ivec2(cos(a)*r,sin(a)*r));}av/=12.;
 float ao=clamp(1.-(av-h)*(uLayer==3?3.5:2.6),.25,1.);float ro=uLayer==0?.92:uLayer==1?.72-.2*h:uLayer==2?.85:uLayer==3?.9:uLayer==4?.7:uLayer==5?.42:.7;o=vec4(n.xy*.5+.5,ro,ao);}`;
const TEX_C=TG+`
vec4 over(vec4 d,vec3 c,float a){a=clamp(a,0.,1.);return vec4(mix(d.rgb,c,a),max(d.a,a));}
#define AA(d) smoothstep(0.,.012,d)
vec4 sprig(vec2 uv,float round_,float lob){vec4 r=vec4(.10,.16,.05,0.);r=over(r,vec3(.10,.07,.04),smoothstep(.012,.006,abs(uv.x-.5+.03*sin(uv.y*7.)))*step(uv.y,.9));
 for(int k=0;k<11;k++){float fk=float(k),sd=mod(fk,2.)*2.-1.,y=.06+fk*.078;vec2 b=vec2(.5-.03*sin(y*7.),y);float a=sd*(1.05-.45*y+.25*h21(vec2(fk,3.)))+1.5708*(1.-sd)*0.;
  vec2 q=rot(1.5708-sd*(.95-.4*y))*(uv-b);float len=(.30+.1*h21(vec2(fk,7.)))*(1.-.35*y)*mix(1.,.8,round_),wid=len*mix(.26,.42,round_);
  float d=leaf(q,len,wid*(1.+lob*.45*sin(q.x/len*19.)));d-=.004*abs(sin(q.x*230.))*(1.-lob);if(d>0.){float rib=smoothstep(.008,.002,abs(q.y));float vn=smoothstep(.3,0.,abs(fract((q.x-abs(q.y)*1.2)*22.)-.5))*smoothstep(.004,.02,abs(q.y));
   vec3 c=mix(vec3(.05,.16,.035),vec3(.16,.34,.07),h21(vec2(fk,9.)))*(.8+.3*d/wid);c=mix(c,vec3(.25,.42,.14),rib*.7);c*=1.-.24*vn;c*=.82+.18*smoothstep(0.,.02,d);c=mix(c,c*vec3(1.25,1.,.55),step(.82,h21(vec2(fk,13.)))*.6);r=over(r,c,AA(d));}}
 {vec2 q=rot(1.5708)*(uv-vec2(.5,.84));float d=leaf(q,.16,.05);if(d>0.)r=over(r,vec3(.12,.30,.06),AA(d));}return r;}
// a spray: a stem with side twigs, each carrying small leaves to both sides and one at its tip
vec4 spray(vec2 uv,float round_,float lob){vec4 r=vec4(.10,.16,.05,0.);
 for(int j=0;j<7;j++){float fj=float(j),sj=mod(fj,2.)*2.-1.,an=1.5708,tl=.9;vec2 o=vec2(.5,0.);
  if(j>0){float y=.06+fj*.118;o=vec2(.5,y);an=1.5708-sj*(.85-.25*y+.2*h21(vec2(fj,1.)));tl=(.44-.2*y)*(.85+.3*h21(vec2(fj,2.)));}
  vec2 p=rot(an)*(uv-o);float cv=j>0?.12*sj*sin(fj*3.):0.;p.y-=cv*p.x*p.x;
  r=over(r,vec3(.10,.07,.04),smoothstep(j==0?.008:.005,.002,abs(p.y))*step(0.,p.x)*step(p.x,tl));
  for(int k=0;k<10;k++){float fk=float(k),sk=mod(fk,2.)*2.-1.,x=j==0?tl*(.5+.07*fk):tl*(.1+.1*fk),id=fj*11.+fk;bool tip=k==9;if(tip)x=tl;else if(x>tl-.02)continue;
   float la=tip?0.:sk*(1.-.3*x/tl+.3*h21(vec2(id,3.)));vec2 q=rot(la)*(p-vec2(x,0.));float len=(.11+.045*h21(vec2(id,7.)))*mix(1.,.85,round_),wid=len*mix(.3,.46,round_);
   float d=leaf(q,len,wid*(1.+lob*.45*sin(q.x/len*19.)));d-=.0025*abs(sin(q.x*420.))*(1.-lob);
   if(d>0.){float rib=smoothstep(.004,.001,abs(q.y)),vn=smoothstep(.3,0.,abs(fract((q.x-abs(q.y)*1.2)*55.)-.5))*smoothstep(.002,.01,abs(q.y));
    vec3 c=mix(vec3(.05,.16,.035),vec3(.16,.34,.07),h21(vec2(id,9.)))*(.8+.3*d/wid);c=mix(c,vec3(.25,.42,.14),rib*.7);c*=1.-.24*vn;c*=.82+.18*smoothstep(0.,.01,d);
    c=mix(c,c*vec3(1.25,1.,.55),step(.85,h21(vec2(id,13.)))*.6);r=over(r,c,smoothstep(0.,.006,d));}}}
 return r;}
vec4 bough(vec2 uv){vec4 r=vec4(.03,.09,.05,0.);float s=uv.x-.5,ax=abs(s);float w=.44*(1.-pow(uv.y,1.6))*smoothstep(0.,.08,uv.y)+.02;
 r=over(r,vec3(.09,.06,.035),smoothstep(.014,.007,ax)*step(uv.y,.97));
 for(int j=0;j<2;j++){float fr=j==0?52.:83.;float a=uv.y-ax*(j==0?.75:.5);float st=abs(fract(a*fr+h21(vec2(floor(a*fr),float(j)))*.3)-.5);float id=floor(a*fr);
  float ln=w*(.65+.35*h21(vec2(id,float(j)+2.)));float m=smoothstep(.2,.1,st)*smoothstep(ln,ln-.03,ax)*step(.004,ax);
  // side twigs carry needles too
  vec3 c=mix(vec3(.02,.08,.045),vec3(.06,.2,.10),h21(vec2(id,5.)))*(.7+.6*ax/w);r=over(r,c,m);}
 return r;}
vec4 frond(vec2 uv){vec4 r=vec4(.08,.2,.05,0.);r=over(r,vec3(.14,.2,.06),smoothstep(.009,.004,abs(uv.x-.5))*step(uv.y,.985));
 for(int k=0;k<34;k++){float fk=float(k),sd=mod(fk,2.)*2.-1.,y=.03+floor(fk*.5)*.056+ (sd>0.?0.:.02);if(y>.97)continue;
  float len=.47*pow(1.-y,.62)*smoothstep(-.02,.16,y);vec2 q=rot(1.5708-sd*(1.25-.35*y))*(uv-vec2(.5,y));float wid=.022+len*.07;
  float d=leaf(q,len,wid);float ser=.006*abs(sin(q.x*190.));d-=ser;if(d>0.){vec3 c=mix(vec3(.05,.17,.04),vec3(.14,.36,.08),.5+.5*sin(fk*2.3))*(.75+.4*q.x/max(len,.01));
   c=mix(c,vec3(.2,.4,.12),smoothstep(.006,.001,abs(q.y))*.6);r=over(r,c,AA(d));}}
 return r;}
// a hanging birch twig: small pointed leaves on stalks, to both sides
vec4 birch(vec2 uv){vec4 r=vec4(.12,.2,.06,0.);float sx=.5+.035*sin(uv.y*9.);r=over(r,vec3(.09,.06,.045),smoothstep(.009,.004,abs(uv.x-sx))*step(uv.y,.94));
 for(int k=0;k<15;k++){float fk=float(k),sd=mod(fk,2.)*2.-1.,y=.05+fk*.06;vec2 b=vec2(.5+.035*sin(y*9.),y);float an=1.5708-sd*(1.05-.3*y+.3*h21(vec2(fk,3.)));
  vec2 q=rot(an)*(uv-b);float st=.07+.03*h21(vec2(fk,5.));r=over(r,vec3(.1,.09,.04),smoothstep(.005,.002,abs(q.y))*step(0.,q.x)*step(q.x,st));q.x-=st;
  float len=(.17+.05*h21(vec2(fk,7.)))*(1.-.3*y),t=clamp(q.x/len,0.,1.),wid=len*.62*pow(sin(3.1416*pow(t,.6)),1.)*(1.-.35*t);float d=(q.x>0.&&q.x<len)?wid-abs(q.y)-.004*abs(sin(q.x*300.)):-1.;
  if(d>0.){vec3 c=mix(vec3(.08,.2,.04),vec3(.2,.38,.08),h21(vec2(fk,9.)));c=mix(c,vec3(.3,.45,.15),smoothstep(.006,.001,abs(q.y))*.6);c*=1.-.2*smoothstep(.3,0.,abs(fract((q.x-abs(q.y))*40.)-.5))*smoothstep(.004,.015,abs(q.y));
   c=mix(c,vec3(.5,.42,.1),step(.85,h21(vec2(fk,13.)))*.6);r=over(r,c,AA(d));}}
 return r;}
vec4 flower(vec2 uv){vec4 r=vec4(.9,.9,.9,0.);vec2 p=uv-.5;for(int k=0;k<6;k++){vec2 q=rot(-float(k)*1.0472-.3)*p;float d=leaf(q+vec2(.02,0.),.46,.13);
  if(d>0.){vec3 c=vec3(1.)*(.72+.28*smoothstep(0.,.4,q.x));c*=1.-.25*smoothstep(.012,0.,abs(q.y));r=over(r,c,AA(d));}}
 r=over(r,vec3(1.,.8,.25),smoothstep(.075,.06,length(p)));return r;}
void main(){vec2 uv=gl_FragCoord.xy/float(${CUTN});o=uLayer==0?spray(uv,0.,0.):uLayer==1?bough(uv):uLayer==2?frond(uv):uLayer==3?sprig(uv,1.,0.):uLayer==4?flower(uv):uLayer==5?birch(uv):spray(uv,.55,1.);o.rgb=sqrt(max(o.rgb,0.));}`;
let texA,texN,texC;
function arrayTex(n,layers){const t=gl.createTexture();gl.bindTexture(gl.TEXTURE_2D_ARRAY,t);gl.texStorage3D(gl.TEXTURE_2D_ARRAY,Math.floor(Math.log2(n))+1,gl.RGBA8,n,n,layers);
 gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
 if(ANISO)gl.texParameterf(gl.TEXTURE_2D_ARRAY,ANISO.TEXTURE_MAX_ANISOTROPY_EXT,Math.min(8,gl.getParameter(ANISO.MAX_TEXTURE_MAX_ANISOTROPY_EXT)));return t}
function paintLayers(pr,t,n,layers,U){const f=gl.createFramebuffer();gl.bindFramebuffer(gl.FRAMEBUFFER,f);gl.viewport(0,0,n,n);gl.disable(gl.DEPTH_TEST);gl.disable(gl.BLEND);
 for(let i=0;i<layers;i++){gl.framebufferTextureLayer(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0,t,0,i);use(pr,Object.assign({uLayer:i},U));fsq()}
 gl.bindFramebuffer(gl.FRAMEBUFFER,null);gl.deleteFramebuffer(f);gl.bindTexture(gl.TEXTURE_2D_ARRAY,t);gl.generateMipmap(gl.TEXTURE_2D_ARRAY)}
function makeTextures(){texA=arrayTex(TEXN,NMAT);texN=arrayTex(TEXN,NMAT);texC=arrayTex(CUTN,NCUT);
 paintLayers(prog(FSV,TEX_A),texA,TEXN,NMAT);paintLayers(prog(FSV,TEX_N),texN,TEXN,NMAT,{uA:texA});paintLayers(prog(FSV,TEX_C),texC,CUTN,NCUT);
 gl.bindTexture(gl.TEXTURE_2D_ARRAY,texC);gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_WRAP_S,gl.CLAMP_TO_EDGE);gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_WRAP_T,gl.CLAMP_TO_EDGE)}
