// Made by tools/visualiser/forest/bake.js from the forest mockup. Do not edit by hand.
namespace ForestShaders
{
static const char* const FSV =
R"GLSL(#version 330 core
void main(){vec2 p=vec2(gl_VertexID&1,gl_VertexID>>1)*2.;gl_Position=vec4(p*2.-1.,0,1);}
)GLSL";

static const char* const TG =
R"GLSL(#version 330 core
uniform int uLayer;out vec4 o;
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

)GLSL";

static const char* const TEX_A =
R"GLSL(#version 330 core
uniform int uLayer;out vec4 o;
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
void main(){vec2 uv=gl_FragCoord.xy/float(1024);
 o=uLayer==0?moss(uv):uLayer==1?litter(uv):uLayer==2?soil(uv):uLayer==3?bark(uv):uLayer==4?rock(uv):uLayer==5?capskin(uv):stemskin(uv);o.rgb=sqrt(max(o.rgb,0.));}
)GLSL";

static const char* const TEX_N =
R"GLSL(#version 330 core
uniform sampler2DArray uA;uniform int uLayer;out vec4 o;
float H(ivec2 p){return texelFetch(uA,ivec3(p&1023,uLayer),0).a;}
void main(){ivec2 p=ivec2(gl_FragCoord.xy);float st=uLayer==0?5.:uLayer==1?4.:uLayer==2?4.5:uLayer==3?7.:uLayer==4?6.:uLayer==5?1.6:3.;
 float dx=(H(p+ivec2(1,0))-H(p-ivec2(1,0)))+.5*(H(p+ivec2(2,0))-H(p-ivec2(2,0))),dy=(H(p+ivec2(0,1))-H(p-ivec2(0,1)))+.5*(H(p+ivec2(0,2))-H(p-ivec2(0,2)));
 vec3 n=normalize(vec3(-dx*st,-dy*st,1.));float h=H(p),av=0.;for(int k=0;k<12;k++){float a=float(k)*2.4,r=2.+float(k)*1.3;av+=H(p+ivec2(cos(a)*r,sin(a)*r));}av/=12.;
 float ao=clamp(1.-(av-h)*(uLayer==3?3.5:2.6),.25,1.);float ro=uLayer==0?.92:uLayer==1?.72-.2*h:uLayer==2?.85:uLayer==3?.9:uLayer==4?.7:uLayer==5?.42:.7;o=vec4(n.xy*.5+.5,ro,ao);}
)GLSL";

static const char* const TEX_C =
R"GLSL(#version 330 core
uniform int uLayer;out vec4 o;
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
void main(){vec2 uv=gl_FragCoord.xy/float(512);o=uLayer==0?spray(uv,0.,0.):uLayer==1?bough(uv):uLayer==2?frond(uv):uLayer==3?sprig(uv,1.,0.):uLayer==4?flower(uv):uLayer==5?birch(uv):spray(uv,.55,1.);o.rgb=sqrt(max(o.rgb,0.));}
)GLSL";

static const char* const COMMON =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}

)GLSL";

static const char* const OBJ_VS =
R"GLSL(#version 330 core
in vec3 aP,aN;in vec2 aUV;in vec4 aE,iA,iB,iC;
uniform mat4 uVP;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform float uT,uDens,uSway,uTerrain,uFly,uStartle;uniform vec3 uCam;uniform float uFar,uZMax,uCull,uRad,uH;uniform vec4 uPlA,uPlB,uPlC;
out vec3 vW,vN;out vec2 vUV;out vec4 vE,vI;out float vH;
float hq(float n){return fract(sin(n*127.1)*43758.5453);}
vec3 dform(float m,float i,float N){float k=i*N,th=k*2.39996;const float R=9.;   // the shapes a drone display flies: a globe, a sunflower disc, three nested flowers, a double helix
 if(m<.5){float cp=1.-2.*i,sp=sqrt(max(0.,1.-cp*cp));return R*.85*vec3(sp*cos(th),cp,sp*sin(th));}
 if(m<1.5){float r=R*sqrt(i);return vec3(r*cos(th),r*sin(th),0.);}
 if(m<2.5){float t=i*18.8496,r=R*(1.-.3*floor(i*3.))*(.3+.7*abs(cos(2.5*t)));return vec3(r*cos(t),r*sin(t),0.);}
 float a=i*31.4159+step(.5,fract(k*.5))*3.14159;return vec3(R*.38*cos(a),(i-.5)*R*1.9,R*.38*sin(a));}
// the big display over the clearing: a ringed planet, a mandala of nested flowers, a butterfly beating its wings, a spiral galaxy, a knot, a tall vase of rings
vec3 dbig(float m,float i,float N,float t){float k=i*N,th=k*2.39996;const float R=18.;
 if(m<.5){if(i<.55){float u=i/.55,cp=1.-2.*u,sp=sqrt(max(0.,1.-cp*cp));return R*.5*vec3(sp*cos(th),cp,sp*sin(th));}float u=(i-.55)/.45,rg=floor(u*3.),a=fract(u*3.)*6.28318+t*.25*(1.+rg*.3),r=R*(.68+.13*rg);vec3 q=vec3(r*cos(a),0.,r*sin(a));float tl=.42;return vec3(q.x,q.z*sin(tl)*-1.,q.z*cos(tl));}
 if(m<1.5){float rg=floor(i*6.),u=fract(i*6.),a=u*6.28318+rg*.52+t*.06*(mod(rg,2.)*2.-1.),pk=3.+rg*2.,r=R*(.16+.15*rg)*(.62+.38*abs(cos(pk*.5*a)));return vec3(r*cos(a),r*sin(a),sin(a*pk)*.6);}
 if(m<2.5){float ly=floor(i*4.),a=fract(i*4.)*6.28318,r=(exp(sin(a))-2.*cos(4.*a)+pow(sin((2.*a-3.14159)/24.),5.))*R*.3*(1.-.2*ly);float x=r*sin(a),y=r*cos(a)-R*.1,fl=.75*sin(t*1.3);return vec3(x*cos(fl),y,abs(x)*sin(fl));}
 if(m<3.5){float r=R*sqrt(i),arm=floor(fract(k*.3333)*3.),a=arm*2.0944+r*.21+t*.12+(fract(k*.618)-.5)*(.9-.6*i);vec3 q=vec3(r*cos(a),(fract(k*.377)-.5)*2.5*(1.-i),r*sin(a));float tl=.95;return vec3(q.x,q.y*cos(tl)+q.z*sin(tl),q.z*cos(tl)-q.y*sin(tl));}
 if(m<4.5){float a=i*6.28318+t*.1,tu=k*.7854,cr=R*.5+R*.24*cos(3.*a),tb=R*.07;vec3 c=vec3(cr*cos(2.*a),R*.3*sin(3.*a),cr*sin(2.*a));return c+tb*vec3(cos(tu)*cos(2.*a),sin(tu),cos(tu)*sin(2.*a));}
 float y=(i-.5)*R*1.7,r=R*(.2+.5*pow(abs(sin(i*7.85+t*.15)),1.5)),a=th+t*.2;return vec3(r*cos(a),y,r*sin(a));}
void main(){vec3 w,n;vI=vec4(iB.z,iB.w,iC.y,iC.w);vE=aE;vUV=aUV;vH=aP.y*iA.w;
 if(uTerrain>.5){w=aP;n=aN;}else{
  if(iC.z>uDens||(uZMax>0.&&!(aE.x>28.5&&aE.x<29.5&&aE.y>=8.&&iC.w>.5)&&(iA.z-uCam.z>uZMax||iA.z-uCam.z<-34.))){gl_Position=vec4(2.,2.,2.,1.);return;}
  // wholly outside the view (left, right or behind): nothing more is worked out for it. The reach is taken generously: its size, its lean, its sway.
  if(uCull>.5&&uFly<.5&&!(aE.x>28.5&&aE.x<29.5&&aE.y>=5.)){float yw=iB.x>50.?abs(iB.x-200.):0.,rr=iA.w*(uRad*(max(1.,iB.y)+abs(iC.x)+yw)+abs(iC.x)*uH*uH)*1.15+3.;vec4 q4=vec4(iA.xyz-uO,1.);
   if(dot(uPlA,q4)<-rr||dot(uPlB,q4)<-rr||dot(uPlC,q4)<-rr){gl_Position=vec4(2.,2.,2.,1.);return;}}
  float sc=iA.w;if(uFar>0.){float dd=distance(iA.xz,uCam.xz);if(iC.z>uDens*(1.-smoothstep(uFar*.35,uFar,dd))){gl_Position=vec4(2.,2.,2.,1.);return;}}
  bool lf=aE.x>.5&&aE.x<1.5;float lr=fract(aE.y);
  if(lf&&lr>.4){float dl=distance(iA.xz,uCam.xz);if(uZMax>0.?lr>.66:lr>.5?dl>mix(16.,64.,(lr-.5)/.45):dl<mix(13.,46.,(lr-.4)*10.)){gl_Position=vec4(2.,2.,2.,1.);return;}}   // shadows are cast by the big cards and a third of the small leaves
  vec3 p=aP*vec3(iB.y,1.,iB.y)*sc;float yaw=iB.x;vec3 org=iA.xyz;
  if(uFly>.5&&(uFly<2.5||uFly>3.5)){float sd=iC.y*40.,tt=uT*(uFly>4.5?1.5:uFly>1.5?.55:.8),t2=tt+.06;
   vec3 f1=vec3(sin(tt*.31+sd)+.5*sin(tt*.83+sd*2.),.3*sin(tt*.47+sd*3.)+.15*sin(tt*1.9+sd),cos(tt*.27+sd*1.7)+.5*cos(tt*.71+sd));
   vec2 f2=vec2(sin(t2*.31+sd)+.5*sin(t2*.83+sd*2.),cos(t2*.27+sd*1.7)+.5*cos(t2*.71+sd));yaw=atan(f2.x-f1.x,f2.y-f1.z);
   if(uFly>3.5&&uFly<4.5){float kq=uT*.6+sd,k=floor(kq),fr=smoothstep(0.,.28,fract(kq));vec3 a=vec3(hq(k+sd)-.5,(hq(k*1.3+sd)-.5)*.3,hq(k*1.7+sd)-.5)*2.4,b=vec3(hq(k+1.+sd)-.5,(hq(k*1.3+1.3+sd)-.5)*.3,hq(k*1.7+1.7+sd)-.5)*2.4;f1=mix(a,b,fr);yaw=atan(b.x-a.x,b.z-a.z);}
   org+=f1*iC.x;if(uFly<4.5){float dC=distance(org,uCam);org+=(normalize(org-uCam)+vec3(0.,.7,0.))*smoothstep(3.6,1.,dC)*1.3;org.y+=uStartle*(uFly>1.5&&uFly<2.5?.45:.12)*fract(sd*.73);}
   float fa=uFly>3.5&&uFly<4.5?sin(uT*70.+sd)*.35:sin(uT*(uFly>4.5?13.:uFly>1.5?24.:12.)+sd*3.)*1.05+.25;p=vec3(aP.x*cos(fa),abs(aP.x)*sin(fa),aP.z)*sc;}
  else{if(aE.x>28.5&&aE.x<29.5&&aE.y>=7.){
    if(aE.y<8.){float sv=iC.y,cy=fract(uT*.011*(.7+.6*fract(sv*7.3))+sv*5.),hh=cy*iC.x,tl=.08*sin(uT*.5+sv*30.);org.y+=hh;org.xz+=vec2(sin(uT*.07+sv*40.),cos(uT*.05+sv*23.))*(1.+hh*.05)+vec2(.11,.05)*hh;p*=smoothstep(0.,.03,cy)*(1.-smoothstep(.88,1.,cy));p.xy=mat2(cos(tl),sin(tl),-sin(tl),cos(tl))*p.xy;}   // a paper lantern rises slowly, drifts off on the air, fades out high up and starts again
    else if(iC.w>.5){float ph=uT/17.,fa=mod(floor(ph),6.),fr=smoothstep(.72,1.,fract(ph)),ra=.45*sin(uT*.05);vec3 d=mix(dbig(fa,iC.y,iC.x,uT),dbig(mod(fa+1.,6.),iC.y,iC.x,uT),fr);d.xz=mat2(cos(ra),sin(ra),-sin(ra),cos(ra))*d.xz;org+=d+vec3(0.,.1*sin(uT*1.3+iC.y*90.),0.);}
    else{float ph=uT/13.,fa=mod(floor(ph),4.),fr=smoothstep(.68,1.,fract(ph)),ra=uT*.09;vec3 d=mix(dform(fa,iC.y,iC.x),dform(mod(fa+1.,4.),iC.y,iC.x),fr);d.xz=mat2(cos(ra),sin(ra),-sin(ra),cos(ra))*d.xz;org+=d+vec3(0.,.08*sin(uT*1.3+iC.y*90.),0.);}}   // a drone holds its place in the shape, flies to its place in the next, and the whole display turns slowly
   else if(aE.x>28.5&&aE.x<29.5&&aE.y>=5.&&aE.y<6.&&iC.x!=0.){float sv=iC.y*40.,nd=iC.x*.3*(.5+.5*sin(uT*.37+sv*1.7));p.xy=mat2(cos(nd),sin(nd),-sin(nd),cos(nd))*p.xy;yaw+=iC.x*sin(uT*.45+sv);}if(aE.x>27.5&&aE.x<28.5)p*=min(1.,1.15/sc);if(aE.x<.5){p*=mix(min(1.,1.2/sc),1.,smoothstep(.5,2.6,aP.y*sc));}if((aE.x>2.5&&aE.x<4.5)||(aE.x>17.5&&aE.x<18.5)){float a=atan(aP.z,aP.x),sd=iC.y*50.;p.xz*=.82+.4*fract(sd*.613);p.xz*=1.+(.025+.05*fract(sd*.37))*(sin(a*3.+sd)+.5*sin(a*5.+sd*1.7));}if(yaw>50.){p.x+=(yaw-200.)*aP.z*sc;p.y+=iC.x*aP.z*sc;yaw=0.;}else if(aE.x>22.5&&aE.x<23.5)p.y+=iC.x*aP.z*sc;else if(aE.x>23.5&&aE.x<25.5)p.y+=iC.x*aP.x*sc;else if(aE.x<22.5)p.x+=iC.x*aP.y*aP.y*sc;}
  if(uFly>2.5&&uFly<3.5){float ph=fract(uT*.11+iC.y*7.),hp=ph<.07?sin(ph/.07*3.14159):0.;hp=max(hp,uStartle*step(.55,fract(iC.y*31.))*.8);org.y+=hp*.25;org.xz+=vec2(cos(yaw),-sin(yaw))*hp*.06;}
  if(aE.x>20.5&&aE.x<21.5)org.y+=sin(uT*.9+iA.x*1.3+iA.z)*.03;
  float c=cos(yaw),s=sin(yaw);
  w=vec3(c*p.x+s*p.z,p.y,-s*p.x+c*p.z)+org;n=vec3(c*aN.x+s*aN.z,aN.y,-s*aN.x+c*aN.z);
  // wind in layers: the whole tree leans a little and slowly, boughs swing on their own time, leaves flutter fast and out of step
  float gust=.55+.45*sin(uT*.23+w.x*.05+w.z*.07);
  if(aE.x<1.5){float hh=aP.y*sc;w.xz+=uSway*gust*hh*hh*.00013*vec2(sin(uT*.41+iC.y*40.),cos(uT*.33+iC.y*23.));}
  float ph=uT*1.15+iC.y*40.+w.x*.6+w.z*.45;w.xz+=aE.z*uSway*.11*sc*(.6+.4*gust)*vec2(sin(ph)+.4*sin(ph*2.7),cos(ph*.83));
  if(lf){float fp=lr*211.;w+=aUV.y*uSway*gust*.022*sc*vec3(sin(uT*4.3+fp),sin(uT*5.9+fp*1.7),cos(uT*5.1+fp*2.3));}}
 vW=w;vN=n;gl_Position=uVP*vec4(w-uO,1.);}
)GLSL";

static const char* const SHADOW_FS =
R"GLSL(#version 330 core
in vec2 vUV;in vec4 vE;uniform sampler2DArray uC;uniform float uTerrain;void main(){if(uTerrain<.5){int part=int(vE.x+.5);if(part==1||part==9){if(texture(uC,vec3(vUV,floor(vE.y))).a<.4)discard;}if(part==12||(part==29&&vE.y>=5.&&vE.y<6.))discard;}}
)GLSL";

static const char* const FCL =
R"GLSL(#version 330 core
float fn2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y);}
float fn3(vec3 p){float z=floor(p.z),f=fract(p.z);f=f*f*(3.-2.*f);return mix(fn2(p.xy+z*17.31),fn2(p.xy+(z+1.)*17.31),f);}
uniform float uShow;   // over the laser pond: the mist churns, the air folds it over itself, and it comes in strong banks and weak gaps that drift through the beams
float fcl(vec3 p,float gy,float tm){float h=p.y-gy,s=uShow;vec2 q=p.xz*.06+vec2(tm*.011,tm*.006);
 if(s>0.){vec2 wq=q*1.7+h*.13;q+=s*.85*(vec2(fn2(wq+vec2(tm*.016,-tm*.011)),fn2(wq+vec2(7.3-tm*.014,tm*.018)))-.5);q+=s*.05*(vec2(fn2(wq*3.1+vec2(-tm*.04,tm*.03)),fn2(wq*3.1+vec2(3.1+tm*.033,tm*.042)))-.5);}
 float pt=1.;if(s>0.){float pa=fn2(q*1.1+vec2(-tm*.022,tm*.016)+h*.2+11.),pb=fn2(q*2.4+vec2(tm*.028,-tm*.022)+h*.4+3.);pt=mix(1.,.45+1.2*smoothstep(.15,.85,pa*.75+pb*.25),s);}
 float a=fn2(q+h*.09),b=fn2(q*2.6-vec2(tm*.017,-tm*.01)+h*.21+5.3),c=fn2(q*6.5+vec2(tm*.03,0.)+h*.5);return smoothstep(.47-.13*s,.74+.03*s,a*.62+b*.3+c*(.16-.08*s))*pt*exp(-max(h-3.,0.)*.15)*smoothstep(-1.5,.3,h);}

)GLSL";

static const char* const GB_HEAD =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
in vec3 vW,vN;in vec2 vUV;in vec4 vE,vI;in float vH;
layout(location=0) out vec4 o0;layout(location=1) out vec4 o1;layout(location=2) out vec4 o2;
uniform sampler2DArray uA,uN,uC;uniform vec3 uCam;uniform float uT;
vec3 bump(vec3 N,vec2 nxy,vec3 p,vec2 uv,float k){vec3 dp1=dFdx(p),dp2=dFdy(p);vec2 d1=dFdx(uv),d2=dFdy(uv);vec3 a=cross(dp2,N),b=cross(N,dp1);vec3 T=a*d1.x+b*d2.x,B=a*d1.y+b*d2.y;
 float im=inversesqrt(max(dot(T,T),dot(B,B))+1e-20);vec2 n=(nxy*2.-1.)*k;return normalize(T*im*n.x+B*im*n.y+N*sqrt(max(.08,1.-dot(n,n))));}

)GLSL";

static const char* const OBJ_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
in vec3 vW,vN;in vec2 vUV;in vec4 vE,vI;in float vH;
layout(location=0) out vec4 o0;layout(location=1) out vec4 o1;layout(location=2) out vec4 o2;
uniform sampler2DArray uA,uN,uC;uniform vec3 uCam;uniform float uT;
vec3 bump(vec3 N,vec2 nxy,vec3 p,vec2 uv,float k){vec3 dp1=dFdx(p),dp2=dFdy(p);vec2 d1=dFdx(uv),d2=dFdy(uv);vec3 a=cross(dp2,N),b=cross(N,dp1);vec3 T=a*d1.x+b*d2.x,B=a*d1.y+b*d2.y;
 float im=inversesqrt(max(dot(T,T),dot(B,B))+1e-20);vec2 n=(nxy*2.-1.)*k;return normalize(T*im*n.x+B*im*n.y+N*sqrt(max(.08,1.-dot(n,n))));}
float fn2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y);}
float fn3(vec3 p){float z=floor(p.z),f=fract(p.z);f=f*f*(3.-2.*f);return mix(fn2(p.xy+z*17.31),fn2(p.xy+(z+1.)*17.31),f);}
uniform float uShow;   // over the laser pond: the mist churns, the air folds it over itself, and it comes in strong banks and weak gaps that drift through the beams
float fcl(vec3 p,float gy,float tm){float h=p.y-gy,s=uShow;vec2 q=p.xz*.06+vec2(tm*.011,tm*.006);
 if(s>0.){vec2 wq=q*1.7+h*.13;q+=s*.85*(vec2(fn2(wq+vec2(tm*.016,-tm*.011)),fn2(wq+vec2(7.3-tm*.014,tm*.018)))-.5);q+=s*.05*(vec2(fn2(wq*3.1+vec2(-tm*.04,tm*.03)),fn2(wq*3.1+vec2(3.1+tm*.033,tm*.042)))-.5);}
 float pt=1.;if(s>0.){float pa=fn2(q*1.1+vec2(-tm*.022,tm*.016)+h*.2+11.),pb=fn2(q*2.4+vec2(tm*.028,-tm*.022)+h*.4+3.);pt=mix(1.,.45+1.2*smoothstep(.15,.85,pa*.75+pb*.25),s);}
 float a=fn2(q+h*.09),b=fn2(q*2.6-vec2(tm*.017,-tm*.01)+h*.21+5.3),c=fn2(q*6.5+vec2(tm*.03,0.)+h*.5);return smoothstep(.47-.13*s,.74+.03*s,a*.62+b*.3+c*(.16-.08*s))*pt*exp(-max(h-3.,0.)*.15)*smoothstep(-1.5,.3,h);}
uniform float uFestY,uTwA,uTwB;uniform float uCapDark,uGill,uRim,uSpots,uCapGlow,uWaveAmt,uMoss,uFlowerGlow,uEmber,uLantern,uCreat,uGGrass,uRoots,uIvy,uVines,uVineCol,uDew;uniform vec4 uMus;uniform vec2 uWv[4];
uniform vec2 uSk[24];uniform vec4 uPu,uPM;uniform float uPE,uBeat;
float pulseF(float mode,float dc,vec2 xz){if(mode<.5)return 1.;
 if(mode<1.5){float b=.5+.5*sin(uT*uPu.x+xz.x*.17+xz.y*.13);return 1.-uPu.y*b;}
 if(mode<2.5)return uPu.z+(1.5-uPu.z)*uBeat;
 float s=0.;for(int i=0;i<24;i++){float f=uSk[i].x-dc;s=max(s,smoothstep(-2.,0.,f)*exp(-max(f,0.)/uPu.w)*uSk[i].y);}
 return uPu.z+(1.6-uPu.z)*s;}
void main(){int part=int(vE.x+.5);vec3 N=normalize(vN);vec3 alb=vec3(.5),emi=vec3(0.);float rough=.8,ao=vE.w,trans=0.;
 vec3 gc=vI.x>7.5?hsv(fract(vI.x),.9,1.):pal(vI.x);float wv=0.;float dc=distance(vW.xz,uCam.xz);for(int i=0;i<4;i++){float wq=(dc-uWv[i].x)*.16;wv+=uWv[i].y*exp(-wq*wq);}
 float p0=pulseF(uPM.x,dc,vW.xz),p1=pulseF(uPM.y,dc,vW.xz),p2=pulseF(uPM.z,dc,vW.xz),p3=pulseF(uPM.w,dc,vW.xz);float glow=vI.y*(1.+.07*sin(uT*.45+vI.z*40.)+uWaveAmt*wv)*p0;float emb=step(fract(vI.z*7.31),.4)*uEmber*pulseF(uPE,dc,vW.xz);
 if(part==0||part==27){if(part==27){float hy=vUV.y/.51,hu=abs(vUV.x/3.-.5),hc=clamp(hy,0.,1.);if(hy<1.&&hu<.1*sqrt(1.-hc*hc)*(1.+.25*sin(vUV.y*37.)))discard;}vec4 a=texture(uA,vec3(vUV,3.)),n=texture(uN,vec3(vUV,3.));alb=a.rgb*a.rgb*vI.w;vec3 Ng=N;N=bump(N,n.xy,vW,vUV,1.7);rough=n.z;ao*=n.w*n.w;
  if(abs(vI.x-9.)<.3){float tv=fract(vI.z*7.31),tw=fract(vI.z*3.77);vec2 fu=vUV*vec2(1.6+tv*1.6,.22+tw*.12)+vI.z*5.;vec4 a2=texture(uA,vec3(fu,3.)),n2=texture(uN,vec3(fu,3.));float fib=texture(uA,vec3(vUV*vec2(11.,.9)+vI.z*3.,3.)).a,hh=a2.a;
   vec3 rc=mix(vec3(.34,.13,.07),vec3(.2,.15,.115),tv)*(.7+.6*tw);alb=mix(rc*.12,rc,smoothstep(.15,.75,hh))*(.72+.5*fib)*(.7+.6*a.a)*vI.w;N=bump(Ng,mix(n.xy,n2.xy,.7),vW,vUV,3.4);ao*=mix(.4,1.,smoothstep(.1,.6,hh));rough=.92;}   // the tall boardwalk trees: deep, long furrows and fibres, red-brown to grey-brown from tree to tree
  {vec2 kq=vec2(vUV.x*.9,vUV.y*4.+vI.z*7.),ki=floor(kq),kf=fract(kq)-.5;if(h21(ki+vI.z*31.)>.7){vec2 kd=(kf-(vec2(h21(ki+3.),h21(ki+7.))-.5)*.5)*vec2(1.,1.2);float kr=length(kd),ks=.07+.07*h21(ki+11.),core=1.-smoothstep(ks*.35,ks*.6,kr),ring=smoothstep(ks*2.2,ks,kr)*(1.-core);
    alb*=mix(1.,.3,core)*(1.+.3*ring*sin(kr/ks*20.));ao*=1.-.55*core;N=normalize(N+Ng*ring*.6);rough=mix(rough,.95,core);}}
  float foot=1.-smoothstep(-.1,1.5,vH);alb*=1.-.45*foot;ao*=1.-.3*foot;
  vec4 ms=texture(uA,vec3(vW.xz*.6+vW.y*.37,0.));float m=smoothstep(.55,.85,ms.a*.55+N.y*.45+(1.-smoothstep(0.,3.,vH))*.42+uMoss*.3-.15+a.a*.15+dot(Ng.xz,vec2(-.55,.83))*.24*(1.-smoothstep(4.,12.,vH)));if(abs(vI.x-4.)<.3){float dsh=step(.8,h21(floor(vec2(vUV.x*5.,vW.y*13.+floor(vUV.x*5.)*.37))))*smoothstep(.5,.2,abs(fract(vW.y*13.+floor(vUV.x*5.)*.37)-.5));alb=mix(vec3(.5,.5,.46)*(.55+.6*a.a)*vI.w,vec3(.025),dsh);m*=.25;}else if(abs(vI.x-5.)<.3){alb=mix(alb,vec3(dot(alb,vec3(.33)))*1.5,.7);m*=.5;}
  alb=mix(alb,ms.rgb*ms.rgb*.8,m);rough=mix(rough,.95,m);
  float li=smoothstep(.66,.74,texture(uA,vec3(vUV*vec2(.8,.5)+vI.z*9.,1.)).a)*(1.-m)*step(.3,abs(vI.x-4.));alb=mix(alb,vec3(.2,.23,.17),li*.55);if(part==27&&vE.y>.5){alb=mix(alb*.12,vec3(.012,.008,.005),.6);rough=.95;}
  }
 else if(part==1){float lay=floor(vE.y),lr=fract(vE.y),hv=fract(lr*57.31),old=smoothstep(.93,.97,fract(lr*131.7))*step(.5,abs(lay-1.));vec4 c=texture(uC,vec3(vUV,lay),-.7);if(c.a<.42)discard;
  // each sprig its own green; a few have yellowed; glossy on top, matt and paler seen from below
  vec3 tint=vec3(.7,.9,.65)*mix(vec3(.74,.86,.8),vec3(1.2,1.1,.8),hv);tint=mix(tint,vec3(.95,.7,.2),old*.8);alb=c.rgb*c.rgb*tint*(.4+.5*vI.w);trans=.7;
  vec3 Vl=normalize(uCam-vW);float nv=dot(N,Vl),und=smoothstep(.1,-.3,nv);N=normalize(N-2.*min(nv,0.)*Vl);rough=mix(.58,.68,max(und,old));alb*=mix(vec3(1.),vec3(1.1,1.1,.94),und);if(lay>.5&&lay<1.5){alb*=vec3(.6,.8,.8);trans=.4;}}
 else if(part==2){vec2 uv=vUV*vec2(1.,2.);vec4 a=texture(uA,vec3(uv,6.)),n=texture(uN,vec3(uv,6.));alb=a.rgb*a.rgb*mix(vec3(1.),gc,.12);N=bump(N,n.xy,vW,uv,.8);rough=n.z;ao*=n.w;emi=gc*glow*uGill*uMus.w*.05*smoothstep(.5,1.,vE.y)+vec3(1.,.36,.07)*emb*2.4*(1.-smoothstep(0.,.32,vE.y))*(.7+.3*sin(uT*.7+vI.z*30.));trans=.15;}
 else if(part==3||part==18){if(h11(vI.z*53.)<.3){float da=abs(fract(vUV.x*.5-h11(vI.z*71.)+.5)-.5);if(da<(.035+.05*h11(vI.z*13.))*((1.-vUV.y)*1.7-.7))discard;}vec2 uv=vUV*vec2(2.,1.);vec4 a=texture(uA,vec3(uv,5.)),n=texture(uN,vec3(uv,5.));vec3 cc=mix(mix(gc,vec3(.9,.86,.8),.25),mix(gc*.16,vec3(.02,.03,.05),.45),uCapDark);alb=a.rgb*a.rgb*cc;N=bump(N,n.xy,vW,uv,.6);rough=n.z;
  float v=clamp(vE.y,0.,1.);vec2 cell=vec2(vUV.x*9.,pow(v,.8)*5.5);vec2 ci=floor(cell),cf=fract(cell)-.5;vec2 jit=vec2(h21(ci+vI.z*7.),h21(ci+vI.z*7.+3.))-.5;float sr=.1+.2*h21(ci+9.+vI.z);
  float sfw=clamp(fwidth(cell.x)+fwidth(cell.y),0.,1.);float spot=(1.-smoothstep(sr*.6,sr+sfw*.5,length((cf-jit*.5)*vec2(mix(.25,1.,1.-v),1.))))*(1.-smoothstep(.5,1.,sfw))*step(.3,h21(ci+5.+vI.z*3.))*smoothstep(.02,.15,v);
  int pat=part==18?5:int(h11(vI.z*13.7+2.)*5.);float wt=.9;
  if(pat==1){float st=abs(fract(vUV.x*24.+.3*h11(floor(vUV.x*24.)+vI.z))-.5);spot=(1.-smoothstep(.08,.3,st))*(1.-smoothstep(.05,.8,v))*.8;wt=.35;alb=mix(alb,alb*.45,smoothstep(.55,1.,v));}
  else if(pat==2){vec2 c2=vec2(vUV.x*16.+floor(v*10.)*.5,v*10.),f2=fract(c2)-.5;float sc2=(1.-smoothstep(.16,.42,length(f2*vec2(1.,1.5)+vec2(0.,.14))))*step(.22,h21(floor(c2)+vI.z));spot=sc2*smoothstep(.04,.2,v);wt=.8;}
  else if(pat==3){float rg=.5+.5*sin(v*24.+sin(vUV.x*6.283)*1.3+vI.z*9.);spot=smoothstep(.6,.92,rg)*smoothstep(.03,.15,v)*.8;wt=.25;alb*=.7+.55*rg;}
  else if(pat==4){vec2 c4=vec2(vUV.x*30.,v*20.);float fk=step(.8,h21(floor(c4)+vI.z))*(1.-smoothstep(.2,.42,length(fract(c4)-.5)))*smoothstep(.35,.9,v);spot=fk;wt=.7;alb*=.75+.45*v;}
  else if(pat==5){vec2 c2=vec2(vUV.x*8.+floor(v*9.)*.5,v*9.);vec2 jc=vec2(h21(floor(c2)+vI.z),h21(floor(c2)+vI.z+7.))-.5;float rd=smoothstep(.26,.46,length((fract(c2)-.5-jc*.22)*vec2(1.,.8)));spot=rd*.7;wt=.3;alb*=mix(.3,1.15,rd);ao*=mix(.45,1.,rd);}
  alb=mix(alb,vec3(.85,.82,.74),spot*wt);float rim=1.-smoothstep(0.,.1,v);float fr=.35*(1.-v);
  emi=gc*glow*(uRim*rim*2.2*uMus.x+uSpots*spot*1.6*uMus.y+uCapGlow*(.06+.22*a.a+.7*fr)*uMus.z);trans=.3;}
 else if(part==4){if(h11(vI.z*53.)<.3){float da=abs(fract(vUV.x-h11(vI.z*71.)+.5)-.5);if(da<(.035+.05*h11(vI.z*13.))*(vUV.y*1.7-.7))discard;}float v=vE.y;float g=abs(fract(vUV.x*46.)-.5),g2=abs(fract(vUV.x*23.+.25)-.5);float fw=fwidth(vUV.x*46.);float line=(1.-smoothstep(.15,.5,g))*.7+(1.-smoothstep(.2,.5,g2))*.3*smoothstep(.2,.5,v);line=mix(line,.42,smoothstep(.25,.9,fw));
  alb=mix(vec3(.5,.46,.4),gc,.3)*(.4+.6*line);emi=gc*glow*uGill*uMus.w*(.5+1.5*line)*(.35+.65*v);rough=.7;ao*=.6+.4*line;N=normalize(N+vec3(0.,-.0,0.));}
 else if(part==5){vec4 a=texture(uA,vec3(vUV,4.)),n=texture(uN,vec3(vUV,4.));alb=a.rgb*a.rgb*vI.w;N=bump(N,n.xy,vW,vUV,1.);rough=n.z;ao*=n.w;
  vec4 ms=texture(uA,vec3(vW.xz*.7,0.));float m=smoothstep(.5,.8,ms.a*.5+N.y*.6+uMoss*.3-.2);alb=mix(alb,ms.rgb*ms.rgb*.85,m);rough=mix(rough,.95,m);}
 else if(part==6){float t=vE.y;vec3 g0=vI.w<0.?vec3(.03,.07,.035):mix(vec3(.02,.06,.015),vec3(.035,.07,.02),vI.w);vec3 g1=vI.w<0.?vec3(.12,.2,.08):mix(vec3(.1,.24,.045),vec3(.2,.3,.06),vI.w);
  if(vE.w>1.5){g0=vec3(.06,.05,.022);g1=vec3(.3,.25,.11);}alb=mix(g0,g1,t*t)*(.95+.4*h11(vI.z*31.));ao=mix(.2,1.,t);trans=.6;rough=.5;N=normalize(N+vec3(0.,.8,0.));float gg=max(uGGrass,uTwB>uTwA?smoothstep(uTwA,uTwA+24.,vW.z)*smoothstep(uTwB,uTwB-24.,vW.z):0.);if(gg>0.&&h11(vI.z*17.3)<gg*.45)emi=p1*pal(h11(floor(vW.x*.25)+floor(vW.z*.25)*7.))*t*t*t*1.6*(.8+.2*sin(uT*.6+vI.z*30.));}
 else if(part==7){vec2 p=vUV-.5;float r=length(p)*2.,an=atan(p.y,p.x);float vein=smoothstep(.06,0.,abs(fract(an*2.55)-.5)*r);alb=mix(vec3(.03,.11,.035),vec3(.07,.2,.05),vI.w)*(1.-.3*vein)*(.8+.2*r);rough=.28;}
 else if(part==8){vec2 p=vUV-.5;float r=length(p)*2.;float ring=.5+.5*sin(r*46.+sin(atan(p.y,p.x)*3.)*2.);alb=mix(vec3(.22,.14,.07),vec3(.34,.24,.13),ring)*(.6+.4*smoothstep(1.,.7,r));rough=.85;}
 else if(part==9){vec4 c=texture(uC,vec3(vUV,4.),-1.);vec2 fp=vUV-.5;if(c.a<.45)discard;vec3 fc=mix(vec3(1.),gc,.7);alb=c.rgb*c.rgb*fc*.6;emi=p1*fc*c.rgb*c.rgb*uFlowerGlow*vI.y*.3;trans=.5;rough=.95;N=vec3(0.,1.,0.);}
 else if(part==13){vec4 a=texture(uA,vec3(vUV*vec2(1.,1.),3.)),n=texture(uN,vec3(vUV,3.));alb=a.rgb*a.rgb*.8;N=bump(N,n.xy,vW,vUV,1.);rough=.9;ao*=n.w;vec3 rc=pal(fract(floor(vE.y)*.618+.31));
  float vn=1.-smoothstep(.04,.14,abs(fract(vUV.x*2.+.25*sin(vUV.y*7.))-.5));emi=p2*rc*uRoots*vn*(.55+.45*sin(vUV.y*4.-uT*.5+vE.y))*1.5*clamp(N.y,0.,1.);}
 else if(part==17){vec2 q=vec2((vUV.x-.5)*1.05,vUV.y-.3);float th=atan(q.x,q.y),r=length(q),lob,kk=5.;int sh=int(vE.y+.5);float lg=1.;if(sh>3){sh-=4;lg=0.;}
  if(sh==0){float c=.5+.5*cos(th),c2=c*c;lob=.56*(.25+.75*c)*(1.+.22*c2*c2*c2);}
  else{kk=sh==1?5.:3.;float c=abs(cos(th*kk*.5));lob=.5*(.5+.5*c*c*(sh==1?1.:c))*(.8+.2*cos(th));}
  if(r>lob)discard;float vn=(1.-smoothstep(0.,.03,abs(sin(th*kk*.5))*r))*smoothstep(.02,.1,r),edge=smoothstep(.72,1.,r/lob);float hv=h21(floor(vW.xy*5.)+floor(vW.z*5.)*7.+vI.z*30.);
  vec3 g=mix(vec3(.02,.09,.03),vec3(.06,.19,.04),hv);g=mix(g,vec3(.2,.3,.05),smoothstep(.8,1.,hv)*.8);alb=mix(g,vec3(.26,.4,.22),vn*.6)*(.55+.45*ao)*(1.-.25*edge);
  emi=lg*p2*gc*uIvy*(vn*1.7+edge*.45+.05)*(.35+.65*step(.4,hv))*(.85+.15*sin(uT*.5+hv*20.));trans=.6;rough=.45;ao=.6+.4*ao;}
 else if(part==16){alb=vec3(.06,.05,.025);emi=p2*gc*uIvy*.1;rough=.9;}
 else if(part==15){gc=mix(vec3(1.,.7,.36),gc,uVineCol);alb=vec3(.02,.06,.025);float bd=smoothstep(.75,1.,sin(vUV.y*9.+vI.z*30.));emi=p3*gc*uVines*vI.y*(.05+.5*bd*vUV.y/6.);rough=.8;trans=.3;}
)GLSL"
R"GLSL( else if(part==14){gc=mix(vec3(1.,.74,.42),gc,uVineCol);alb=gc*.5;emi=p3*gc*uVines*vI.y*4.5*(.8+.2*sin(uT*.5+vI.z*20.));rough=.4;trans=.5;}
 else if(part==11){alb=vec3(.8,.45,.25);emi=p3*vec3(1.,.5,.16)*uLantern*3.2*(.55+.45*sin(vE.y*3.1416));rough=.6;trans=.5;}
 else if(part==12){vec2 q=vUV;float sh=min(length((q-vec2(.42,.68))/vec2(.56,.33)),length((q-vec2(.32,.3))/vec2(.38,.3)));if(vE.y>1.5&&vE.y<2.5)sh=min(min(length((q-vec2(.5,.36))/vec2(.5,.1)),length((q-vec2(.5,.63))/vec2(.46,.09))),max(q.x/.07,abs(q.y-.45)/.5));if(sh>1.)discard;bool bf=vE.y<.5;vec3 wc=bf?gc:vE.y>2.5?vec3(.02):vE.y>1.5?mix(vec3(.5,.85,1.),gc,.5):vec3(.7,.66,.58);float ed=smoothstep(.55,1.,sh);
  float dots=step(.82,h21(floor(q*6.)+floor(vI.z*90.)));alb=mix(wc*.8,vec3(.03),ed*(bf?1.:.35))+dots*.15;emi=wc*(1.-ed)*uCreat*(bf?.8:vE.y>1.5?.55:.25);trans=.6;rough=.6;N=vec3(0.,1.,0.);}
 else if(part==19){if(vE.y>.5){alb=vec3(.8,.6,.15);emi=alb*.3*uCreat;rough=.2;}else{float sp=h21(floor(vUV*vec2(16.,10.))+floor(vI.z*50.));alb=mix(vec3(.04,.2,.04),vec3(.15,.33,.06),sp);alb=mix(alb,vec3(.3,.34,.16),smoothstep(.75,1.,vUV.y));emi=gc*step(.86,sp)*.7*uCreat;rough=.28;}}
 else if(part==22){int sh=int(vE.y+.5);float x=abs(vUV.x-.5)*2.,t=vUV.y;float rib=smoothstep(.14,.0,x),vn=smoothstep(.6,1.,sin((t*9.-x*2.2)*6.2832))*smoothstep(.1,.5,x);float tn=h11(vI.z*37.);
  vec3 g=mix(vec3(.03,.1,.028),vec3(.1,.2,.04),vI.w*.6+tn*.4);trans=.7;rough=.5;
  if(sh==0){alb=g*(1.+.5*rib+.35*vn)*(.75+.25*t);rough=.35;}
  else if(sh==1){alb=g*vec3(1.1,1.15,.8)*(.8+.4*rib);}
  else if(sh==2){float bd=smoothstep(.82,.95,fract(t*7.));alb=mix(g*vec3(.9,1.1,.9),vec3(.02,.02,.015),bd);trans=.3;}
  else if(sh==3){float mm=h21(floor(vUV*vec2(150.,90.)));alb=mix(vec3(.025,.08,.02),vec3(.11,.2,.045),mm*mm);rough=.95;trans=.2;}
  else if(sh==4){float mm=h21(floor(vW.xy*44.)+floor(vW.z*44.)*13.);alb=mix(vec3(.02,.07,.02),vec3(.09,.19,.045),mm*mm)*(.75+.25*h11(vI.z*9.));rough=.95;trans=.2;}
  else if(sh==4){alb=mix(vec3(.07,.055,.03),g*.6,.4);trans=.2;rough=.8;}
  else if(sh==5){alb=mix(vec3(.3),gc,.7)*.35;emi=p1*gc*uFlowerGlow*.2*(.4+.6*t);}
  else if(sh==6){alb=vec3(.1,.055,.025);rough=.95;trans=0.;}
  else if(sh==7){float sc=h21(floor(vUV*vec2(10.,7.)));alb=vec3(.11,.07,.035)*(.6+.6*sc);rough=.9;trans=0.;}
  else{float lh=h21(floor(vW.xz*14.)+vI.z);alb=mix(vec3(.16,.085,.03),vec3(.2,.15,.04),lh)*(.7+.4*rib);rough=.8;trans=.4;}}
 else if(part==23){int k=int(vE.y+.5);float up=step(.6,N.y);vec4 ms=texture(uA,vec3(vW.xz*.6+vW.y*.37,0.));
  if(k==0){float row=up>.5?vUV.x*4.:vW.y*3.6,f=fract(row),ln=smoothstep(0.,.1,f)*smoothstep(1.,.9,f),hv=h11(floor(row)+3.);vec4 bk=texture(uA,vec3(vUV*vec2(.25,1.2),3.));alb=vec3(.23,.145,.075)*(.55+.5*hv)*(.55+.7*bk.a)*(.35+.65*ln);ao*=.6+.4*ln;vec2 wu=vUV*vec2(.25,1.2);N=bump(N,texture(uN,vec3(wu,3.)).xy,vW,wu,.9);alb=mix(alb,vec3(.2,.19,.17)*(.45+.7*bk.a)*(.5+.5*ln),.5*smoothstep(.3,.8,ms.a));float mo=smoothstep(.55,.85,ms.a*.7+(1.-ao)*.8+uMoss*.2+up*.12-.1);alb=mix(alb,ms.rgb*ms.rgb*.6,mo*.65);rough=.9;}
  else if(k==1||k==5||k==9){vec2 ruv=k==5?vUV*.6:vUV*.45;vec4 rk=texture(uA,vec3(ruv,4.)),rn=texture(uN,vec3(ruv,4.));N=bump(N,rn.xy,vW,ruv,1.);rough=rn.z;
   if(k==5){alb=rk.rgb*rk.rgb*1.25*vI.w;float m=smoothstep(.5,.8,ms.a*.6+(1.-ao)*1.1+uMoss*.25-.15);alb=mix(alb,ms.rgb*ms.rgb*.7,m);ao=.5+.5*ao;}
   else{vec2 q=up>.5?vW.xz*2.1:vec2((abs(vN.x)>abs(vN.z)?vW.z:vW.x)*1.9,vW.y*2.6);q.x+=floor(q.y)*.47;vec2 ci=floor(q),cf=fract(q);float hv=h21(ci),mo=smoothstep(0.,.09,cf.x)*smoothstep(1.,.91,cf.x)*smoothstep(0.,.11,cf.y)*smoothstep(1.,.89,cf.y);
    alb=rk.rgb*rk.rgb*(.6+.65*hv)*(.3+.7*mo);ao*=.6+.4*mo;float m=smoothstep(.5,.8,ms.a*.6-up*.12+(1.-mo)*.3+uMoss*.3-.2+(1.-smoothstep(0.,2.5,vH))*.25*(1.-up)+(k==9?.3+up*.4:0.));alb=mix(alb,ms.rgb*ms.rgb*.8,m);rough=mix(rough,.95,m);}}
  else if(k==2){vec2 q=vec2(vUV.x*2.4,vUV.y*3.2);q.x+=floor(q.y)*.5;vec2 ci=floor(q),cf=fract(q);float hv=h21(ci+7.),gap=smoothstep(0.,.07,cf.x)*smoothstep(1.,.93,cf.x);
   alb=mix(vec3(.1,.075,.06),vec3(.21,.155,.11),hv)*(1.-.55*smoothstep(.7,1.,cf.y))*(.4+.6*gap);float m=smoothstep(.42,.68,ms.a*.75+hv*.2+uMoss*.35-.12);alb=mix(alb,ms.rgb*ms.rgb*.9,m*.9);rough=.88;ao*=.75+.25*gap;}
  else if(k==3){vec2 u=vUV;float mun=max(step(abs(u.x-.5),.035),step(abs(u.y-.55),.03)),cur=.72+.28*sin(u.x*31.+floor(vW.y*.5)*3.);alb=vec3(.03);emi=p3*vec3(1.,.58,.22)*uLantern*2.6*(1.-mun)*(.4+.6*smoothstep(0.,.85,u.y))*cur*(.65+.35*h21(floor(vW.xz*.6)));rough=.2;}
  else if(k==4){float f=fract(vUV.x*5.);alb=vec3(.085,.055,.03)*(.6+.4*smoothstep(0.,.1,f))*(.7+.5*h11(floor(vUV.x*5.)));vec2 wu=vec2((vW.x+vW.z)*1.3,vW.y*.3);vec4 bk=texture(uA,vec3(wu,3.));N=bump(N,texture(uN,vec3(wu,3.)).xy,vW,wu,.9);alb*=.6+.9*bk.a;alb=mix(alb,vec3(.13,.125,.11)*(.5+.7*bk.a),.4*smoothstep(.3,.8,ms.a));float mo=smoothstep(.6,.9,ms.a*.7+uMoss*.2+.12);alb=mix(alb,ms.rgb*ms.rgb*.55,mo*.6);rough=.9;}
  else if(k==6){vec2 q=vUV/1.2;float bm=max(max(step(abs(fract(q.x/1.3)-.5),.045),step(abs(fract(q.y/1.25+.3)-.5),.05)),step(abs(fract((q.x+q.y)/2.6)-.5),.024));alb=mix(vec3(.4,.35,.27)*(.75+.4*ms.a),vec3(.07,.045,.025),bm);float m=smoothstep(.6,.85,ms.a*.6+(1.-smoothstep(0.,2.2,vH))*.4);alb=mix(alb,ms.rgb*ms.rgb*.7,m*.7);rough=.9;}
  else if(k==8){vec4 bk=texture(uA,vec3(vUV*vec2(1.,.4),3.));alb=bk.rgb*bk.rgb*.9;float m=smoothstep(.4,.7,ms.a*.6+N.y*.5+uMoss*.3);alb=mix(alb,ms.rgb*ms.rgb*.85,m);rough=.9;}
  else{alb=vec3(.02);}}
 else if(part==24||part==26){vec3 bc=vE.y<-.5?vec3(.75,.88,1.):vE.y>1.5?vec3(1.,.62,.26):vI.x>.5?mix(vec3(1.,.5,.15),vec3(1.,.8,.36),fract(vE.y*7.3+vI.z*3.1)):hsv(vE.y,.9,1.);alb=bc*.25;emi=p3*bc*uLantern*(vE.y<-.5?2.2:3.2)*(.85+.15*sin(uT*.8+vE.y*40.+vW.x*3.));rough=.3;}
 else if(part==25){if(vE.y<.5){alb=vec3(.02);rough=.7;}else{vec2 q=vUV*vec2(12.,5.);q.x+=floor(q.y)*.5;float hole=smoothstep(.42,.22,length(fract(q)-.5));alb=vec3(.12,.07,.03);emi=p3*vec3(1.,.55,.2)*uLantern*(.35+3.2*hole)*(.6+.4*sin(vUV.y*3.1416));rough=.5;}}
 else if(part==21){float pl=fract(vUV.x*(vE.y>.5?5.:2.2)),wr=h21(floor(vUV*vec2(2.2,3.))+floor(vI.z*40.));vec3 wood=vec3(.2,.13,.07)*(.7+.5*wr);alb=vE.y>.5?mix(hsv(vI.x,.45,.13),wood,.25+smoothstep(.45,.9,wr)*.6):wood;alb*=.55+.45*smoothstep(0.,.07,pl);rough=.75;if(vE.y>.5){float tr=smoothstep(.1,.04,min(vUV.x,1.-vUV.x));alb=mix(alb,vec3(.05),tr*.5);emi=gc*tr*.45;}}
 else if(part==20){float fr=h21(vec2(floor(vUV.y*9.),vE.y*40.));if(abs(vUV.x-.5)>.5*(.45+.55*fr))discard;alb=vec3(.13,.2,.11)*(.6+.6*fr);rough=.9;trans=.7;ao*=.8;}
 else if(part==29){float md=floor(vE.y+.001),ho=fract(vE.y+.001);vec3 bc=md>3.5&&md<4.5?hsv(ho,.88,1.):vI.x<-.5?vec3(1.,.78,.45):hsv(fract(vI.x+ho*max(vI.w,0.)),.88,1.);float k=1.;if(vI.w<-.5&&md<4.5){float pq=vI.w<-1.5?floor(fract(vI.x+ho*.999+vI.z)*3.):floor(vI.x*3.+.5);bc=pow(hsv(pq<.5?0.:pq<1.5?.333:.66,1.,1.)*.97+.03,vec3(2.2));}if(md>7.5){bc=vI.w>.5?hsv(fract(floor(vI.z*6.)*.137+vI.z*.22+uT*.011+floor(uT/17.)*.19),.85,1.):hsv(fract(vI.z*.6+uT*.013+floor(uT/13.)*.23),.82,1.);k=.8;}else if(md>6.5){bc=hsv(.068+(fract(vI.z*7.3)-.5)*.024,.8+.08*fract(vI.z*3.1),1.);k=.52*(.9+.1*sin(uT*6.+vI.z*50.))*mix(1.2,.36,smoothstep(.02,.95,vUV.y));}else   // a paper lantern is lit by the flame at its open foot: brightest at the rim, dimmer up the paper, all in one warm amber
    // festival lights: 0 steady, 1 a drop of light running along the tube, 2 a slow twinkle, 3 and 4 a slow flow
  if(md>.5&&md<1.5){float ph=fract(vUV.y*.5-uT*.3+vI.z*7.+ho*5.);k=.07+1.7*ph*ph*ph*ph*ph;}else if(md>1.5&&md<2.5)k=.6+.4*sin(uT*1.1+vUV.y*40.+ho*60.+vI.z*20.);else if(md>5.5&&md<6.5){vec3 Vd=normalize(uCam-vW);float nv=max(dot(N,Vd),0.),lon=atan(N.z,N.x)/6.28318+vI.z*3.,seam=smoothstep(.006,.022,abs(fract(lon*6.)-.5)),cap=smoothstep(.93,.97,N.y*.92+.08*sin(lon*6.28318)),bulb=exp(-dot(N-normalize(Vd+vec3(0.,-.55,0.)),N-normalize(Vd+vec3(0.,-.55,0.)))*3.5);k=(.5+.28*nv+.4*bulb)*(.9+.1*seam)*(1.-.3*cap)*(.88+.12*fn2(vW.xz*9.+vW.y*7.));}else if(md>4.5&&md<5.5&&fract(vE.y)>.8){discard;}   // a laser sheet: razor thin, so it shows a slice of the smoke. The smoke is a field in space that drifts slowly on its own: when the sheet swings it cuts through it and shows a new slice
   else if(md>4.5&&md<5.5){float m=fcl(vW,uFestY,uT),sw=fn2(vW.xz*1.7+vW.y*1.3+uT*.06);k=m*(.45+1.7*sw*sw)*1.5*smoothstep(2.5,8.,distance(vW,uCam));if(k<.025)discard;}   // 5 a laser: it shows only where it passes through mist, and shows the mist's own swirl
  else if(md>2.5&&md<4.5)k=.6+.4*sin(vUV.y*3.-uT*.7+ho*20.);
  if(vE.w>1.5&&md<4.5){vec3 Vd=normalize(uCam-vW);float nv=max(dot(N,Vd),0.),cap=smoothstep(.1,.2,vUV.y),fil=exp(-dot(N-normalize(Vd+vec3(0.,.35,0.)),N-normalize(Vd+vec3(0.,.35,0.)))*4.);k*=cap*(.2+.22*nv+.75*fil)*(.9+.1*fn2(vW.xz*90.+vW.y*70.));ao=1.;}   // a hanging bulb: dark cap at the top, glass dim at the rim, the hot filament seen through the middle
  if(md>4.5&&md<5.5&&uShow>0.)bc=mix(bc,pow(bc,vec3(2.2)),min(uShow*2.,1.));   // pond lasers: one deep colour
  alb=bc*(md>4.5&&md<5.5?0.:.1);emi=p3*bc*uLantern*2.6*k*(vI.y>0.?min(vI.y,1.):1.);rough=.4;}
 else if(part==28){vec2 uv=vW.xz*.42;vec4 a=texture(uA,vec3(uv,1.)),n=texture(uN,vec3(uv,1.)),so=texture(uA,vec3(uv,2.));float k=vUV.y;
  alb=mix(so.rgb*so.rgb,a.rgb*a.rgb,smoothstep(.3,.55,a.a+k*.35))*mix(.38,.9,smoothstep(0.,.5,k));N=bump(N,n.xy,vW,uv,1.2);rough=n.z;ao*=n.w*mix(.5,1.,smoothstep(0.,.4,k));}
 else{float t=vE.y;vec3 pc=mix(vec3(1.,.93,.96),mix(gc,vec3(1.),.45),.6);float fx=step(7.5,vI.x);pc=mix(pc,mix(gc,vec3(1.,.86,.6),.12+.3*t*t),fx);alb=pc*(.55+.45*t);emi=p1*pc*gc*(.07+.1*fx)*uFlowerGlow*(.4+.6*t);trans=.6;rough=.4;}
 if(uDew>0.&&(part==6||part==22||part==7||part==1||part==17)){float fd=(1.-smoothstep(4.,11.,distance(vW,uCam)))*uDew;if(fd>0.){vec2 q=part==6?vec2(vE.y*13.,vI.z*91.):part==22?vUV*vec2(7.,22.)+vI.z*17.:part==7?vUV*22.+vI.z*17.:vUV*26.+vI.z*17.;vec2 ci=floor(q);float dr=step(.8,h21(ci+.5))*(part==6?smoothstep(.42,.2,abs(fract(q.x)-.5)):smoothstep(.2,.08,length(fract(q)-.5)));
   vec3 fn=normalize(vec3(h21(ci+3.)-.5,h21(ci+5.)*.6,h21(ci+9.)-.5));float tw=pow(max(dot(fn,normalize(normalize(uCam-vW)+vec3(.3,.8,.2))),0.),70.);emi+=vec3(.6,.8,1.)*dr*fd*(.03+2.2*tw);rough=mix(rough,.12,dr*fd);}}
 if(any(isnan(N))||any(isnan(alb))||any(isnan(emi))){N=vec3(0.,1.,0.);alb=vec3(.05);emi=vec3(0.);}
 if(trans>.25)alb*=.55+.45*ao;
 o0=vec4(alb,rough);o1=vec4(N,trans);o2=vec4(emi,ao);}
)GLSL";

static const char* const TER_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
in vec3 vW,vN;in vec2 vUV;in vec4 vE,vI;in float vH;
layout(location=0) out vec4 o0;layout(location=1) out vec4 o1;layout(location=2) out vec4 o2;
uniform sampler2DArray uA,uN,uC;uniform vec3 uCam;uniform float uT;
vec3 bump(vec3 N,vec2 nxy,vec3 p,vec2 uv,float k){vec3 dp1=dFdx(p),dp2=dFdy(p);vec2 d1=dFdx(uv),d2=dFdy(uv);vec3 a=cross(dp2,N),b=cross(N,dp1);vec3 T=a*d1.x+b*d2.x,B=a*d1.y+b*d2.y;
 float im=inversesqrt(max(dot(T,T),dot(B,B))+1e-20);vec2 n=(nxy*2.-1.)*k;return normalize(T*im*n.x+B*im*n.y+N*sqrt(max(.08,1.-dot(n,n))));}
uniform float uRelief,uPom,uMossAmt,uWetK;
void main(){vec3 N0=normalize(vN);vec3 w=max(vE.xyz,0.);w.x*=.35+uMossAmt*1.3;w/=w.x+w.y+w.z+1e-4;float wet=vE.w;
 vec3 T=normalize(cross(N0,vec3(0.,0.,1.))),B=cross(T,N0);vec3 Vw=normalize(uCam-vW);float dist=distance(uCam,vW);
 vec2 uv=vW.xz*.42;float lay=w.x>w.y?(w.x>w.z?0.:2.):(w.y>w.z?1.:2.);
 float pk=uRelief*(1.-smoothstep(5.,13.,dist));
 if(uPom>0.&&pk>.001){vec3 Vt=vec3(dot(Vw,T),dot(Vw,B),dot(Vw,N0));int n=int(uPom);vec2 duv=-Vt.xy/max(Vt.z,.22)*.42*.04*pk/float(n);float hh=1.,st=1./float(n);vec2 dx=dFdx(uv),dy=dFdy(uv);
  float ht=textureGrad(uA,vec3(uv,lay),dx,dy).a,ph=ht;for(int i=0;i<n;i++){if(hh<=ht)break;uv+=duv;hh-=st;ph=ht;ht=textureGrad(uA,vec3(uv,lay),dx,dy).a;}
  float a=ht-hh,b=ph-(hh+st);uv-=duv*clamp(a/(a-b+1e-5),0.,1.);}
 vec4 a0=texture(uA,vec3(uv,0.)),a1=texture(uA,vec3(uv,1.)),a2=texture(uA,vec3(uv,2.));
 vec3 hb=w+vec3(a0.a,a1.a,a2.a)*.55;float mx=max(hb.x,max(hb.y,hb.z));vec3 b=max(hb-mx+.18,0.)*step(.004,w);b/=b.x+b.y+b.z+1e-5;
 vec4 n0=texture(uN,vec3(uv,0.)),n1=texture(uN,vec3(uv,1.)),n2=texture(uN,vec3(uv,2.));
 vec3 alb=a0.rgb*a0.rgb*b.x+a1.rgb*a1.rgb*b.y+a2.rgb*a2.rgb*b.z;vec4 nn=n0*b.x+n1*b.y+n2*b.z;float h=a0.a*b.x+a1.a*b.y+a2.a*b.z;
 // close-up detail and slow changes of colour as you walk
 float near=1.-smoothstep(1.,6.,dist);vec4 dt=texture(uA,vec3(uv*4.3,lay)),dn=texture(uN,vec3(uv*4.3,lay));alb*=mix(1.,.55+.9*dt.a,near*.7);
 vec4 mac=texture(uA,vec3(vW.xz*.019,0.)),mac2=texture(uA,vec3(vW.zx*.007+.3,2.));alb*=.72+.6*mac.a;alb=mix(alb,alb*vec3(1.15,.95,.7),smoothstep(.45,.75,mac2.a)*.5);
 vec2 nxy=(nn.xy*2.-1.)*(1.2+uRelief)+(dn.xy*2.-1.)*near*.5;vec3 N=normalize(T*nxy.x+B*nxy.y+N0*sqrt(max(.1,1.-dot(nxy,nxy))));
 float rough=nn.z,ao=nn.w*(.75+.25*smoothstep(0.,.5,h));
 float gd=clamp(vE.x+vE.y+vE.z-1.,0.,1.);if(gd>.01){vec3 w0=max(vE.xyz,0.);w0/=w0.x+w0.y+w0.z;float fn=1.-smoothstep(3.,12.,dist),gn=mix(.5,h21(floor(vW.xz*85.)),fn),g2=mix(.5,h21(floor(vW.xz*31.)+3.),fn);
  vec3 lawn=vec3(.04,.125,.028)*(.7+.6*dt.a)*(.8+.4*mac.a),grav=vec3(.3,.28,.25)*(.5+.7*gn)*(.75+.4*g2),mul=vec3(.034,.022,.014)*(.55+.9*dt.a);alb=mix(alb,lawn*w0.x+mul*w0.y+grav*w0.z,gd);rough=mix(rough,.92,gd);}
 float uw=smoothstep(.0,.25,vUV.y);alb*=mix(1.,.42,wet);rough=mix(rough,.2,wet*.85);alb=mix(alb,alb*vec3(.5,.75,.6),uw*.6);
 o0=vec4(alb,rough);o1=vec4(N,0.);o2=vec4(vec3(0.),ao);}
)GLSL";

static const char* const POS =
R"GLSL(#version 330 core
uniform sampler2D g0,g1,g2,gD;uniform mat4 uIVP,uVPj;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform vec3 uCam;uniform vec2 uRes;uniform float uFrame;
vec3 wpos(vec2 uv,float d){vec4 p=uIVP*vec4(uv*2.-1.,d*2.-1.,1.);return p.xyz/p.w+uO;}
float ign(vec2 p){return fract(52.9829189*fract(dot(p+uFrame*5.588238,vec2(.06711056,.00583715))));}

)GLSL";

static const char* const SKY =
R"GLSL(#version 330 core
uniform vec3 uSkyA,uSkyB,uMoonD,uMoonC;uniform float uStars,uSkyT;
float skn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1.,0.)),f.x),mix(h21(i+vec2(0.,1.)),h21(i+vec2(1.,1.)),f.x),f.y);}
float skf(vec2 p){return skn(p)*.5+skn(p*2.1+7.3)*.3+skn(p*4.3+1.7)*.2;}
float h31(vec3 p){p=fract(p*.1031);p+=dot(p,p.zyx+31.32);return fract((p.x+p.y)*p.z);}
// one layer of stars: a few bright and many faint, warm to blue-white, twinkling more near the horizon
vec3 starL(vec3 d,float S,float prob,float rad,float amp){vec3 q=d*S,ci=floor(q);float h=h31(ci);if(h>prob)return vec3(0.);
 vec3 o=vec3(h31(ci+11.3),h31(ci+23.7),h31(ci+37.1))*.6+.2;float r=length(q-ci-o),b=h31(ci+51.9);b*=b;b=b*b*b*4.+.05;
 float tw=1.+.35*sin(uSkyT*(1.5+h*90.)+h*600.)*smoothstep(.9,.2,d.y),t=h31(ci+71.3);
 vec3 col=mix(mix(vec3(1.,.72,.5),vec3(1.,.95,.88),smoothstep(0.,.35,t)),vec3(.72,.82,1.),smoothstep(.55,1.,t));
 return col*(amp*b*tw*exp(-r*r/(rad*rad)));}
vec3 sky(vec3 d){float y=max(d.y,0.);vec3 c=mix(uSkyB,uSkyA,pow(y,.6));float m=max(dot(d,uMoonD),0.);
 // the moon: a halo, then a disc with seas and a darker limb
 c+=uMoonC*(pow(m,900.)*1.2+pow(m,60.)*.25+pow(m,6.)*.06);
 float x=1.-m,x0=2.6e-4,disc=1.-smoothstep(x0*.8,x0,x);
 if(disc>0.){vec3 tx=normalize(cross(uMoonD,vec3(0.,1.,0.))),ty=cross(tx,uMoonD);vec2 mu=vec2(dot(d,tx),dot(d,ty))/.0228;float limb=sqrt(max(1.-dot(mu,mu),0.)),sea=smoothstep(.42,.62,skf(mu*1.7+3.));c=mix(c,uMoonC*(4.+7.*limb)*(1.-.5*sea),disc);}
 if(uStars>0.&&d.y>0.){float hz=smoothstep(0.,.28,d.y);
  // the Milky Way: a band of glow with dust lanes, where the faint stars crowd
  vec3 mwN=normalize(vec3(.42,.38,-.82)),mwT=normalize(cross(mwN,vec3(0.,1.,0.)));float mb=dot(d,mwN);vec2 mq=vec2(atan(dot(d,mwT),dot(d,cross(mwN,mwT)))*2.2,mb*5.);
  float band=exp(-mb*mb*14.),dust=smoothstep(.35,.7,skf(mq*vec2(1.1,3.)+9.))*exp(-mb*mb*60.),mw=band*(.35+skf(mq*1.6+2.)*1.1)*(1.-.7*dust);
  vec3 st=starL(d,70.,.028,.07,2.8)+starL(d,150.,.045,.1,1.5)+starL(d,300.,.06+.3*mw,.17,.75)+starL(d,520.,.05+.55*mw,.26,.4);
  // thin high cloud drifting across, veiling the stars and catching the moon
  vec2 cp=d.xz/(d.y+.25)*1.3+vec2(uSkyT*.006,uSkyT*.003);float cloud=smoothstep(.5,.85,skf(cp))*.6*smoothstep(0.,.2,d.y);
  c+=(st*2.+mw*vec3(.5,.56,.8)*.14)*uStars*hz*(1.-cloud)*(1.-disc)*(1.-.8*pow(m,40.));
  c+=cloud*(uSkyB*.5+uMoonC*(.04+.5*pow(m,8.)))*.6;
  // a shooting star now and then
  float sid=floor(uSkyT/7.),sp=fract(uSkyT/7.)*7./.8;if(sp<1.&&h11(sid)>.45){vec3 a=normalize(vec3(h11(sid+.3)*2.-1.,.45+h11(sid+.6)*.5,h11(sid+.9)*2.-1.)),v=normalize(cross(a,vec3(h11(sid+1.3)-.5,1.,h11(sid+1.7)-.5)));
   vec3 hd=normalize(a+v*sp*.3);float al=clamp(dot(d-hd,-v),0.,.09),pr=length(d-hd+v*al);c+=vec3(.9,.95,1.)*exp(-pr*pr/2.5e-6)*(1.-al/.09)*sin(sp*3.14159)*3.*uStars*hz;}}
 return c;}

)GLSL";

static const char* const LIGHT_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
uniform sampler2D g0,g1,g2,gD;uniform mat4 uIVP,uVPj;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform vec3 uCam;uniform vec2 uRes;uniform float uFrame;
vec3 wpos(vec2 uv,float d){vec4 p=uIVP*vec4(uv*2.-1.,d*2.-1.,1.);return p.xyz/p.w+uO;}
float ign(vec2 p){return fract(52.9829189*fract(dot(p+uFrame*5.588238,vec2(.06711056,.00583715))));}
uniform vec3 uSkyA,uSkyB,uMoonD,uMoonC;uniform float uStars,uSkyT;
float skn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1.,0.)),f.x),mix(h21(i+vec2(0.,1.)),h21(i+vec2(1.,1.)),f.x),f.y);}
float skf(vec2 p){return skn(p)*.5+skn(p*2.1+7.3)*.3+skn(p*4.3+1.7)*.2;}
float h31(vec3 p){p=fract(p*.1031);p+=dot(p,p.zyx+31.32);return fract((p.x+p.y)*p.z);}
// one layer of stars: a few bright and many faint, warm to blue-white, twinkling more near the horizon
vec3 starL(vec3 d,float S,float prob,float rad,float amp){vec3 q=d*S,ci=floor(q);float h=h31(ci);if(h>prob)return vec3(0.);
 vec3 o=vec3(h31(ci+11.3),h31(ci+23.7),h31(ci+37.1))*.6+.2;float r=length(q-ci-o),b=h31(ci+51.9);b*=b;b=b*b*b*4.+.05;
 float tw=1.+.35*sin(uSkyT*(1.5+h*90.)+h*600.)*smoothstep(.9,.2,d.y),t=h31(ci+71.3);
 vec3 col=mix(mix(vec3(1.,.72,.5),vec3(1.,.95,.88),smoothstep(0.,.35,t)),vec3(.72,.82,1.),smoothstep(.55,1.,t));
 return col*(amp*b*tw*exp(-r*r/(rad*rad)));}
vec3 sky(vec3 d){float y=max(d.y,0.);vec3 c=mix(uSkyB,uSkyA,pow(y,.6));float m=max(dot(d,uMoonD),0.);
 // the moon: a halo, then a disc with seas and a darker limb
 c+=uMoonC*(pow(m,900.)*1.2+pow(m,60.)*.25+pow(m,6.)*.06);
 float x=1.-m,x0=2.6e-4,disc=1.-smoothstep(x0*.8,x0,x);
 if(disc>0.){vec3 tx=normalize(cross(uMoonD,vec3(0.,1.,0.))),ty=cross(tx,uMoonD);vec2 mu=vec2(dot(d,tx),dot(d,ty))/.0228;float limb=sqrt(max(1.-dot(mu,mu),0.)),sea=smoothstep(.42,.62,skf(mu*1.7+3.));c=mix(c,uMoonC*(4.+7.*limb)*(1.-.5*sea),disc);}
 if(uStars>0.&&d.y>0.){float hz=smoothstep(0.,.28,d.y);
  // the Milky Way: a band of glow with dust lanes, where the faint stars crowd
  vec3 mwN=normalize(vec3(.42,.38,-.82)),mwT=normalize(cross(mwN,vec3(0.,1.,0.)));float mb=dot(d,mwN);vec2 mq=vec2(atan(dot(d,mwT),dot(d,cross(mwN,mwT)))*2.2,mb*5.);
  float band=exp(-mb*mb*14.),dust=smoothstep(.35,.7,skf(mq*vec2(1.1,3.)+9.))*exp(-mb*mb*60.),mw=band*(.35+skf(mq*1.6+2.)*1.1)*(1.-.7*dust);
  vec3 st=starL(d,70.,.028,.07,2.8)+starL(d,150.,.045,.1,1.5)+starL(d,300.,.06+.3*mw,.17,.75)+starL(d,520.,.05+.55*mw,.26,.4);
  // thin high cloud drifting across, veiling the stars and catching the moon
  vec2 cp=d.xz/(d.y+.25)*1.3+vec2(uSkyT*.006,uSkyT*.003);float cloud=smoothstep(.5,.85,skf(cp))*.6*smoothstep(0.,.2,d.y);
  c+=(st*2.+mw*vec3(.5,.56,.8)*.14)*uStars*hz*(1.-cloud)*(1.-disc)*(1.-.8*pow(m,40.));
  c+=cloud*(uSkyB*.5+uMoonC*(.04+.5*pow(m,8.)))*.6;
  // a shooting star now and then
  float sid=floor(uSkyT/7.),sp=fract(uSkyT/7.)*7./.8;if(sp<1.&&h11(sid)>.45){vec3 a=normalize(vec3(h11(sid+.3)*2.-1.,.45+h11(sid+.6)*.5,h11(sid+.9)*2.-1.)),v=normalize(cross(a,vec3(h11(sid+1.3)-.5,1.,h11(sid+1.7)-.5)));
   vec3 hd=normalize(a+v*sp*.3);float al=clamp(dot(d-hd,-v),0.,.09),pr=length(d-hd+v*al);c+=vec3(.9,.95,1.)*exp(-pr*pr/2.5e-6)*(1.-al/.09)*sin(sp*3.14159)*3.*uStars*hz;}}
 return c;}
uniform sampler2DShadow uSh;uniform mat4 uShM;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform vec3 uSkyC,uGndC;uniform float uAO,uNeon,uShTex;out vec4 o;
void main(){vec2 uv=gl_FragCoord.xy/uRes;float d=texture(gD,uv).r;if(d>=1.){o=vec4(0.);return;}
 vec4 a=texture(g0,uv),b=texture(g1,uv),c=texture(g2,uv);vec3 alb=a.rgb,N=normalize(b.xyz),P=wpos(uv,d),V=normalize(uCam-P);float rough=a.a,trans=b.a,ao=c.a;
 float r0=ign(gl_FragCoord.xy);
 // crevice shade from the depth picture
 float occ=0.;if(uAO>0.){float ld=lin(d);for(int i=0;i<8;i++){float an=(float(i)+r0)*2.399,rr=sqrt((float(i)+.5)/8.);vec3 dir=normalize(vec3(cos(an)*rr,sin(an)*rr,sqrt(1.-rr*rr)));
   vec3 t1=normalize(cross(N,vec3(.3,.9,.2))),t2=cross(N,t1);vec3 sp=P+(t1*dir.x+t2*dir.y+N*dir.z)*(.08+.34*fract(r0+float(i)*.618));vec4 q=uVPj*vec4(sp-uO,1.);vec3 s=q.xyz/q.w*.5+.5;
   float sd=lin(texture(gD,s.xy).r),zd=lin(s.z);occ+=step(sd,zd-.02)*smoothstep(.9,.2,zd-sd);}occ/=8.;}
 ao*=1.-occ*uAO*(1.-trans*.5);
 vec4 sp=uShM*vec4(P+N*.09-uO,1.);float sh=1.;if(sp.x>0.&&sp.x<1.&&sp.y>0.&&sp.y<1.&&sp.z<1.){sh=0.;for(int i=0;i<5;i++){float an=(float(i)+r0)*2.399;sh+=texture(uSh,vec3(sp.xy+vec2(cos(an),sin(an))*uShTex*(.4+float(i)*.4),sp.z-.0012));}sh/=5.;}
 float nl=dot(N,uMoonD);float diff=mix(max(nl,0.),max((nl+.6)/1.6,0.),trans);vec3 H=normalize(V+uMoonD);float sp2=pow(max(dot(N,H),0.),2./max(pow(rough,4.),.0004)-1.99)*(1.-rough)*(1.-rough)*4.;
 float thru=step(.65,trans);vec3 back=trans*(pow(max(dot(-V,uMoonD),0.),3.)*.8+thru*.12*max(-nl,0.))*mix(vec3(1.),vec3(1.25,1.3,.5),thru);
 vec3 col=alb*(uMoonC*(diff+back)*sh+mix(uGndC,uSkyC,N.y*.5+.5)*ao)+uMoonC*sp2*sh*max(nl,0.)+c.rgb;
 if(uNeon>0.){float fr=pow(1.-max(dot(N,V),0.),5.);col=col*.5+uNeon*fr*hsv(uHue+dot(alb,vec3(1.3,2.1,.7))+P.y*.03,.9,1.)*.1*ao*(1.-trans*.8);}
 if(any(isnan(col)))col=vec3(0.);o=vec4(col,0.);}
)GLSL";

static const char* const PL_VS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
in vec4 lA,lB;uniform mat4 uV,uVPj;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
const int IX[36]=int[36](0,2,6,0,6,4,1,5,7,1,7,3,0,4,5,0,5,1,2,3,7,2,7,6,0,1,3,0,3,2,4,6,7,4,7,5);uniform float uDens,uReach,uWaveAmt,uGlowAmt,uEmber,uLantern,uMusG,uVines,uVineCol,uGGrass,uIvy,uIvyD,uRoots,uFlowerGlow;uniform vec3 uCam;uniform vec2 uWv[4];out vec4 vL,vC;out float vN,vM,vS,vU,vF;
uniform float uT;
uniform vec2 uSk[24];uniform vec4 uPu,uPM;uniform float uPE,uBeat;
float pulseF(float mode,float dc,vec2 xz){if(mode<.5)return 1.;
 if(mode<1.5){float b=.5+.5*sin(uT*uPu.x+xz.x*.17+xz.y*.13);return 1.-uPu.y*b;}
 if(mode<2.5)return uPu.z+(1.5-uPu.z)*uBeat;
 float s=0.;for(int i=0;i<24;i++){float f=uSk[i].x-dc;s=max(s,smoothstep(-2.,0.,f)*exp(-max(f,0.)/uPu.w)*uSk[i].y);}
 return uPu.z+(1.6-uPu.z)*s;}
void main(){int ix=IX[gl_VertexID];vec3 q=vec3(ix&1,(ix>>1)&1,(ix>>2)&1)*2.-1.;float R=lA.w*(.45+uReach*1.1);if(lB.x<1.5)R*=mix(.7,1.,smoothstep(.04,.3,abs(lB.w)));vS=(lB.x>5.5&&lB.x<6.5)||lB.x>8.9995?0.:1.-smoothstep(3.,5.5,lA.w);R*=1.+.7*vS;vec4 vp=uV*vec4(lA.xyz-uO,1.);float dz=-vp.z;
 if((lB.x>6.5&&lB.x<7.9995?lB.z>uIvyD:lB.z>uDens)||dz<-R||dz>100.){gl_Position=vec4(2.,2.,2.,1.);return;}
 float dc=distance(lA.xz,uCam.xz),wv=0.;for(int i=0;i<4;i++){float wq=(dc-uWv[i].x)*.16;wv+=uWv[i].y*exp(-wq*wq);}
 vU=lB.x>10.9995?1.:0.;vec3 lc=lB.x>10.9995?(lB.w<.15?hsv(lB.x-11.,1.,1.)*(.35+.65*hsv(lB.x-11.,1.,1.)):hsv(lB.x-11.,.9,1.))*uLantern*1.5*pulseF(uPM.w,dc,lA.xz):lB.x>9.9995?pal(lB.x-10.)*uFlowerGlow*.5*pulseF(uPM.y,dc,lA.xz):lB.x>8.9995?pal(lB.x-9.)*uRoots*pulseF(uPM.y,dc,lA.xz):lB.x>7.9995?hsv(lB.x-8.,.88,1.)*uLantern*1.5*pulseF(uPM.w,dc,lA.xz):lB.x>6.5?pal(lB.x-7.)*uIvy*1.5*pulseF(uPM.z,dc,lA.xz):lB.x>5.5?pal(h11(floor(lA.x*.07)+floor(lA.z*.07)*7.))*uGGrass*1.6*pulseF(uPM.y,dc,lA.xz):lB.x>4.9995?vec3(.7,.85,1.)*uLantern*1.3*pulseF(uPM.w,dc,lA.xz):lB.x>3.5?mix(vec3(1.,.66,.32),pal(lB.x-4.),uVineCol)*uVines*1.2*pulseF(uPM.w,dc,lA.xz):lB.x>2.5?vec3(1.,.5,.18)*uLantern*1.7*pulseF(uPM.w,dc,lA.xz):lB.x>1.5?vec3(1.,.38,.08)*uEmber*1.5*pulseF(uPE,dc,lA.xz):pal(lB.x)*uGlowAmt*uMusG*(1.+uWaveAmt*wv)*pulseF(uPM.x,dc,lA.xz);float tiny=(lB.x<1.5||(lB.x>7.9995&&lB.x<8.9995))&&lB.w!=0.?smoothstep(.62,1.3,lA.w):1.;vL=vec4(lA.xyz,R);vC=vec4(lc*tiny*lB.y*(1.-smoothstep(78.,100.,dz)),lB.x>1.5?-lB.w:lB.w);vN=1.-smoothstep(20.,30.,dz);
 vM=0.;vF=(lB.x>2.5&&lB.x<3.5)||(lB.x>7.9995&&lB.x<8.9995)||lB.x>10.9995?step(2.4,lA.w):0.;   // festival lamps, lanterns and tree uplights throw real shadows
 if(dot(vC.rgb,vec3(1.))<=0.){gl_Position=vec4(2.,2.,2.,1.);return;}
 gl_Position=uVPj*vec4(lA.xyz+q*R-uO,1.);}
)GLSL";

static const char* const PL_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
uniform sampler2D g0,g1,g2,gD;uniform mat4 uIVP,uVPj;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform vec3 uCam;uniform vec2 uRes;uniform float uFrame;
vec3 wpos(vec2 uv,float d){vec4 p=uIVP*vec4(uv*2.-1.,d*2.-1.,1.);return p.xyz/p.w+uO;}
float ign(vec2 p){return fract(52.9829189*fract(dot(p+uFrame*5.588238,vec2(.06711056,.00583715))));}
in vec4 vL,vC;in float vN,vM,vS,vU,vF;uniform float uLeafSh,uSteps,uFogGlow,uFogD,uMistY,uT,uHaloSh,uFestP;out vec4 o;
void main(){float cr=abs(vC.a);vec2 uv=gl_FragCoord.xy/uRes;vec3 ro=uCam,oc=vL.xyz-ro;{vec3 r1=normalize(wpos(uv,.5)-ro);float t1=dot(oc,r1);if(dot(oc,oc)-t1*t1>vL.w*vL.w)discard;}
 float d=texture(gD,uv).r;vec3 P=wpos(uv,min(d,.99999));vec3 rd=P-ro;float T=length(rd);rd/=T;
 // glow hanging in the mist round the light
 float tc=dot(oc,rd),h2=max(dot(oc,oc)-tc*tc,0.),hc=sqrt(h2),hh=sqrt(h2+.5+cr*cr*1.5);float gi=(atan((T-tc)/hh)+atan(tc/hh))/hh;float Ro=vL.w/(1.+.7*vS);float win=1.-smoothstep(Ro*.25,Ro,hc);
 // nothing to add here: the mist glow has run out at this distance from the lamp (or is off) and the surface behind
 // lies outside the lamp's reach, so the rest is skipped. The sum on screen is the same.
 float hk=uFogGlow+vM*1.6+uFestP*smoothstep(4.5,7.,vL.w)*.8;{vec3 L0=vL.xyz-P;if(hk*win<=0.&&!(d<1.&&dot(L0,L0)<vL.w*vL.w))discard;}
 // The mist is a real volume: its light dies away with the distance it has to cross (from the lamp to the line of
 // sight, and from there to the eye), so a halo stays round its lamp instead of washing over what stands far behind;
 // and the mist is uneven, thicker low down and drifting, taken where the line of sight passes closest to the lamp.
 float tq=clamp(tc,0.,T);vec3 Pc=ro+rd*tq;float hs=.5+cr*1.6+Ro*.07;float ext=exp(-hc/hs)*exp(-uFogD*tq*1.2);
 vec2 mp=Pc.xz*.33+vec2(uT*.035,uT*.021);vec2 mi=floor(mp),mf=fract(mp);mf=mf*mf*(3.-2.*mf);float mn=mix(mix(h21(mi),h21(mi+vec2(1.,0.)),mf.x),mix(h21(mi+vec2(0.,1.)),h21(mi+vec2(1.,1.)),mf.x),mf.y);
 float low=exp(-max(Pc.y-uMistY,0.)*.3);float dens=(.5+mn)*(.45+.9*low);
 float gl=hk*gi*win*ext*dens*.03,vis=1.;
 // a lamp set in the ground and aimed up: its glow in the mist stands above it as a cone
 if(vU>.5){vec3 pc=Pc-vL.xyz;float nar=step(cr,.15);gl*=mix(.1-.08*nar,1.,smoothstep(mix(-.1,.3,nar),mix(.5,.8,nar),pc.y/max(length(pc),.4)));}
 // What stands in the halo casts its shadow through it. A few points are taken along the line of sight, placed
 // where the glow gathers (so their average is the true share of the glow that is lit), and from each a short walk
 // is made towards the lamp against what the screen knows of depth. Near lamps only; smoothed over frames.
 if(uHaloSh>0.&&vN>0.&&gl*max(vC.r,max(vC.g,vC.b))>.003){int n=int(uHaloSh);float a0=atan(-tc/hh),a1=atan((T-tc)/hh),j=ign(gl_FragCoord.xy),occ=0.;
  for(int i=0;i<n;i++){float th=mix(a0,a1,(float(i)+j)/float(n));vec3 S=ro+rd*(tc+hh*tan(th)),dl=vL.xyz-S;float jj=fract(j*7.31+float(i)*.618);
   for(int k=0;k<4;k++){vec3 sp=S+dl*(.12+.76*(float(k)+jj)*.25);vec4 q=uVPj*vec4(sp-uO,1.);if(q.w<=0.)continue;vec3 s=q.xyz/q.w*.5+.5;if(s.x<0.||s.x>1.||s.y<0.||s.y>1.)continue;
    float sd=lin(texture(gD,s.xy).r),zd=lin(s.z);if(zd>sd+.04&&zd<sd+.9){occ+=1.;break;}}}
  vis=mix(1.,1.-occ/float(n),vN);}
 vec3 col=vC.rgb*gl*vis;float hl=dot(col,vec3(.3333));
 vec3 Lv=vL.xyz-P;float dist=length(Lv);
 if(d<1.&&dist<vL.w){vec4 a=texture(g0,uv),b=texture(g1,uv);vec3 N=normalize(b.xyz),Ld=Lv/dist;float trans=b.a;float x=dist/vL.w;float win2=1.-x*x;win2*=win2;float r0=.45+cr*.9,r1=max(r0,Ro*.2)*mix(1.,.62,vS);
  // small lights (mushrooms, path dots): a tight warm core and a long dim skirt, a little uneven as light is over rough ground, not a flat disc
  float dq=max(dist,r1*mix(.7,.25,vS));float att=win2/(1.+dq*dq/(r1*r1))*pow(r0/r1,.8)*mix(1.,.62,vS);
  {vec2 np=P.xz*1.9+vL.xz*.37,ni=floor(np),nf=fract(np);nf=nf*nf*(3.-2.*nf);float nz=mix(mix(h21(ni),h21(ni+vec2(1.,0.)),nf.x),mix(h21(ni+vec2(0.,1.)),h21(ni+vec2(1.,1.)),nf.x),nf.y);att*=mix(1.,.7+.6*nz,vS*smoothstep(.15,.6,dist/vL.w));}float nd=dot(N,Ld),nl=mix(max(nd,0.),.35+.65*abs(nd),trans),lsh=vU*uLeafSh;
  // upward lamp: light only inside its cone, and a leaf is bright on the face the lamp sees, dim on the other
  if(vU>.5){float nar=step(cr,.15),ru=Ro*mix(.7,.5,nar);att=win2/(1.+dist*dist/(ru*ru))*.55;   // a lamp with a lens throws its light far up the tree instead of pooling at its own foot
   att*=mix(.1-.08*nar,1.,smoothstep(mix(-.12,.3,nar),mix(.42,.78,nar),(P.y-vL.y)/dist));float same=step(0.,nd*dot(N,normalize(uCam-P)));nl=mix(max(nd,0.),abs(nd)*mix(.2,1.,same)+.04,step(.01,trans));}
  float up=P.y-vL.y,hd=length(P.xz-vL.xz);float capsh=vC.a>0.&&up>0.?smoothstep(0.,cr*.9+.05+up*.6,hd-cr-up*1.3):1.;
  float sh=1.;if((uSteps>0.||vF>.5)&&vN>0.&&att*nl>.004){float st=vF>.5?max(uSteps,5.)*1.2:uSteps;int n=int(st*(1.+lsh));float len=min(max(dist-cr*1.15,0.)*.9,max(mix(1.4,4.5,lsh),9.*vF));float j=h21(gl_FragCoord.xy+fract(uT)*61.);for(int i=0;i<n;i++){float fi=(float(i)+j+.3)/float(n);vec3 sp=P+N*.025+Ld*(.06*lsh+len*mix(fi,fi*fi,.5*vF));vec4 q=uVPj*vec4(sp-uO,1.);if(q.w<=0.)continue;vec3 s=q.xyz/q.w*.5+.5;if(s.x<0.||s.x>1.||s.y<0.||s.y>1.)continue;
    float sd=lin(texture(gD,s.xy).r),zd=lin(s.z);if(zd>sd+.015+.03*vF&&zd<sd+.35+.25*lsh+.55*vF){sh-=(1.1+.9*lsh+1.4*vF)/float(n);}}sh=max(sh,.4*lsh);sh=mix(1.,mix(max(sh,.08*vF),1.,trans*.75*(1.-.8*lsh)),vN);}   // a walk from the surface towards the lamp against the picture's own depth: posts, rails, trunks and boughs between the two throw their shadow. Festival lamps walk all the way (up to 9 m), with closer steps near the surface
  vec3 V=normalize(uCam-P),H=normalize(V+Ld);float rough=a.a;float sp2=pow(max(dot(N,H),0.),2./max(pow(rough,4.),.0004)-1.99)*(1.-rough)*(1.-rough)*3.;
  vec3 Lc=vC.rgb*att*6.;Lc/=1.+dot(Lc,vec3(.45));vec3 al=mix(a.rgb,vec3(dot(a.rgb,vec3(.3333)))*1.35,.7*vU);col+=Lc*capsh*sh*(al*nl*(1.+trans*.5)+sp2*max(dot(N,Ld),0.));}   // under a coloured festival lamp a leaf takes the lamp's colour, as in a photograph, instead of swallowing every colour but its own green
 if(any(isnan(col))){col=vec3(0.);hl=0.;}o=vec4(col,hl);}
)GLSL";

static const char* const WATER_VS =
R"GLSL(#version 330 core
in vec3 aP;uniform mat4 uVP;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
out vec3 vW;void main(){vW=aP;gl_Position=uVP*vec4(aP-uO,1.);}
)GLSL";

static const char* const WATER_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
uniform sampler2D g0,g1,g2,gD;uniform mat4 uIVP,uVPj;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform vec3 uCam;uniform vec2 uRes;uniform float uFrame;
vec3 wpos(vec2 uv,float d){vec4 p=uIVP*vec4(uv*2.-1.,d*2.-1.,1.);return p.xyz/p.w+uO;}
float ign(vec2 p){return fract(52.9829189*fract(dot(p+uFrame*5.588238,vec2(.06711056,.00583715))));}
uniform vec3 uSkyA,uSkyB,uMoonD,uMoonC;uniform float uStars,uSkyT;
float skn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1.,0.)),f.x),mix(h21(i+vec2(0.,1.)),h21(i+vec2(1.,1.)),f.x),f.y);}
float skf(vec2 p){return skn(p)*.5+skn(p*2.1+7.3)*.3+skn(p*4.3+1.7)*.2;}
float h31(vec3 p){p=fract(p*.1031);p+=dot(p,p.zyx+31.32);return fract((p.x+p.y)*p.z);}
// one layer of stars: a few bright and many faint, warm to blue-white, twinkling more near the horizon
vec3 starL(vec3 d,float S,float prob,float rad,float amp){vec3 q=d*S,ci=floor(q);float h=h31(ci);if(h>prob)return vec3(0.);
 vec3 o=vec3(h31(ci+11.3),h31(ci+23.7),h31(ci+37.1))*.6+.2;float r=length(q-ci-o),b=h31(ci+51.9);b*=b;b=b*b*b*4.+.05;
 float tw=1.+.35*sin(uSkyT*(1.5+h*90.)+h*600.)*smoothstep(.9,.2,d.y),t=h31(ci+71.3);
 vec3 col=mix(mix(vec3(1.,.72,.5),vec3(1.,.95,.88),smoothstep(0.,.35,t)),vec3(.72,.82,1.),smoothstep(.55,1.,t));
 return col*(amp*b*tw*exp(-r*r/(rad*rad)));}
vec3 sky(vec3 d){float y=max(d.y,0.);vec3 c=mix(uSkyB,uSkyA,pow(y,.6));float m=max(dot(d,uMoonD),0.);
 // the moon: a halo, then a disc with seas and a darker limb
 c+=uMoonC*(pow(m,900.)*1.2+pow(m,60.)*.25+pow(m,6.)*.06);
 float x=1.-m,x0=2.6e-4,disc=1.-smoothstep(x0*.8,x0,x);
 if(disc>0.){vec3 tx=normalize(cross(uMoonD,vec3(0.,1.,0.))),ty=cross(tx,uMoonD);vec2 mu=vec2(dot(d,tx),dot(d,ty))/.0228;float limb=sqrt(max(1.-dot(mu,mu),0.)),sea=smoothstep(.42,.62,skf(mu*1.7+3.));c=mix(c,uMoonC*(4.+7.*limb)*(1.-.5*sea),disc);}
 if(uStars>0.&&d.y>0.){float hz=smoothstep(0.,.28,d.y);
  // the Milky Way: a band of glow with dust lanes, where the faint stars crowd
  vec3 mwN=normalize(vec3(.42,.38,-.82)),mwT=normalize(cross(mwN,vec3(0.,1.,0.)));float mb=dot(d,mwN);vec2 mq=vec2(atan(dot(d,mwT),dot(d,cross(mwN,mwT)))*2.2,mb*5.);
  float band=exp(-mb*mb*14.),dust=smoothstep(.35,.7,skf(mq*vec2(1.1,3.)+9.))*exp(-mb*mb*60.),mw=band*(.35+skf(mq*1.6+2.)*1.1)*(1.-.7*dust);
  vec3 st=starL(d,70.,.028,.07,2.8)+starL(d,150.,.045,.1,1.5)+starL(d,300.,.06+.3*mw,.17,.75)+starL(d,520.,.05+.55*mw,.26,.4);
  // thin high cloud drifting across, veiling the stars and catching the moon
  vec2 cp=d.xz/(d.y+.25)*1.3+vec2(uSkyT*.006,uSkyT*.003);float cloud=smoothstep(.5,.85,skf(cp))*.6*smoothstep(0.,.2,d.y);
  c+=(st*2.+mw*vec3(.5,.56,.8)*.14)*uStars*hz*(1.-cloud)*(1.-disc)*(1.-.8*pow(m,40.));
  c+=cloud*(uSkyB*.5+uMoonC*(.04+.5*pow(m,8.)))*.6;
  // a shooting star now and then
  float sid=floor(uSkyT/7.),sp=fract(uSkyT/7.)*7./.8;if(sp<1.&&h11(sid)>.45){vec3 a=normalize(vec3(h11(sid+.3)*2.-1.,.45+h11(sid+.6)*.5,h11(sid+.9)*2.-1.)),v=normalize(cross(a,vec3(h11(sid+1.3)-.5,1.,h11(sid+1.7)-.5)));
   vec3 hd=normalize(a+v*sp*.3);float al=clamp(dot(d-hd,-v),0.,.09),pr=length(d-hd+v*al);c+=vec3(.9,.95,1.)*exp(-pr*pr/2.5e-6)*(1.-al/.09)*sin(sp*3.14159)*3.*uStars*hz;}}
 return c;}
float fn2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y);}
float fn3(vec3 p){float z=floor(p.z),f=fract(p.z);f=f*f*(3.-2.*f);return mix(fn2(p.xy+z*17.31),fn2(p.xy+(z+1.)*17.31),f);}
uniform float uShow;   // over the laser pond: the mist churns, the air folds it over itself, and it comes in strong banks and weak gaps that drift through the beams
float fcl(vec3 p,float gy,float tm){float h=p.y-gy,s=uShow;vec2 q=p.xz*.06+vec2(tm*.011,tm*.006);
 if(s>0.){vec2 wq=q*1.7+h*.13;q+=s*.85*(vec2(fn2(wq+vec2(tm*.016,-tm*.011)),fn2(wq+vec2(7.3-tm*.014,tm*.018)))-.5);q+=s*.05*(vec2(fn2(wq*3.1+vec2(-tm*.04,tm*.03)),fn2(wq*3.1+vec2(3.1+tm*.033,tm*.042)))-.5);}
 float pt=1.;if(s>0.){float pa=fn2(q*1.1+vec2(-tm*.022,tm*.016)+h*.2+11.),pb=fn2(q*2.4+vec2(tm*.028,-tm*.022)+h*.4+3.);pt=mix(1.,.45+1.2*smoothstep(.15,.85,pa*.75+pb*.25),s);}
 float a=fn2(q+h*.09),b=fn2(q*2.6-vec2(tm*.017,-tm*.01)+h*.21+5.3),c=fn2(q*6.5+vec2(tm*.03,0.)+h*.5);return smoothstep(.47-.13*s,.74+.03*s,a*.62+b*.3+c*(.16-.08*s))*pt*exp(-max(h-3.,0.)*.15)*smoothstep(-1.5,.3,h);}
in vec3 vW;uniform sampler2D uLit;uniform vec4 uLzA[12],uLzB[12];uniform float uLzN,uFestY,uLantern,uPondL,uT,uRefl,uRip,uSsr,uCur,uWGlow,uGlowK,uCamZ,uMurk,uFish,uFlat;uniform vec2 uWv[4];out vec4 o;
float n2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y);}
float boil(vec2 p){vec2 c=floor(p/9.),f=(p/9.-c);vec2 o=vec2(h21(c+3.1),h21(c+7.7))*.6+.2;return step(.68,h21(c+11.3))*smoothstep(1.6,.25,length(f-o)*9.);}
float gFw;float wh(vec2 p){float t=uT;return n2(p*1.7+vec2(t*.21,t*.13)+uCur*t)*.55*smoothstep(.9,.3,gFw*1.7)+n2(p*4.1-vec2(t*.3,-t*.22)+uCur*t*2.)*.3*smoothstep(.9,.3,gFw*4.1)+n2(p*9.+vec2(t*.5,t*.4))*.15*smoothstep(.9,.3,gFw*9.);}
void main(){vec2 uv=gl_FragCoord.xy/uRes;float sd=texture(gD,uv).r;if(gl_FragCoord.z>sd)discard;float fl=lin(sd),sl=lin(gl_FragCoord.z),thick=fl-sl;
 vec3 P=vW;gFw=length(fwidth(P.xz));vec2 e=vec2(.03,0.);float h0=wh(P.xz);vec2 g=vec2(wh(P.xz+e.xy)-h0,wh(P.xz+e.yx)-h0)/e.x;
 // rings from raindrop-like touches
 for(int i=0;i<3;i++){vec2 c=floor(P.xz/2.3+float(i)*.37)+.5;float ph=fract(uT*.16+h21(c+float(i)*7.));vec2 cc=(c+(vec2(h21(c+1.),h21(c+2.))-.5)*.7-float(i)*.37)*2.3;float r=distance(P.xz,cc);float rq=(r-ph*1.4)*5.;float w=sin((r-ph*1.4)*38.)*exp(-rq*rq)*(1.-ph)*step(.5,h21(c+5.+float(i)))*smoothstep(.9,.3,gFw*6.);g+=normalize(P.xz-cc+1e-4)*w*.8;}
 {vec2 c=floor(P.xz/9.)+.5;float ph=fract(uT*.07+h21(c));vec2 cc=(c+(vec2(h21(c+1.),h21(c+2.))-.5)*.6)*9.;float r=distance(P.xz,cc),rq=(r-ph*3.5)*2.5;g+=normalize(P.xz-cc+1e-4)*sin((r-ph*3.5)*16.)*exp(-rq*rq)*(1.-ph)*1.6*smoothstep(.9,.3,gFw*2.5);}
 float bo=uMurk<0.?boil(P.xz)*smoothstep(.3,.8,thick):0.;if(bo>0.){vec2 bq=P.xz*4.5;float bt=uT*3.5;g+=bo*14.*vec2(n2(bq+vec2(bt,0.))-n2(bq-vec2(bt,1.7)),n2(bq.yx+vec2(0.,bt))-n2(bq.yx-vec2(2.3,bt)));}
  vec3 N=normalize(vec3(-g.x*uRip*.12,1.,-g.y*uRip*.12));vec3 V=normalize(uCam-P);vec3 R=reflect(-V,N);R.y=abs(R.y)+.02;R=normalize(R);
 vec3 refl=sky(R)*.9*(1.-.8*uFlat);float hit=0.;
 if(uSsr>0.){float j=ign(gl_FragCoord.xy);float s=.15,ps=0.;int n=int(uSsr);for(int i=0;i<n;i++){float t=s*(1.+j*.1);vec3 sp=P+R*t;vec4 q=uVPj*vec4(sp-uO,1.);if(q.w<=0.)break;vec3 c=q.xyz/q.w*.5+.5;if(c.x<0.||c.x>1.||c.y<0.||c.y>1.)break;
   float dd=lin(texture(gD,c.xy).r),zd=lin(c.z);if(zd>dd+.02&&dot(texture(g0,c.xy).rgb,vec3(1.))<.002){ps=t;s*=1.28;continue;}if(zd>dd+.02){if(zd<dd+.55+t*.14){float lo=ps,hi=t;vec2 hu=c.xy;for(int k=0;k<9;k++){float m=(lo+hi)*.5;vec4 q2=uVPj*vec4(P+R*m-uO,1.);vec3 c2=q2.xyz/q2.w*.5+.5;if(lin(c2.z)>lin(texture(gD,c2.xy).r)+.02&&dot(texture(g0,c2.xy).rgb,vec3(1.))>=.002){hi=m;hu=c2.xy;}else lo=m;}
     vec2 ed=smoothstep(vec2(0.),vec2(.08),hu)*smoothstep(vec2(1.),vec2(.92),hu);float sy=(.012+.03*uRip)*(1.-.85*uFlat)*clamp(hi*.2,.1,1.)*clamp(7./sl,.12,1.),sx=sy*.22;vec3 rc=vec3(0.);float rw=0.;for(int k=-4;k<=4;k++){float fk=float(k)/4.,g1=exp(-fk*fk*2.2);for(int m=-1;m<=1;m++){vec2 tu=hu+vec2(float(m)*sx,fk*sy*1.3);vec4 s4=texture(uLit,tu);if(uPondL>0.&&dot(texture(g0,tu).rgb,vec3(1.))<.002)continue;vec3 sc=s4.rgb*clamp(1.-s4.a/max(dot(s4.rgb,vec3(.3333)),1e-4),0.,1.);float wk=g1*(m==0?1.:.5)/(1.+dot(sc,vec3(.3,.5,.2))*1.5);rc+=sc*wk;rw+=wk;}}rc/=max(rw,1e-4);float fd=smoothstep(dd+.55+t*.14,dd+.3+t*.1,zd)*smoothstep(.14,.4,wpos(hu,texture(gD,hu).r).y-P.y);refl=mix(refl,rc*1.35,ed.x*ed.y*fd);hit=1.;}break;}ps=t;s*=1.28;}}
 // the laser fans mirrored in the water, worked out exactly: each fan is a flat sheet of beams from one point, so the mirrored
 // line of sight meets it at one place, and how far that place lies from the nearest beam says how bright it is. The beams
 // sweep and nod here as they do in the air, show only where they pass through mist, and are drawn a little thicker.
 {int nf=int(uLzN);float fp=gFw*.7;vec3 R0=R;R=normalize(mix(reflect(-V,vec3(0.,1.,0.)),R0,.07));R.y=abs(R.y)+.02;R=normalize(R);for(int i=0;i<nf;i++){vec4 A=uLzA[i],B=uLzB[i];float sv=B.z*40.,yw=A.w+B.y*sin(uT*.45+sv),nd=B.y*.3*(.5+.5*sin(uT*.37+sv*1.7)),c=cos(yw),s=sin(yw),cn=cos(nd),sn=sin(nd);
   vec3 q=P-A.xyz,o=vec3(c*q.x-s*q.z,q.y,s*q.x+c*q.z),d=vec3(c*R.x-s*R.z,R.y,s*R.x+c*R.z);o=vec3(cn*o.x+sn*o.y,-sn*o.x+cn*o.y,o.z);d=vec3(cn*d.x+sn*d.y,-sn*d.x+cn*d.y,d.z);o.y-=.3;
   const vec3 pn=vec3(.29552,-.95534,.30571);float dn=dot(d,pn);if(abs(dn)<1e-4)continue;float t=-dot(o,pn)/dn;if(t<=0.||t>70.)continue;vec3 X=o+d*t;float al=X.x/.95534,be=X.z;if(al<=0.)continue;
   float a=atan(be,al),rho=length(X);if(abs(a)>.66||rho>40.)continue;float kk=(a/1.25+.5)*3.,dl=abs(fract(kk+.5)-.5)*(1.25/3.)*rho,w=.026+.0016*rho,w2=max(w,fp*(1.+t*.12));
   vec3 Xw=P+R*t;float m=fcl(Xw,uFestY,uT),sw=fn2(Xw.xz*1.7+Xw.y*1.3+uT*.06),k=m*(.45+1.7*sw*sw)*1.5;vec3 bc=hsv(B.x,.88,1.);bc=mix(bc,pow(bc,vec3(2.2)),min(uShow*2.,1.));
   {float tw=a/1.25+.5,e=abs((tw<.5?tw:tw-.66667)*6.-1.),ry=rho/38.;if(e<1.&&abs(tw-.5)>.16667&&ry<1.){vec3 q3=Xw*.3+vec3(uT*.0072,-uT*.003,uT*.0048);float d3=fn3(q3*2.3+(fn3(q3*1.2)-.5)*2.)*.6+fn3(q3*5.9+2.)*.4;refl+=bc*uLantern*.9*(.06+.11*smoothstep(.3,.7,d3))*(.4+.6*smoothstep(.05,.6,m))*smoothstep(.95,.4,ry)*smoothstep(.01,.06,ry)*(1.+.6*smoothstep(.4,0.,ry))*(.82+.45*e*e*e*e*e)*(1.-.8*hit);}}   // the sheet of lit smoke between the beams, mirrored too
   if(k<.025)continue;
   float kb=smoothstep(.025,.12,k)*mix(.7,min(k,1.3),.3),gq=dl*dl/(w2*w2);refl+=bc*uLantern*.3*kb*exp(-gq*gq*1.4)*(w/w2)*smoothstep(40.,30.,rho)*(1.-.8*hit);}R=R0;}
 vec2 uvr=uv+N.xz*.035*clamp(thick,0.,1.);if(texture(gD,uvr).r<gl_FragCoord.z)uvr=uv;float th2=lin(texture(gD,uvr).r)-sl;vec3 under=texture(uLit,uvr).rgb;
 float cl=min(max(-uMurk,0.),1.),mk=max(uMurk,0.);vec3 spc=mix(vec3(.02,.25,.17),vec3(.008,.12,.3),clamp(-uMurk-1.,0.,1.));under*=exp(-max(th2,0.)*mix(vec3(2.6,1.5,1.3),vec3(1.1,.22,.2),cl));under=mix(under,under*vec3(.4,.58,.2)+vec3(.002,.007,.002)*(1.-exp(-max(th2,0.)*3.)),mk);if(cl>0.){float dp=1.-exp(-max(th2,0.)*1.1);vec2 bp=P.xz+N.xz*.3;float sand=smoothstep(.55,.8,n2(bp*.9+vec2(uT*.05,0.)))*(.6+.4*sin(uT*1.7+n2(bp*3.)*9.));under+=cl*(spc*dp+vec3(.05,.3,.27)*sand*dp*.5)*(.35+uWGlow*.9+uSkyB.g*4.)+spc*dp*.3;}under+=uSkyB*.15*(1.-exp(-max(th2,0.)*.8));
 if(uFish>0.){vec2 fp=P.xz+N.xz*.25;float dm=smoothstep(.25,.7,th2);for(int i=0;i<2;i++){vec2 g2=fp/5.5+float(i)*.5,c=floor(g2);float hs=h21(c+float(i)*13.);if(hs<.35)continue;vec2 cc=(c+.5-float(i)*.5)*5.5;float rad=1.+1.1*h21(c+3.),spd=(.25+.3*h21(c+5.))*(hs>.67?1.:-1.),sz=.7+.8*h21(c+9.);
   for(int j=0;j<3;j++){float a=uT*spd+hs*40.-float(j)*.42*sign(spd)*sz/rad,rr=rad+float(j)*.22*(float(j)-1.5);vec2 ctr=cc+vec2(cos(a),sin(a))*rr,tg=vec2(-sin(a),cos(a))*sign(spd),d=fp-ctr;float al=dot(d,tg)/sz,ac=dot(d,vec2(tg.y,-tg.x))/sz+sin(al*7.-uT*6.+float(j))*.035*(1.-al*2.);
    float body=exp(-(al*al/.05+ac*ac/.0035)),tail=exp(-((al+.3)*(al+.3)/.008+ac*ac/.012))*.6;under+=hsv(uHue+(h21(c+7.)-.5)*uSpread,uSat*.85,1.)*(body+tail+exp(-dot(d,d)/(sz*sz)*3.)*.05)*uFish*dm*.9;}}}
 if(bo>0.)under=mix(under,vec3(.42,.62,.6)*(.3+uWGlow*.8+uSkyB.g*4.),bo*(.25+.6*smoothstep(.45,.8,n2(P.xz*6.+vec2(uT*2.7,-uT*3.1)))));
)GLSL"
R"GLSL(  float fr=.025+.975*pow(1.-max(dot(N,V),0.),5.);float kr=clamp(max(fr,.3+.35*uRefl)*(.45+uRefl*.9),0.,1.);kr=mix(kr,max(kr,.85),uFlat);kr*=smoothstep(0.,.12,thick)*(1.-.45*min(max(-uMurk,0.),1.));vec3 col=mix(under,refl,kr);
 col+=pal(.5)*(1.-.8*min(max(-uMurk,0.),1.))*uWGlow*uGlowK*(.03+.22*(1.-exp(-max(th2,0.)*2.5)))*(.8+.2*h0);float glint=pow(max(dot(reflect(-V,N),uMoonD),0.),350.);col+=uMoonC*glint*6.*(1.-.9*uFlat);
 o=vec4(col,clamp(thick*14.,0.,1.)*(1.-smoothstep(90.,106.,vW.z-uCamZ)));}
)GLSL";

static const char* const ATMO_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
uniform sampler2D g0,g1,g2,gD;uniform mat4 uIVP,uVPj;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform vec3 uCam;uniform vec2 uRes;uniform float uFrame;
vec3 wpos(vec2 uv,float d){vec4 p=uIVP*vec4(uv*2.-1.,d*2.-1.,1.);return p.xyz/p.w+uO;}
float ign(vec2 p){return fract(52.9829189*fract(dot(p+uFrame*5.588238,vec2(.06711056,.00583715))));}
uniform vec3 uSkyA,uSkyB,uMoonD,uMoonC;uniform float uStars,uSkyT;
float skn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1.,0.)),f.x),mix(h21(i+vec2(0.,1.)),h21(i+vec2(1.,1.)),f.x),f.y);}
float skf(vec2 p){return skn(p)*.5+skn(p*2.1+7.3)*.3+skn(p*4.3+1.7)*.2;}
float h31(vec3 p){p=fract(p*.1031);p+=dot(p,p.zyx+31.32);return fract((p.x+p.y)*p.z);}
// one layer of stars: a few bright and many faint, warm to blue-white, twinkling more near the horizon
vec3 starL(vec3 d,float S,float prob,float rad,float amp){vec3 q=d*S,ci=floor(q);float h=h31(ci);if(h>prob)return vec3(0.);
 vec3 o=vec3(h31(ci+11.3),h31(ci+23.7),h31(ci+37.1))*.6+.2;float r=length(q-ci-o),b=h31(ci+51.9);b*=b;b=b*b*b*4.+.05;
 float tw=1.+.35*sin(uSkyT*(1.5+h*90.)+h*600.)*smoothstep(.9,.2,d.y),t=h31(ci+71.3);
 vec3 col=mix(mix(vec3(1.,.72,.5),vec3(1.,.95,.88),smoothstep(0.,.35,t)),vec3(.72,.82,1.),smoothstep(.55,1.,t));
 return col*(amp*b*tw*exp(-r*r/(rad*rad)));}
vec3 sky(vec3 d){float y=max(d.y,0.);vec3 c=mix(uSkyB,uSkyA,pow(y,.6));float m=max(dot(d,uMoonD),0.);
 // the moon: a halo, then a disc with seas and a darker limb
 c+=uMoonC*(pow(m,900.)*1.2+pow(m,60.)*.25+pow(m,6.)*.06);
 float x=1.-m,x0=2.6e-4,disc=1.-smoothstep(x0*.8,x0,x);
 if(disc>0.){vec3 tx=normalize(cross(uMoonD,vec3(0.,1.,0.))),ty=cross(tx,uMoonD);vec2 mu=vec2(dot(d,tx),dot(d,ty))/.0228;float limb=sqrt(max(1.-dot(mu,mu),0.)),sea=smoothstep(.42,.62,skf(mu*1.7+3.));c=mix(c,uMoonC*(4.+7.*limb)*(1.-.5*sea),disc);}
 if(uStars>0.&&d.y>0.){float hz=smoothstep(0.,.28,d.y);
  // the Milky Way: a band of glow with dust lanes, where the faint stars crowd
  vec3 mwN=normalize(vec3(.42,.38,-.82)),mwT=normalize(cross(mwN,vec3(0.,1.,0.)));float mb=dot(d,mwN);vec2 mq=vec2(atan(dot(d,mwT),dot(d,cross(mwN,mwT)))*2.2,mb*5.);
  float band=exp(-mb*mb*14.),dust=smoothstep(.35,.7,skf(mq*vec2(1.1,3.)+9.))*exp(-mb*mb*60.),mw=band*(.35+skf(mq*1.6+2.)*1.1)*(1.-.7*dust);
  vec3 st=starL(d,70.,.028,.07,2.8)+starL(d,150.,.045,.1,1.5)+starL(d,300.,.06+.3*mw,.17,.75)+starL(d,520.,.05+.55*mw,.26,.4);
  // thin high cloud drifting across, veiling the stars and catching the moon
  vec2 cp=d.xz/(d.y+.25)*1.3+vec2(uSkyT*.006,uSkyT*.003);float cloud=smoothstep(.5,.85,skf(cp))*.6*smoothstep(0.,.2,d.y);
  c+=(st*2.+mw*vec3(.5,.56,.8)*.14)*uStars*hz*(1.-cloud)*(1.-disc)*(1.-.8*pow(m,40.));
  c+=cloud*(uSkyB*.5+uMoonC*(.04+.5*pow(m,8.)))*.6;
  // a shooting star now and then
  float sid=floor(uSkyT/7.),sp=fract(uSkyT/7.)*7./.8;if(sp<1.&&h11(sid)>.45){vec3 a=normalize(vec3(h11(sid+.3)*2.-1.,.45+h11(sid+.6)*.5,h11(sid+.9)*2.-1.)),v=normalize(cross(a,vec3(h11(sid+1.3)-.5,1.,h11(sid+1.7)-.5)));
   vec3 hd=normalize(a+v*sp*.3);float al=clamp(dot(d-hd,-v),0.,.09),pr=length(d-hd+v*al);c+=vec3(.9,.95,1.)*exp(-pr*pr/2.5e-6)*(1.-al/.09)*sin(sp*3.14159)*3.*uStars*hz;}}
 return c;}
uniform sampler2D uLit,uShaftT,uSoft;uniform vec3 uFogC,uFogC2,uShaftC;uniform float uFogD,uMistD,uMistY,uShaft,uBack,uWMist,uFest,uPondL,uPondH,uLzK;out vec4 o;
// the outline of far trees: spires with tiers of boughs, and round crowns built of a few lumps on a trunk
float ftree(float az,float y0,float fq,float sd,float sc){float tc=az*fq,t0=floor(tc),m=0.;
 for(int i=-1;i<=1;i++){float ti=t0+float(i),r1=h11(ti*1.7+sd),r2=h11(ti*3.1+sd),r3=h11(ti*5.3+sd);if(r1<.22)continue;
  float ht=(.07+.15*r2)*sc,y=y0/ht;if(y<0.||y>1.1)continue;float x=(tc-ti-.5-(r3-.5)*.6)/fq/ht,ax=abs(x),s;
  if(r1>.62){float tier=fract(y*(5.+3.*r3)+r2),w=.25*(1.-y)*(.6+.4*(1.-tier))+.012;s=smoothstep(w,w*.7-.004,ax)*step(y,1.);}
  else{s=smoothstep(.022,.012,ax)*step(y,.5);for(int k=0;k<4;k++){float fk=float(k);vec2 c=vec2((h11(ti*7.1+fk*3.3+sd)-.5)*.36,.48+.13*fk+.08*h11(ti+fk*1.9+sd));float rr=.2-.03*fk+.05*h11(ti*2.3+fk+sd);
    vec2 q=vec2(x-c.x,y-c.y);s=max(s,smoothstep(rr,rr*.8,length(q)+.022*sin(atan(q.y,q.x)*7.+ti+fk)));}}
  m=max(m,s);}return m;}
float bn(float x){float i=floor(x),f=fract(x);f=f*f*(3.-2.*f);return mix(h11(i),h11(i+1.),f);}
void main(){vec2 uv=gl_FragCoord.xy/uRes;float d=texture(gD,uv).r;vec3 P=wpos(uv,min(d,.99999));vec3 rd=P-uCam;float T=length(rd);rd/=T;vec3 col=texture(uLit,uv).rgb;
 if(d>=1.){col=sky(rd);T=160.;}
 float k=.55,a=exp(-k*max(uCam.y-uMistY,-3.)),by=rd.y*k;float mi=uMistD*a*(abs(by)>1e-4?(1.-exp(-by*T))/by:T);float od=uFogD*T+mi;float tr=exp(-od);
 float m=max(dot(rd,uMoonD),0.);vec3 fc=mix(uFogC2,uFogC,exp(-T*.03))+uMoonC*pow(m,8.)*.05;
 col=col*tr+fc*(1.-tr);
 // the far forest's outline is drawn before the mist, so mist lies over it as it does over real far trees
 if(d>=1.&&uBack>0.){float az=atan(rd.x,rd.z);float n1=bn(az*5.)+.5*bn(az*13.+3.),hill=.02+.085*n1;float m=smoothstep(hill+.012,hill-.004,rd.y)*.55;
  if(rd.y<.45){m=max(m,ftree(az,rd.y-hill+.02,37.,5.,.6)*.3);m=max(m,ftree(az,rd.y-hill+.025,21.,0.,1.)*.45);}
  col=mix(col,col*.3,m*uBack);vec2 gcell=vec2(floor(az*150.),floor(rd.y*150.));float gs=h21(gcell);if(gs>.93&&rd.y<hill+.07&&rd.y>-.02)col+=hsv(uHue+(h21(gcell+3.)-.5)*uSpread,uSat,1.)*.05*uBack*smoothstep(.5,.1,length(fract(vec2(az,rd.y)*150.)-.5));}
 if(uWMist>0.||uFest>0.){vec4 sm=texture(uShaftT,uv);float mt=1.-exp(-sm.b*.5);vec3 mc=(uFogC*1.7+uSkyB*.3+uMoonC*(.3+1.8*pow(m,4.)+.5*pow(m,1.5))*(sm.g/max(sm.b,1e-4)))*(1.-.6*uPondL);float sf=uPondL>0.?0.:clamp(sm.a/max(sm.b,1e-4),0.,1.);if(sf>0.){vec3 nb=texture(uSoft,uv).rgb;mc+=sf*min(nb,vec3(1.5))*.9*(1.-.85*min(uFest,1.));}if(uFest>0.){vec3 bl=texture(uSoft,uv).rgb;mc+=min(bl,vec3(1.4))*min(uFest,1.)*.85;}col=mix(col,mc,mt);if(uPondL>0.){vec3 bc=hsv(uPondH,.88,1.);bc=mix(bc,pow(bc,vec3(2.2)),.6);col=mix(col,bc*1.25+col*.25,clamp(sm.a*uLzK,0.,.85)*uPondL);}}
 if(uShaft>0.){float acc=texture(uShaftT,uv).r;col+=uShaftC*acc*uShaft*(.006+.05*pow(m,5.)+.02*pow(m,1.5))*(uFogD*14.+.25);}
 o=vec4(col,1.);}
)GLSL";

static const char* const PART_VS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
uniform mat4 uVP;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform vec3 uCam;uniform float uT,uKind,uCount,uSize,uDrift,uHi,uHiAmt,uPx,uStartle;uniform vec4 uWat;uniform float uSwarm;uniform sampler2D uSoft;out vec4 vC;out float vS;
void main(){float id=float(gl_VertexID);vec3 h=vec3(h11(id*1.31+uKind*7.),h11(id*2.17+3.+uKind),h11(id*3.73+7.));vec3 box=uKind<.5?vec3(26.,9.,34.):vec3(30.,3.4,40.);float ef=1.;
 float t=uT*(uKind<.5?uDrift:1.);vec3 p=h*box+vec3(sin(t*.3+id)*.6+t*.12,t*(uKind<.5?.07:0.)+sin(t*.5+id*1.7)*.25,cos(t*.23+id*.7)*.6);
 if(uKind>.5)p+=vec3(sin(uT*.7+id*2.3),sin(uT*.9+id)*.35,cos(uT*.6+id*1.3))*1.2;
 vec3 o0=uCam-box*vec3(.5,.25,.2);if(uKind>.5)o0.y=uCam.y-1.5;p=mod(p-o0,box)+o0;if(uKind>.5&&uKind<1.5){vec3 e=(p-o0)/box;ef=smoothstep(0.,.15,e.y)*smoothstep(1.,.85,e.y)*smoothstep(0.,.06,e.x)*smoothstep(1.,.94,e.x)*smoothstep(1.,.9,e.z);}if(uKind>.5&&uKind<1.5&&id<uCount*.62){float k=floor(id/9.);vec3 hk=vec3(h11(k*1.7+1.),h11(k*2.9+5.),h11(k*4.1+9.));vec3 c=hk*box+vec3(sin(uT*.11+k)*2.5,sin(uT*.2+k)*.25,cos(uT*.09+k*1.7)*2.5);c=mod(c-o0,box)+o0;{vec3 e=(c-o0)/box;ef=smoothstep(0.,.2,e.y)*smoothstep(1.,.8,e.y)*smoothstep(0.,.06,e.x)*smoothstep(1.,.94,e.x)*smoothstep(1.,.9,e.z);}float a=uT*(.8+h.x*1.7)*(h.z>.5?1.:-1.)+id*2.4,rr=.15+.55*h.y;vec3 ax=normalize(vec3(h.z-.5,.8,h.x-.5)),u=normalize(cross(ax,vec3(1.,0.,0.))),v=cross(ax,u);p=c+(u*cos(a)+v*sin(a))*rr+vec3(0.,sin(uT*1.3+id)*.1,0.);}if(uKind>1.5){float an=h.x*6.283,rw=sqrt(h.z)*uWat.w;vec2 xz=vec2(cos(an),sin(an))*rw;if(fract(id*.5)<.25){float sw=floor(h.x*5.),sa=sw*2.4+uT*.04*(1.+sw*.3);xz=vec2(cos(sa),sin(sa))*uWat.w*.5+vec2(cos(id*2.4),sin(id*2.4))*sqrt(h.z)*uWat.w*.3;}p=vec3(uWat.x+xz.x,uWat.y+.14+h.y*h.y*1.7,uWat.z+xz.y)+vec3(sin(uT*.5+id*2.3),sin(uT*.7+id)*.22,cos(uT*.43+id*1.3))*.55;
  if(uSwarm>.5){float g=floor(id/22.);vec3 hg=vec3(h11(g*1.7+1.),h11(g*2.9+5.),h11(g*4.1+9.));float sa=hg.x*6.283+uT*(.05+.07*hg.y)*(hg.z>.5?1.:-1.),rg=uWat.w*(.12+.75*hg.z)*(1.+.25*sin(uT*.13+g));vec3 cg=vec3(uWat.x+cos(sa)*rg,uWat.y+.5+hg.y*1.6+.4*sin(uT*.3+g*2.),uWat.z+sin(sa)*rg);float a2=uT*(1.+h.x*2.)*(h.z>.5?1.:-1.)+id*2.4,rr=.25+1.1*h.y*h.y;vec3 ax=normalize(vec3(h.z-.5,.8,h.x-.5)),u2=normalize(cross(ax,vec3(1.,0.,0.))),v2=cross(ax,u2);p=cg+(u2*cos(a2)+v2*sin(a2))*rr;}}   // over the islands' water the fireflies gather in swarms that travel round the lake together
 if(uKind>.5&&uKind<2.5)p+=(h-.5)*vec3(1.6,.9,1.6)*uStartle;
 if(uKind>2.5){vec3 bx=vec3(26.,9.,34.),ob=uCam-bx*vec3(.5,.3,.2);p=h*bx+vec3(sin(uT*.7+id)*.5+sin(uT*.23+id*.3),-uT*(.25+.25*h.x),cos(uT*.6+id*1.3)*.5);p=mod(p-ob,bx)+ob;}
 vec4 q=uVP*vec4(p-uO,1.);gl_Position=q;float tw=uKind<.5?.5+.5*sin(uT*1.3+id*5.):pow(max(0.,sin(uT*(.8+h.x)+id*9.)),3.);if(uKind>.5)tw=.3+.7*tw;
 float sz=uKind<.5?(.012+.03*h.y*h.y)*uSize:uKind>1.5?.1:.07;gl_PointSize=clamp(sz*uPx/max(q.w,.1),1.,64.);vS=gl_PointSize;
 vec3 c=uKind<.5?mix(vec3(.7,.85,1.),pal(h.z),.6)*(.25+.5*tw)*(1.+uHi*uHiAmt*3.):(uKind>1.5?vec3(.25,.7,1.):vec3(1.,.68,.24))*tw*(1.2+uHi*uHiAmt*3.)*(uKind>1.5?1.7:1.);
 if(uKind>.5&&uKind<2.5)c*=(1.+uStartle*1.5)*ef;if(uKind>2.5){c=mix(vec3(.2,.26,.06),vec3(.3,.17,.04),h.z)*(.25+.75*abs(sin(uT*(1.5+h.x*2.)+id)));gl_PointSize=clamp(.07*uPx/max(q.w,.1),1.,40.);vS=gl_PointSize;}
 if(uKind<.5||uKind>2.5){vec3 amb=min(textureLod(uSoft,clamp(q.xy/max(q.w,.01)*.5+.5,0.,1.),0.).rgb,vec3(1.6));c+=amb*(uKind<.5?.9*(.4+.6*tw):.45);}   // spores and drifting leaves catch the light of whatever glows around them
 vC=vec4(c,q.w);if(id>=uCount)gl_Position=vec4(2.,2.,2.,1.);}
)GLSL";

static const char* const SHEET_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
in vec3 vW,vN;in vec2 vUV;in vec4 vE,vI;in float vH;uniform sampler2D gD;uniform vec2 uRes;uniform vec3 uCam;uniform float uT,uFestY,uLantern;out vec4 o;
float fn2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y);}
float fn3(vec3 p){float z=floor(p.z),f=fract(p.z);f=f*f*(3.-2.*f);return mix(fn2(p.xy+z*17.31),fn2(p.xy+(z+1.)*17.31),f);}
uniform float uShow;   // over the laser pond: the mist churns, the air folds it over itself, and it comes in strong banks and weak gaps that drift through the beams
float fcl(vec3 p,float gy,float tm){float h=p.y-gy,s=uShow;vec2 q=p.xz*.06+vec2(tm*.011,tm*.006);
 if(s>0.){vec2 wq=q*1.7+h*.13;q+=s*.85*(vec2(fn2(wq+vec2(tm*.016,-tm*.011)),fn2(wq+vec2(7.3-tm*.014,tm*.018)))-.5);q+=s*.05*(vec2(fn2(wq*3.1+vec2(-tm*.04,tm*.03)),fn2(wq*3.1+vec2(3.1+tm*.033,tm*.042)))-.5);}
 float pt=1.;if(s>0.){float pa=fn2(q*1.1+vec2(-tm*.022,tm*.016)+h*.2+11.),pb=fn2(q*2.4+vec2(tm*.028,-tm*.022)+h*.4+3.);pt=mix(1.,.45+1.2*smoothstep(.15,.85,pa*.75+pb*.25),s);}
 float a=fn2(q+h*.09),b=fn2(q*2.6-vec2(tm*.017,-tm*.01)+h*.21+5.3),c=fn2(q*6.5+vec2(tm*.03,0.)+h*.5);return smoothstep(.47-.13*s,.74+.03*s,a*.62+b*.3+c*(.16-.08*s))*pt*exp(-max(h-3.,0.)*.15)*smoothstep(-1.5,.3,h);}
void main(){if(!(vE.x>28.5&&vE.x<29.5&&vE.y>5.8&&vE.y<5.95))discard;float tw=atan(vUV.y,vUV.x)/1.25+.5,ry=sqrt(vUV.x*vUV.x+1.1024*vUV.y*vUV.y+.18914*vUV.x*vUV.y)/38.;if(texture(gD,gl_FragCoord.xy/uRes).r<gl_FragCoord.z)discard;float k=0.,ek=1.;
float m=fcl(vW,uFestY,uT),tm=uT*.012;vec3 q=vW*.3+vec3(tm*.6,-tm*.25,tm*.4);
    vec3 w1=vec3(fn3(q*1.2),fn3(q*1.2+vec3(7.3,1.7,4.1)),fn3(q*1.2+vec3(2.9,9.2,5.5)))-.5;q+=w1*2.;vec3 w2=vec3(fn3(q*2.6+tm),fn3(q*2.6+vec3(3.1,6.3,1.2)-tm),fn3(q*2.6+vec3(8.4,.6,2.7)))-.5;q+=w2*.8;
    float d=fn3(q*2.3)*.55+fn3(q*5.9+2.)*.3+fn3(q*15.+4.)*.15,mar=smoothstep(.3,.7,d);
    {float ed=min(min(tw,1.-tw),abs(tw-.5)-.16667);if(ed<=0.||ry>1.)discard;float e=min(abs((tw<.5?tw:tw-.66667)*6.-1.),1.);ek=smoothstep(0.,fwidth(tw)*1.5,ed);k=smoothstep(5.,14.,distance(vW,uCam))*(.06+.11*mar)*(.4+.6*smoothstep(.05,.6,m))*smoothstep(.95,.4,ry)*smoothstep(.01,.06,ry)*(1.+.6*smoothstep(.4,0.,ry))*(.82+.45*e*e*e*e*e);}
 vec3 bc=hsv(fract(vI.x),.88,1.);bc=mix(bc,pow(bc,vec3(2.2)),min(uShow*2.,1.));o=vec4(bc*uLantern*.85*ek*k*smoothstep(.015,.105,k)*(vI.y>0.?min(vI.y,1.):1.),0.);}
)GLSL";

static const char* const PART_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
in vec4 vC;in float vS;uniform sampler2D gD;uniform vec2 uRes;out vec4 o;
void main(){vec2 p=gl_PointCoord-.5;float r=length(p)*2.;float sd=lin(texture(gD,gl_FragCoord.xy/uRes).r);float soft=smoothstep(0.,.3,sd-vC.w);
 if(r>1.)discard;float a=exp(-r*r*9.)*(1.-r)+.04*(1.-r)*(1.-r);o=vec4(vC.rgb*a*soft*min(1.,vS*.6),1.);}
)GLSL";

static const char* const TAA_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
uniform sampler2D g0,g1,g2,gD;uniform mat4 uIVP,uVPj;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform vec3 uCam;uniform vec2 uRes;uniform float uFrame;
vec3 wpos(vec2 uv,float d){vec4 p=uIVP*vec4(uv*2.-1.,d*2.-1.,1.);return p.xyz/p.w+uO;}
float ign(vec2 p){return fract(52.9829189*fract(dot(p+uFrame*5.588238,vec2(.06711056,.00583715))));}
uniform sampler2D uCur,uHist;uniform mat4 uPrevVP;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform float uBlend;out vec4 o;
// the last frame, read with a sharper (Catmull-Rom) filter, so fine detail is not smeared a little more every frame
vec3 hcr(vec2 uv){vec2 sp=uv*uRes,tc=floor(sp-.5)+.5,f=sp-tc;vec2 w0=f*(-.5+f*(1.-.5*f)),w1=1.+f*f*(-2.5+1.5*f),w2=f*(.5+f*(2.-1.5*f)),w3=f*f*(-.5+.5*f);vec2 w12=w1+w2,t0=(tc-1.)/uRes,t3=(tc+2.)/uRes,t12=(tc+w2/w12)/uRes;
 vec3 r=texture(uHist,vec2(t0.x,t0.y)).rgb*w0.x*w0.y+texture(uHist,vec2(t12.x,t0.y)).rgb*w12.x*w0.y+texture(uHist,vec2(t3.x,t0.y)).rgb*w3.x*w0.y
 +texture(uHist,vec2(t0.x,t12.y)).rgb*w0.x*w12.y+texture(uHist,vec2(t12.x,t12.y)).rgb*w12.x*w12.y+texture(uHist,vec2(t3.x,t12.y)).rgb*w3.x*w12.y
 +texture(uHist,vec2(t0.x,t3.y)).rgb*w0.x*w3.y+texture(uHist,vec2(t12.x,t3.y)).rgb*w12.x*w3.y+texture(uHist,vec2(t3.x,t3.y)).rgb*w3.x*w3.y;return max(r,vec3(0.));}
void main(){vec2 uv=gl_FragCoord.xy/uRes;float d=texture(gD,uv).r;vec3 P=wpos(uv,d);vec4 q=uPrevVP*vec4(P-uO,1.);vec2 pu=q.xy/q.w*.5+.5;
 vec3 c=texture(uCur,uv).rgb;vec3 mn=c,mx=c;vec2 px=1./uRes;for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){if(x==0&&y==0)continue;vec3 s=texture(uCur,uv+vec2(x,y)*px).rgb;mn=min(mn,s);mx=max(mx,s);}
 float k=uBlend;if(pu.x<0.||pu.x>1.||pu.y<0.||pu.y>1.||q.w<=0.)k=0.;vec3 h=clamp(hcr(pu),mn,mx);o=vec4(mix(c,h,k),1.);}
)GLSL";

static const char* const DOWN_FS =
R"GLSL(#version 330 core
uniform sampler2D uS;uniform vec2 uPx;uniform float uFirst;out vec4 o;void main(){vec2 uv=gl_FragCoord.xy*uPx*2.;vec3 c=texture(uS,uv+uPx*vec2(-1,-1)).rgb+texture(uS,uv+uPx*vec2(1,-1)).rgb+texture(uS,uv+uPx*vec2(-1,1)).rgb+texture(uS,uv+uPx*vec2(1,1)).rgb;c*=.25;
 if(uFirst>.5){c=min(c,vec3(40.));float l=dot(c,vec3(.3,.5,.2));c*=1./(1.+l*.05);}o=vec4(c,1.);}
)GLSL";

static const char* const UP_FS =
R"GLSL(#version 330 core
uniform sampler2D uS,uB;uniform vec2 uPx;uniform float uMixK;out vec4 o;void main(){vec2 uv=gl_FragCoord.xy*uPx;vec2 p=uPx*.75;
 vec3 c=(texture(uS,uv+p*vec2(-1,-1)).rgb+texture(uS,uv+p*vec2(1,-1)).rgb+texture(uS,uv+p*vec2(-1,1)).rgb+texture(uS,uv+p*vec2(1,1)).rgb)*.25;o=vec4(mix(texture(uB,uv).rgb,c,uMixK),1.);}
)GLSL";

static const char* const POST_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
uniform sampler2D uS,uB1,uB2,uBl,gD;uniform vec2 uRes;uniform float uBloom,uDof,uFocus,uExp,uVig,uGrain,uT,uSharp;out vec4 o;
vec3 aces(vec3 x){return clamp((x*(2.51*x+.03))/(x*(2.43*x+.59)+.14),0.,1.);}
void main(){vec2 uv=gl_FragCoord.xy/uRes;float d=lin(texture(gD,uv).r);vec3 c=texture(uS,uv).rgb;
 if(uSharp>0.){vec2 px=1./uRes;vec3 bl=(texture(uS,uv+vec2(px.x,0.)).rgb+texture(uS,uv-vec2(px.x,0.)).rgb+texture(uS,uv+vec2(0.,px.y)).rgb+texture(uS,uv-vec2(0.,px.y)).rgb)*.25;c=max(c+(c-bl)*uSharp,0.);}
 float coc=d<uFocus?clamp((uFocus-d)/uFocus*uDof*.9,0.,.3):clamp((1./uFocus-1./d)*uDof*5.,0.,1.);coc=max(coc,smoothstep(40.,140.,d)*uDof*.5);vec3 b1=texture(uB1,uv).rgb,b2=texture(uB2,uv).rgb;c=mix(c,mix(b1,b2,smoothstep(.5,1.,coc)),smoothstep(0.,.5,coc));
 c+=texture(uBl,uv).rgb*uBloom;c*=uExp;vec2 q=uv-.5;c*=1.-uVig*dot(q,q)*1.6;c=aces(c);c=pow(c,vec3(1./2.2));c+=(h21(gl_FragCoord.xy+fract(uT)*91.)-.5)*uGrain;o=vec4(c,1.);}
)GLSL";

static const char* const SHAFT_FS =
R"GLSL(#version 330 core

uniform float uHue,uSpread,uSat;
vec3 hsv(float h,float s,float v){vec3 k=.5+.5*cos(6.28318*(h+vec3(0.,2./3.,1./3.)));k=k*k*(3.-2.*k);k/=max(max(k.r,k.g),k.b);return v*mix(vec3(1.),k,s);}
vec3 pal(float h){return hsv(uHue+(h-.5)*uSpread,uSat,1.);}
float h11(float n){return fract(sin(n*127.1)*43758.5453);}
float h21(vec2 p){vec3 q=fract(vec3(p.xyx)*.1031);q+=dot(q,q.yzx+33.33);return fract((q.x+q.y)*q.z);}
const float NEAR=.08,FAR=260.;
float lin(float d){return 2.*NEAR*FAR/(FAR+NEAR-(d*2.-1.)*(FAR-NEAR));}
uniform sampler2D g0,g1,g2,gD;uniform mat4 uIVP,uVPj;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform vec3 uCam;uniform vec2 uRes;uniform float uFrame;
vec3 wpos(vec2 uv,float d){vec4 p=uIVP*vec4(uv*2.-1.,d*2.-1.,1.);return p.xyz/p.w+uO;}
float ign(vec2 p){return fract(52.9829189*fract(dot(p+uFrame*5.588238,vec2(.06711056,.00583715))));}
float fn2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y);}
float fn3(vec3 p){float z=floor(p.z),f=fract(p.z);f=f*f*(3.-2.*f);return mix(fn2(p.xy+z*17.31),fn2(p.xy+(z+1.)*17.31),f);}
uniform float uShow;   // over the laser pond: the mist churns, the air folds it over itself, and it comes in strong banks and weak gaps that drift through the beams
float fcl(vec3 p,float gy,float tm){float h=p.y-gy,s=uShow;vec2 q=p.xz*.06+vec2(tm*.011,tm*.006);
 if(s>0.){vec2 wq=q*1.7+h*.13;q+=s*.85*(vec2(fn2(wq+vec2(tm*.016,-tm*.011)),fn2(wq+vec2(7.3-tm*.014,tm*.018)))-.5);q+=s*.05*(vec2(fn2(wq*3.1+vec2(-tm*.04,tm*.03)),fn2(wq*3.1+vec2(3.1+tm*.033,tm*.042)))-.5);}
 float pt=1.;if(s>0.){float pa=fn2(q*1.1+vec2(-tm*.022,tm*.016)+h*.2+11.),pb=fn2(q*2.4+vec2(tm*.028,-tm*.022)+h*.4+3.);pt=mix(1.,.45+1.2*smoothstep(.15,.85,pa*.75+pb*.25),s);}
 float a=fn2(q+h*.09),b=fn2(q*2.6-vec2(tm*.017,-tm*.01)+h*.21+5.3),c=fn2(q*6.5+vec2(tm*.03,0.)+h*.5);return smoothstep(.47-.13*s,.74+.03*s,a*.62+b*.3+c*(.16-.08*s))*pt*exp(-max(h-3.,0.)*.15)*smoothstep(-1.5,.3,h);}
uniform sampler2DShadow uSh;uniform mat4 uShM;
#ifndef UO
#define UO
uniform vec3 uO;
#endif
uniform float uFest,uFogD,uMistD,uMistY,uShSteps,uT,uWMist,uShOn,uLzN,uPondL;uniform vec4 uWB[8],uWL[8],uLzA[12],uLzB[12];uniform sampler2DArray uWD;out vec4 o;
float n2(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+vec2(1,1)),f.x),f.y);}
float boil(vec2 p){vec2 c=floor(p/9.),f=(p/9.-c);vec2 o=vec2(h21(c+3.1),h21(c+7.7))*.6+.2;return step(.68,h21(c+11.3))*smoothstep(1.6,.25,length(f-o)*9.);}
float vis1(vec3 p){vec4 sp=uShM*vec4(p-uO,1.);if(uShOn>.5&&sp.x>0.&&sp.x<1.&&sp.y>0.&&sp.y<1.&&sp.z<1.)return texture(uSh,sp.xyz);return 1.;}
void main(){vec2 uv=gl_FragCoord.xy/uRes;float d=texture(gD,uv).r;vec3 P=wpos(uv,min(d,.99999));vec3 rd=P-uCam;float T=length(rd);rd/=T;if(d>=1.)T=160.;
 int n=int(uShSteps);float Tm=min(T,46.),j=ign(gl_FragCoord.xy),acc=0.,k=.55;vec2 px=vec2(2.5/2048.);
 if(uShOn>.5)for(int i=0;i<n;i++){float t=Tm*(float(i)+j)/float(n);vec3 p=uCam+rd*t;vec4 sp=uShM*vec4(p-uO,1.);float s=1.;
  if(sp.x>0.&&sp.x<1.&&sp.y>0.&&sp.y<1.&&sp.z<1.)s=(texture(uSh,sp.xyz+vec3(px.x,px.y,0.))+texture(uSh,sp.xyz+vec3(-px.x,px.y,0.))+texture(uSh,sp.xyz+vec3(px.x,-px.y,0.))+texture(uSh,sp.xyz+vec3(-px.x,-px.y,0.)))*.25;
  acc+=s*exp(-(uFogD*t))*(1.+2.*exp(-k*max(p.y-uMistY,0.))*uMistD*8.);}
 // mist that lies on the water: each water has a low drifting bank, lit by the moon where the trees let it through
 float mg=0.,mb=0.,ms=0.;
 if(uWMist>0.)for(int b=0;b<8;b++){vec4 B=uWB[b];vec2 L=uWL[b].xy;float st=uWL[b].z;if(L.y<=0.)continue;float H=.95+5.*st,t0=0.,t1=min(T,120.);
  if(abs(rd.y)>1e-4){float a=(L.x-uCam.y)/rd.y,c=(L.x+H-uCam.y)/rd.y;t0=max(t0,min(a,c));t1=min(t1,max(a,c));}else if(uCam.y<L.x||uCam.y>L.x+H)continue;
  if(abs(rd.x)>1e-4){float a=(B.x-uCam.x)/rd.x,c=(B.z-uCam.x)/rd.x;t0=max(t0,min(a,c));t1=min(t1,max(a,c));}else if(uCam.x<B.x||uCam.x>B.z)continue;
  if(abs(rd.z)>1e-4){float a=(B.y-uCam.z)/rd.z,c=(B.w-uCam.z)/rd.z;t0=max(t0,min(a,c));t1=min(t1,max(a,c));}else if(uCam.z<B.y||uCam.z>B.w)continue;
  if(t1<=t0)continue;int ns=st>.5?14:6;float dt=(t1-t0)/float(ns);
  for(int i=0;i<14;i++){if(i>=ns)break;float t=t0+dt*(float(i)+j);vec3 p=uCam+rd*t;float wd=(texture(uWD,vec3((p.xz-B.xy)/(B.zw-B.xy),float(b))).r*255.-128.)/16.,mk=smoothstep(.2,-1.1,wd);if(mk<=0.)continue;
   float nz=n2(p.xz*.15+vec2(uT*.035,uT*.02))*.65+n2(p.xz*.43-vec2(uT*.05,-uT*.03))*.35,top=.1+.5*nz*nz,hh=p.y-L.x;
   float dn=mk*L.y*smoothstep(.3,.8,nz+.15)*exp(-max(hh,0.)/top*2.)*smoothstep(1.,9.,t);
    if(st>.5){ // steam: separate plumes that rise from spots on the water, lean with the wind and thin out as they climb
     vec2 q=p.xz-vec2(.5,.22)*hh-vec2(uT*.05,uT*.02);float yy=hh*.9-uT*.32,fl=floor(yy),fr=fract(yy);fr=fr*fr*(3.-2.*fr);float n=mix(n2(q*.8+fl*17.3),n2(q*.8+(fl+1.)*17.3),fr),src=n2(p.xz*.24+7.3+vec2(uT*.01,0.));
     dn=smoothstep(.3,-.6,wd)*smoothstep(.6,.82,n*.72+src*.4)*exp(-max(hh,0.)*.6)*smoothstep(0.,.3,hh)*smoothstep(1.,5.,t)*1.1;
     float bp=boil(p.xz-vec2(.3,.13)*hh);if(bp>0.)dn+=smoothstep(.5,-.5,wd)*bp*smoothstep(.3,.62,n*.8+.1)*exp(-max(hh,0.)*.22)*smoothstep(1.,4.,t)*2.2;}
    float w=dn*dt*exp(-uFogD*t)*uWMist;mb+=w;mg+=w*vis1(p);ms+=w*st;}}
 // the festival's drifting clouds of mist, which take the colour of the lights near them
 if(uFest>0.){float t1=min(T,70.),dt=t1/18.;for(int i=0;i<18;i++){float t=dt*(float(i)+j);vec3 p=uCam+rd*t;float dn=fcl(p,uMistY,uT)*smoothstep(1.,6.,t);if(dn<=0.)continue;float w=dn*dt*exp(-uFogD*t)*uFest*.12;mb+=w;mg+=w*vis1(p)*.5;}}
 // the laser pond: between a source's few beams lies a flat sheet of light, seen only as the mist it lights, swirling through it
 float lzs=0.;if(uPondL>0.){int nf=int(uLzN);for(int i=0;i<nf;i++){vec4 A=uLzA[i],B=uLzB[i];float sv=B.z*40.,yw=A.w+B.y*sin(uT*.45+sv),nd=B.y*.3*(.5+.5*sin(uT*.37+sv*1.7)),cy=cos(yw),sy=sin(yw),cn=cos(nd),sn=sin(nd);
   vec3 q=uCam-A.xyz,oo=vec3(cy*q.x-sy*q.z,q.y,sy*q.x+cy*q.z),dd=vec3(cy*rd.x-sy*rd.z,rd.y,sy*rd.x+cy*rd.z);oo=vec3(cn*oo.x+sn*oo.y,-sn*oo.x+cn*oo.y,oo.z);dd=vec3(cn*dd.x+sn*dd.y,-sn*dd.x+cn*dd.y,dd.z);oo.y-=.3;
   const vec3 pn=vec3(.29552,-.95534,.30571);float dnn=dot(dd,pn);if(abs(dnn)<1e-4)continue;float tt=-dot(oo,pn)/dnn;if(tt<=.5||tt>min(T,90.))continue;vec3 X=oo+dd*tt;float al=X.x/.95534;if(al<=0.)continue;float aa=atan(X.z,al),rho=length(X);if(abs(aa)>.63||rho>40.)continue;
   vec3 Xw=uCam+rd*tt;float m=fcl(Xw,uMistY,uT),s1=fn2(Xw.xz*.9+Xw.y*.7+vec2(uT*.11,-uT*.07)),s2=fn2(Xw.xz*2.3-Xw.y*1.1+vec2(-uT*.16,uT*.1)),sw=s1*.65+s2*.35;
   lzs+=(.06+m)*smoothstep(.42,.8,sw)*(.3+.7*sw)*min(.2/abs(dnn),1.4)*smoothstep(.63,.56,abs(aa))*(1.-smoothstep(.96,1.04,(aa/1.25+.5)*3.)*smoothstep(2.04,1.96,(aa/1.25+.5)*3.))*smoothstep(40.,26.,rho)*smoothstep(.3,2.5,rho)*exp(-uFogD*tt);}}
 o=vec4(acc*Tm/float(max(n,1)),mg,mb,uPondL>0.?lzs:ms);}
)GLSL";

static const char* const BLUR_FS =
R"GLSL(#version 330 core
uniform sampler2D uS;uniform vec2 uDir;out vec4 o;void main(){vec2 uv=gl_FragCoord.xy/vec2(textureSize(uS,0));vec4 c=texture(uS,uv)*.2;
 c+=(texture(uS,uv+uDir*1.4)+texture(uS,uv-uDir*1.4))*.17;c+=(texture(uS,uv+uDir*3.3)+texture(uS,uv-uDir*3.3))*.13;c+=(texture(uS,uv+uDir*5.2)+texture(uS,uv-uDir*5.2))*.1;o=c;}
)GLSL";

}
