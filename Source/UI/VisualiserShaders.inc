// Made by tools/visualiser/extract.py from the mockup. Do not edit by hand.
namespace VisShaders
{
static const char* const VS = R"GLSL(#version 330 core
layout(location=0) in vec2 p;out vec2 uv;void main(){uv=p*.5+.5;gl_Position=vec4(p,0,1);})GLSL";
static const char* const INK_STEP = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D prev;uniform float dt,swirl,flow,fade,scale,detail,chaos,comp,swl,cf;uniform vec2 ctr;uniform vec3 vx[6];uniform int nv;uniform vec4 sp[8];uniform vec3 sc[8];uniform int ns;uniform vec4 rip;
void main(){vec2 q=vec2(uv.x*asp,uv.y);vec2 s=q*scale+vec2(ph*.06,-ph*.045);s+=chaos*1.7*(vec2(fbm(s*1.6+vec2(ph*.21,0.)),fbm(s*1.6+vec2(5.2,-ph*.17)))-.5);float e=.015;
 vec2 v=vec2(fbm(s+vec2(0,e))-fbm(s-vec2(0,e)),-(fbm(s+vec2(e,0))-fbm(s-vec2(e,0))))/(2.*e);
 vec2 s2=q*scale*3.4+vec2(-ph*.1,ph*.08)+chaos*vec2(sin(ph*.7),cos(ph*.6));vec2 v2=vec2(fbm(s2+vec2(0,e))-fbm(s2-vec2(0,e)),-(fbm(s2+vec2(e,0))-fbm(s2-vec2(e,0))))/(2.*e);
 vec2 d=q-vec2(asp*.5,.5);v=v*swirl+v2*swirl*(detail*.9+high*.3)+vec2(-d.y,d.x)*flow*exp(-dot(d,d)*2.5);
 vec2 dc=q-ctr;float rc=dot(dc,dc);v+=vec2(-dc.y,dc.x)*swl*(.35+exp(-rc*3.))+dc*cf*exp(-rc*1.5);
 if(rip.w>0.){vec2 dr=q-rip.xy;float rr=length(dr)+1e-4;v+=dr/rr*rip.w*exp(-pow((rr-rip.z*.55)*7.,2.))*9.;}
 for(int i=0;i<6;i++){if(i>=nv)break;vec2 dv=q-vx[i].xy;v+=vec2(-dv.y,dv.x)*vx[i].z*exp(-dot(dv,dv)*18.)*6.;}
 vec3 c=texture(prev,uv-v*dt*vec2(1./asp,1.)*.11).rgb*fade;
 for(int i=0;i<8;i++){if(i>=ns)break;vec2 dd=q-sp[i].xy;c+=sc[i]*sp[i].w*exp(-dot(dd,dd)/(sp[i].z*sp[i].z));}
 float mx=max(c.r,max(c.g,c.b));c*=1.-comp*(1.-c/max(mx,1e-4));
 o=vec4(min(c,vec3(2.2)),1.);})GLSL";
static const char* const INK_SHOW = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform float wash,cstep,cflow;uniform vec3 sb;uniform int colm;uniform float hon[6];vec3 k1,k2,k3;
/* colours on the move: how far along the palette this part of the picture has shifted. q is the place, with the screen two units tall */
void kset(vec2 q,float ex){float r=length(q),h3=vn(q*2.3+7.3),h2=vn(q*2.3+31.7),cs;
 if(colm==1)cs=smoothstep(h3-.06,h3+.06,wash)*(floor(cstep)+smoothstep(h2*.6,h2*.6+.4,fract(cstep)));
 else if(colm==2)cs=cflow+.3*sin(h3*6.2832+cflow*1.7);
 else if(colm==3)cs=wash*2.*mix(mix(sb.x,sb.y,smoothstep(.38,.46,h3)),sb.z,smoothstep(.54,.62,h3));
 else{float wave=0.;for(int i=0;i<6;i++){float ag=hon[i];if(ag<0.)continue;wave+=exp(-pow((r-ag*.6)*3.,2.))*exp(-ag*.7)*smoothstep(0.,.3,ag);}cs=wash*min(wave,1.4)*1.3;}
 cs+=wash*sb.z*.35*sin(h3*6.2832+t*.3)+ex;k1=pal(cs);k2=pal(cs+1.);k3=pal(cs+2.);}
uniform sampler2D dye;uniform vec2 px;uniform int mir;uniform float sharp,mono,rot,psy,trip,tw,segs,lsp,marble,bleed,breathe,wa,wb,morph,mph,dry,pig;uniform int form,surf;
vec2 tri(vec2 s){return 1.-abs(1.-mod(s,2.));}
vec2 fold(vec2 u,float k){float on=step(.001,lsp);vec2 d=(u-.5)*vec2(asp,1.)*(1.-pz)*(1.+k*lsp)*(1.+breathe*.16*sin(ph*.9));/* whirl turns the middle further than the rim, and a slow ripple of twist runs outward; morph swells the pattern in rings and bends what is inside each mirror */
 float rl=length(d);d*=1.+morph*.09*sin(rl*4.5-mph*1.3);float ang=rot*(1.-k*.3*on)+k*1.1*on+tw/(1.+dot(d,d)*5.)+wa/(1.+rl*rl*4.)+wb*sin(rl*4.5-mph*.8);float c=cos(ang),s=sin(ang);d=mat2(c,-s,s,c)*d;d=kal(d,mir);
 if(morph>0.)d+=morph*.1*(vec2(fbm(d*2.1+vec2(mph*.3,1.7)),fbm(d*2.1+vec2(5.2,-mph*.26)))-.5);
 if(trip>0.){d+=trip*.05*sin(d.yx*7.+t*.8)*(1.+low*.6);for(int i=0;i<4;i++){float w=clamp(trip*4.-float(i),0.,1.);if(w<=0.)break;
  float a=ph*.04+float(i)*1.3,ca=cos(a),sa=sin(a);vec2 q=mat2(ca,-sa,sa,ca)*(abs(d)*1.55-vec2(.5,.36));d=mix(d,q,w*w*(3.-2.*w));}}
 vec2 r;
 if(form==1){float sg=6.2831853/segs,a=abs(mod(atan(d.y,d.x),sg)-sg*.5),rr=length(d);r=rr*vec2(cos(a),sin(a))*2./vec2(asp,1.);}
 else if(form==2){float a=atan(d.y,d.x)/6.2831853+.5;r=vec2(abs(fract(a*segs)-.5)*2.,length(d)*1.7);}
 else if(form==3){r=d*segs*.5/vec2(asp,1.);}
 else if(mir>=2)r=d*2./vec2(asp,1.);else if(mir==1)r=vec2(d.x*2./asp,d.y+.5);else r=d/vec2(asp,1.)+.5;
 return tri(r+k*vec2(.37,.23)*on);}
vec3 dyeAt(vec2 u,vec2 b){return b.x>0.?(texture(dye,u+b).rgb+texture(dye,u-b).rgb+texture(dye,u+vec2(b.x,-b.y)).rgb+texture(dye,u+vec2(-b.x,b.y)).rgb)*.25:texture(dye,u).rgb;}
float lum(vec2 u){vec3 c=texture(dye,u).rgb;return (c.r+c.g+c.b)*.42;}
/* one layer of ink: colour in rgb, how much it covers in a */
vec4 shade(vec2 uvp,float k){vec2 u=fold(uvp,k);vec2 pk=px*(1.+k*1.6);vec3 c=dyeAt(u,k>0.?pk*1.3:vec2(0.));if(bleed>0.){vec2 b=px*bleed*7.;vec3 s=c;for(int i=0;i<8;i++){float a=float(i)*.7854;s+=texture(dye,u+vec2(cos(a),sin(a))*b*(i%2==0?1.:.55)).rgb;}c=mix(c,max(c,s/9.*1.25),.85);}
 float hx=lum(u+vec2(pk.x,0))-lum(u-vec2(pk.x,0)),hy=lum(u+vec2(0,pk.y))-lum(u-vec2(0,pk.y));
 float ns=surf==1?10.:3.5;vec3 n=normalize(vec3(-hx*ns,-hy*ns,1.));vec3 ld=normalize(vec3(-.4,.55,.75));
 float dif=max(dot(n,ld),0.),spec=pow(max(dot(reflect(-ld,n),vec3(0,0,1)),0.),surf==1?42.:18.);
 float ex=.7+flash*1.1+lvl*.35;float lm=c.r+c.g+c.b;vec3 wt=pow(c/max(lm,1e-4),vec3(sharp));wt/=max(wt.x+wt.y+wt.z,1e-4);
 vec3 hue=wt.x*k1+wt.y*k2+wt.z*k3;hue=mix(hue,k2,mono*.6*smoothstep(.6,1.9,lm));hue/=max(max(hue.r,hue.g),max(hue.b,.25));
 float edge=length(vec2(hx,hy));vec3 col;float cov;
 if(surf==2){float lv=lm*1.7;float f=abs(fract(lv)-.5),fw=max(fwidth(lv),1e-4);float ln=smoothstep(fw*1.7,0.,f)+exp(-f/(fw*5.+.03))*.35*glow;
  float soft=1.-exp(-lm*ex);col=hue*ln*(.75+flash*.9)+hue*soft*.06;cov=min(1.,ln*.8+soft*.25);}
 else if(surf==1){float dens=pow(1.-exp(-lm*ex*2.4),.8);col=hue*dens*(.3+.8*dif)+vec3(1.)*spec*(.55+flash*.8)*smoothstep(.0,.04,edge+lum(u)*.05);cov=dens;}
 else{float dens=pow(1.-exp(-lm*ex),1.35);col=hue*dens*.9*(.62+.5*dif);
  col+=mix(hue,vec3(1.),.3)*spec*(.1+flash*.7)*smoothstep(.0,.06,edge+lum(u)*.05)*glow;cov=dens;}
 /* dry edge: ink gathers at its rim as it dries, and thins inside. pigment: colour settles into grainy pools */
 if(dry>0.){float rim=smoothstep(.015,.11,edge)*smoothstep(.02,.3,lm);col*=mix(1.,.5+1.25*rim,dry);cov=mix(cov,cov*(.6+.4*rim),dry*.5);}
 if(pig>0.){vec2 gu=u*vec2(asp,1.);float gr=fbm(gu*34.)+.5*vn(gu*90.);col*=mix(1.,.45+1.1*smoothstep(.35,.95,gr+lm*.12),pig);}
 if(marble>0.){float vein=abs(fract(lm*(2.5+marble*5.)+fbm(u*vec2(asp,1.)*7.)*1.6)-.5)*2.;col=col*mix(1.,.3+.7*smoothstep(0.,.5,vein),marble)+hue*marble*.5*smoothstep(.16,0.,vein)*cov;}
 float ca=edge*(.6+high*2.5+flash*2.);col+=mix(k1,k2,.5+.5*sin(t*.7))*ca*.3;
 return vec4(max(col,0.),clamp(cov,0.,1.));}
void main(){{float cr=cos(rot),sr=sin(rot);kset(kal(mat2(cr,-sr,sr,cr)*((uv-.5)*vec2(asp,1.)),mir)*2.,0.);}vec4 a=shade(uv,0.);vec3 col=a.rgb;float cov=a.a;
 if(lsp>0.){for(int k=1;k<3;k++){vec4 b=shade(uv,float(k));col+=b.rgb*(1.-cov)*(k==1?.7:.45);cov+=(1.-cov)*b.a;}}
 vec2 cc=uv-.5;col+=k1*flash*.2*exp(-dot(cc*vec2(asp,1.),cc*vec2(asp,1.))*9.);
 if(abs(psy)>.001){float band=cov*2.6+dot(col,vec3(.6))+length(cc*vec2(asp,1.))*3.5-t*.7+low*1.5;col=max(hrot(col,psy*(2.2*sin(band)+1.4*sin(band*.37+t*.3)+flash*2.)),0.);}
 o=vec4(max(col,0.),1.);})GLSL";
static const char* const TRAIL = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D cur,trail;uniform float tdec,tzoom,psy,cap,trot;
void main(){vec2 d=(uv-.5)*vec2(asp,1.);float a=trot*(.45+.75/(1.+dot(d,d)*5.));float ca=cos(a),sa=sin(a);d=mat2(ca,-sa,sa,ca)*d*tzoom;vec3 pv=texture(trail,d/vec2(asp,1.)+.5).rgb;if(psy>0.)pv=max(hrot(pv,psy*.22),0.);pv=pv*tdec-.003;
 o=vec4(max(texture(cur,uv).rgb*cap,pv),1.);})GLSL";
static const char* const COPY = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D tex,cur;void main(){vec2 cc=uv-.5;o=vec4(max(texture(tex,uv).rgb,texture(cur,uv).rgb)*(1.-.55*dot(cc,cc)),1.);})GLSL";
static const char* const LIQ = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform float wash,cstep,cflow;uniform vec3 sb;uniform int colm;uniform float hon[6];vec3 k1,k2,k3;
/* colours on the move: how far along the palette this part of the picture has shifted. q is the place, with the screen two units tall */
void kset(vec2 q,float ex){float r=length(q),h3=vn(q*2.3+7.3),h2=vn(q*2.3+31.7),cs;
 if(colm==1)cs=smoothstep(h3-.06,h3+.06,wash)*(floor(cstep)+smoothstep(h2*.6,h2*.6+.4,fract(cstep)));
 else if(colm==2)cs=cflow+.3*sin(h3*6.2832+cflow*1.7);
 else if(colm==3)cs=wash*2.*mix(mix(sb.x,sb.y,smoothstep(.38,.46,h3)),sb.z,smoothstep(.54,.62,h3));
 else{float wave=0.;for(int i=0;i<6;i++){float ag=hon[i];if(ag<0.)continue;wave+=exp(-pow((r-ag*.6)*3.,2.))*exp(-ag*.7)*smoothstep(0.,.3,ag);}cs=wash*min(wave,1.4)*1.3;}
 cs+=wash*sb.z*.35*sin(h3*6.2832+t*.3)+ex;k1=pal(cs);k2=pal(cs+1.);k3=pal(cs+2.);}
uniform vec3 bl[16];uniform int nb,surf,form,mir;uniform float rot,psy,stirv,wob,lay,TH,shim,se,thin;
vec2 fld(vec2 p,out vec2 ga,out vec2 gb){float fa=0.,fb=0.;ga=vec2(0.);gb=vec2(0.);for(int i=0;i<16;i++){if(i>=nb)break;vec2 d=p-bl[i].xy;float q=dot(d,d)+1e-3,r2=bl[i].z*bl[i].z,v=pow(r2/q,se);vec2 g=-2.*se*v*d/q;if(i%2==0){fa+=v;ga+=g;}else{fb+=v;gb+=g;}}return min(vec2(fa,fb),vec2(14.));}
/* one colour of blob in the chosen look: lamp (glowing oil), glass (clear, with a rim and a highlight) or neon (outlines only) */
float PX,PA;float edge(float f,vec2 g){float w=max(.07,length(g)*PA);return smoothstep(TH-w,TH+w,f);}
vec3 look(float f,vec2 gf,vec3 ca,vec3 cb,vec3 cr,float cell){float gl=max(length(gf)*PX,1e-4),m=edge(f,gf),nr=smoothstep(3.5,1.6,f),e=abs(f-TH)/gl;
 if(surf==1){float h=sqrt(max(1.-1./max(f,1.),0.));vec2 g=gf/(2.*max(h,.06)*f*f)*smoothstep(11.,4.,f);vec3 n=normalize(vec3(-g*.2,1.));
  float sp=pow(max(dot(n,normalize(vec3(-.45,.6,.66))),0.),22.),fr=pow(1.-n.z,1.5);
  return ((ca*.09+cb*.10*smoothstep(1.,5.,f))*cell+cr*fr*.75+mix(cr,vec3(1.),.65)*sp*.9)*m+cr*exp(-e*.1)*.35*nr;}
 if(surf==2){float e2=abs(f-2.3)/gl;return cr*(exp(-e*.3)*1.15+exp(-e*.05)*.3*glow)*nr+cb*exp(-e2*.3)*.5*m*smoothstep(6.,3.5,f)+ca*.05*m;}
 return (mix(ca,cb,smoothstep(1.,4.,f))*(.5+.3*smoothstep(1.,7.,f))*cell+cr*exp(-e*.09)*.55*nr)*m;}
void main(){vec2 p=(uv-.5)*vec2(asp,1.)*2.*(1.-pz*.6);float ca=cos(rot),sa=sin(rot);p=mat2(ca,-sa,sa,ca)*p;if(form==3)p=abs(p);p=kal(p,mir);kset(p,0.);
 float wb=wob*2.;p+=(.09*(vec2(fbm(p*1.5+ph*.15),fbm(p*1.5-ph*.13+7.))-.5)*(1.+stirv*2.)+.022*thin*(vec2(fbm(p*5.+ph*.3),fbm(p*5.-ph*.27+3.))-.5))*wb;
 /* edge widths are worked out from the shape itself, not from neighbouring pixels: smooth at any size */
 PX=2.4*(1.-pz*.6)/900.;PA=2.*(1.-pz*.6)*fwidth(uv.y);
 vec2 ga,gb;vec2 F2=fld(p,ga,gb);float fa=F2.x,fb=F2.y;
 float ma=edge(fa,ga),mb=edge(fb,gb);
 float cell=.8+.4*fbm(p*4.+vec2(ph*.2,-ph*.17));
 vec3 col=k1*(.05+.05*lvl)*(1.3-length(p)*.45)+k1*(surf==0?.10:.04)*smoothstep(.25,1.,fa+fb);
 if(lay>.01){vec2 p2=mat2(.8,-.6,.6,.8)*p*1.45+vec2(sin(ph*.05),cos(ph*.04))*.35;vec2 g1,g2;vec2 G2=fld(p2,g1,g2);float f2=G2.x+G2.y,m2=smoothstep(.9,1.15,f2);
  col+=((k1*.13+k3*.05)*m2+k2*exp(-abs(f2-1.)/max(length(g1+g2)*PX*1.45,1e-4)*.12)*.16*smoothstep(3.5,1.6,f2))*lay*1.6;}
 vec3 A=look(fa,ga,k1,k2,k2,cell),B=look(fb,gb,k3,k1,k3,cell);
 col=col*(1.-.75*max(ma,mb))+A*(1.-.4*mb)+B*(1.-.45*ma)+(surf==0?k2*ma*mb*.12:vec3(0.));
 /* shimmer is caustics: a web of light that ripples through the oil and bends with it, brighter on highs */
 if(shim>0.){vec2 q=p*11.+vec2(fa,fb)*.7;float tt=ph*.22;
  float d1=abs(vn(q+vec2(tt,-tt*.7))-vn(q*1.31+vec2(-tt*.6,tt*.9)+5.)),d2=abs(vn(q*.83+vec2(tt*.5,tt*.4)+11.)-vn(q*1.07-vec2(tt*.7,tt*.3)+2.));
  col+=mix(mix(k2,k3,mb/(ma+mb+1e-4)),vec3(1.),.3)*(exp(-d1*d1*420.)+exp(-d2*d2*420.)*.7+exp(-min(d1,d2)*11.)*.22)*shim*.55*max(ma,mb)*(.6+high*1.6);}
 if(abs(psy)>.001)col=max(hrot(col,psy*(min(fa+fb,4.5)*.7+sin(t*.5)*1.5)),0.);
 col*=(.85+.3*lvl)*(1.+flash*.7);
 o=vec4(col,1.);})GLSL";
static const char* const SAND = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform vec4 md;uniform float bl,rot,psy,grain,shake,sharp,dnk,drift;uniform int surf,form,mir;
float chl(vec2 q,vec2 nm){return cos(nm.x*q.x)*cos(nm.y*q.y)-cos(nm.y*q.x)*cos(nm.x*q.y);}
/* the figure the grains settle on: a square plate, a round plate, or ripples crossing from three points */
float fig(vec2 g,vec2 nm){
 if(form==1){float r=length(g),th=atan(g.y,g.x);return cos(nm.x*th)*sin(nm.y*r*2.6+.6)+.3*cos((nm.x+nm.y)*r*1.7);}
 if(form==2){float d1=length(g-vec2(.6,0.)),d2=length(g+vec2(.6,0.)),d3=length(g-vec2(0.,.55));return .5*(cos(nm.x*4.2*d1)+cos(nm.y*4.2*d2))+.3*cos((nm.x+nm.y)*2.*d3);}
 return chl(g*1.5708,nm);}
void main(){vec2 p=(uv-.5)*vec2(asp,1.)*2.*(1.-pz*.5);float ca=cos(rot),sa=sin(rot);p=mat2(ca,-sa,sa,ca)*p;p=kal(p,mir);
 float G=(70.+grain*190.)*(surf==1?2.2:surf==2?.4:1.);vec2 cell=floor(p*G),f=fract(p*G)-.5;float h=h21(cell),h2=h21(cell+17.3);
 vec2 jit=surf==2?vec2(0.):(vec2(h2,h21(cell+5.1))-.5)*.7;vec2 gp=(cell+.5+jit)/G;
 gp+=shake*.07*(vec2(vn(cell*.25+t*11.),vn(cell*.25-t*9.+3.))-.5);
 gp+=drift*.16*vec2(sin(t*.33+gp.y*3.1),cos(t*.29+gp.x*2.7));
 float s=mix(fig(gp,md.xy),fig(gp,md.zw),bl);
 float w=(.07+shake*.3+bl*(1.-bl)*.5)*(1.75-sharp*1.5);float dens=exp(-abs(s)/w)*dnk;
 vec3 col;
 if(surf==2){float lit=smoothstep(.3,.8,dens+(h-.5)*.25),d=length(f);
  col=pal(h*.6+s*.6)*(smoothstep(.42,.33,d)*(.035+1.25*lit)+exp(-d*d*9.)*lit*.35*glow)+vec3(1.)*smoothstep(.2,0.,d)*lit*.3+c1*.03;}
 else{float on=step(h,dens*.96+.015);float d=length(f-jit);float dt_=smoothstep(.36,.1,d)*on;
  col=pal(h*2.+s*.6)*dt_*(.75+1.1*dens+high*1.4*step(.9,h2))+c1*.03+c1*dens*dens*(surf==1?.3:.12);}
 if(psy>0.)col=max(hrot(col,psy*(s*3.+length(p)*2.-t*.5)),0.);
 col*=(.85+.3*lvl)*(1.+flash*.8);
 o=vec4(col,1.);})GLSL";
static const char* const BL_STEP = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D prev;uniform vec2 px;uniform float fd,kl,clr,up,dn;uniform vec2 lean;uniform vec4 sp[8];uniform int ns;
void main(){vec4 c=texture(prev,uv),n1=texture(prev,uv+vec2(px.x,0.)),n2=texture(prev,uv-vec2(px.x,0.)),n3=texture(prev,uv+vec2(0.,px.y)),n4=texture(prev,uv-vec2(0.,px.y));
 vec2 l=-c.rg+.2*(n1.rg+n2.rg+n3.rg+n4.rg)
  +.05*(texture(prev,uv+px).rg+texture(prev,uv-px).rg+texture(prev,uv+vec2(px.x,-px.y)).rg+texture(prev,uv+vec2(-px.x,px.y)).rg);
 l.g+=.2*((n2.g-n1.g)*lean.x+(n4.g-n3.g)*lean.y);
 float a=1.-c.r,b=c.g,r=a*b*b,lf=c.b,rf=c.a;
 a+=-l.r-r+fd*(1.-a);b+=.5*l.g+r-(kl+fd)*b;
 /* every patch of growth has a life: it forms, glows, dims and dissolves, then the ground rests before anything can grow there again */
 float av=.25*(n1.b+n2.b+n3.b+n4.b);
 if(rf>0.){b*=.88;lf=1.;rf-=dn;if(rf<=0.){rf=0.;lf=0.;}}
 else if(b>.1){lf=mix(lf,max(lf,av),.1)+up;if(lf>=1.){rf=1.;lf=1.;}}
 else lf=min(mix(lf,av,.6)*.985,.98);
 if(clr>.5){a=1.;b=0.;lf=0.;rf=0.;}
 for(int i=0;i<8;i++){if(i>=ns)break;float d=length((uv-sp[i].xy)*vec2(asp,1.));if(d<sp[i].z){float k=smoothstep(sp[i].z,sp[i].z*.45,d);if(sp[i].w>0.){lf*=1.-k;rf*=1.-k;b=max(b,.9*k);a=min(a,1.-.5*k);}else{lf=0.;rf=0.;b=0.;a=1.;}}}
 o=vec4(1.-clamp(a,0.,1.),clamp(b,0.,1.),lf,rf);})GLSL";
static const char* const BL_SHOW = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform float wash,cstep,cflow;uniform vec3 sb;uniform int colm;uniform float hon[6];vec3 k1,k2,k3;
/* colours on the move: how far along the palette this part of the picture has shifted. q is the place, with the screen two units tall */
void kset(vec2 q,float ex){float r=length(q),h3=vn(q*2.3+7.3),h2=vn(q*2.3+31.7),cs;
 if(colm==1)cs=smoothstep(h3-.06,h3+.06,wash)*(floor(cstep)+smoothstep(h2*.6,h2*.6+.4,fract(cstep)));
 else if(colm==2)cs=cflow+.3*sin(h3*6.2832+cflow*1.7);
 else if(colm==3)cs=wash*2.*mix(mix(sb.x,sb.y,smoothstep(.38,.46,h3)),sb.z,smoothstep(.54,.62,h3));
 else{float wave=0.;for(int i=0;i<6;i++){float ag=hon[i];if(ag<0.)continue;wave+=exp(-pow((r-ag*.6)*3.,2.))*exp(-ag*.7)*smoothstep(0.,.3,ag);}cs=wash*min(wave,1.4)*1.3;}
 cs+=wash*sb.z*.35*sin(h3*6.2832+t*.3)+ex;k1=pal(cs);k2=pal(cs+1.);k3=pal(cs+2.);}
uniform sampler2D dye;uniform vec2 px;uniform float rot,psy,fresh,halo,ringk,agek,sap;uniform float ons[6];uniform int surf,mir;
void main(){vec2 q=(uv-.5)*vec2(asp,1.)*(1.-pz*.5);float ca=cos(rot),sa=sin(rot);q=mat2(ca,-sa,sa,ca)*q;float rq=length(q)*2.;q=kal(q,mir);vec2 u=q/vec2(asp,1.)+.5;
 vec2 hp=px*.42;vec4 dd=.25*(texture(dye,u+hp)+texture(dye,u-hp)+texture(dye,u+vec2(hp.x,-hp.y))+texture(dye,u+vec2(-hp.x,hp.y)));kset(q*2.,dd.b*agek*1.6);float b=dd.g,dy=1.-smoothstep(0.,.25,dd.a),fr=pow(1.-dd.b,1.7)*dy,nw=smoothstep(.22,0.,dd.b)*dy;float bx=texture(dye,u+vec2(px.x,0.)).g-texture(dye,u-vec2(px.x,0.)).g,by=texture(dye,u+vec2(0.,px.y)).g-texture(dye,u-vec2(0.,px.y)).g;
 float v=smoothstep(.06,.3,b),e=length(vec2(bx,by));
 float lit=.5+.5*dot(normalize(vec3(-bx,-by,.08)),normalize(vec3(.4,.6,.7)));
 float age=mix(.8,.05+1.2*fr,fresh)*dy;vec3 col;
 if(surf==1){float ln=smoothstep(.015,.07,e)*smoothstep(.3,.1,e);col=(mix(k1,k2,smoothstep(.2,.4,b))*ln*1.5+k1*v*.06)*age+mix(k3,vec3(1.),.35)*ln*nw*.7+k1*.02;}
 else if(surf==2){float sp=pow(lit,9.);col=(mix(k1*.8,k2,smoothstep(.24,.44,b))*v*(.1+1.1*lit*lit)+mix(k3,vec3(1.),.6)*sp*v*.6)*age+mix(k3,vec3(1.),.35)*v*nw*.4+k1*.02;}
 else col=(mix(k1*.9,k2,smoothstep(.24,.44,b))*v*(.3+.8*lit)+k3*smoothstep(.02,.12,e)*.3*(.6+mid))*age+mix(k3,vec3(1.),.35)*v*nw*.55+k1*.02;
 if(halo>0.){float hb=0.;for(int i=0;i<8;i++){float a=float(i)*.7854;hb+=texture(dye,u+vec2(cos(a),sin(a))*px*(i%2==0?7.:13.)).g;}col+=mix(k2,k3,.4)*halo*smoothstep(.03,.3,hb/8.)*(1.-v*.7)*.55*age;}
 if(sap>0.){float sw=0.;for(int i=0;i<6;i++){float ag=ons[i];if(ag<0.)continue;sw+=exp(-pow((dd.b-(1.05-ag*.9))*5.,2.))*exp(-ag*.9);}col+=mix(k3,vec3(1.),.4)*v*sw*sap*1.4*dy;}
 if(ringk>0.){float wave=0.;for(int i=0;i<6;i++){float ag=ons[i];if(ag<0.)continue;wave+=exp(-pow((rq-ag*1.5)*5.,2.))*exp(-ag*1.1);}col=col*(1.+wave*ringk*4.)+k3*wave*ringk*v*.5;}
 if(abs(psy)>.001)col=max(hrot(col,psy*(b*8.+length(q)*3.-t*.6)),0.);
 col*=(.8+.4*lvl)*(1.+flash*.7);
 o=vec4(col,1.);})GLSL";
static const char* const KAL = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform float rot,psy,segs,size,jag,lead,light,spark,frost,turn,tph,breathe,swell,wash,ripple,sfl,cstep,cflow,twist,bulge,layer,pph;uniform vec3 sb;uniform int surf,form,colm,cut;uniform float ons[6];
vec2 KR;
vec2 h22(vec2 p){return vec2(h21(p),h21(p+vec2(17.13,5.71)));}
vec2 pt(vec2 c){vec2 o=h22(c);return .5+.5*jag*sin(tph*(.6+o.yx)+6.2831853*o);}
/* the shards: x = distance to the nearest edge, y = distance from the middle of the piece; id names the piece */
vec2 shards(vec2 q,out vec2 id){vec2 n=floor(q),f=fract(q),mg=vec2(0.),mr=vec2(0.);float md=8.;
 for(int j=-1;j<=1;j++)for(int i=-1;i<=1;i++){vec2 g=vec2(float(i),float(j)),r=g+pt(n+g)-f;float d=dot(r,r);if(d<md){md=d;mr=r;mg=g;}}
 float bd=8.;
 for(int j=-2;j<=2;j++)for(int i=-2;i<=2;i++){vec2 g=mg+vec2(float(i),float(j)),r=g+pt(n+g)-f,dr=r-mr;if(dot(dr,dr)>1e-5)bd=min(bd,dot(.5*(mr+r),normalize(dr)));}
 id=n+mg;KR=mr;return vec2(bd,sqrt(md));}
/* the cut of the glass. shards: broken pieces. diamonds: a harlequin lattice whose rows slide. scales: overlapping rounds, like fish scales or roof tiles.
   rose: rings of wedges round a hub, like a rose window, each ring turning its own way. Shatter loosens each of them */
vec2 cutF(vec2 q,out vec2 id){
 if(cut==1){vec2 r=mat2(.7071,-.7071,.7071,.7071)*q;r.x+=jag*.5*sin(tph*.4+floor(r.y)*2.4);id=floor(r);vec2 f=fract(r)-.5;KR=f;return vec2(.5-max(abs(f.x),abs(f.y)),length(f));}
 if(cut==2){q.x+=jag*.22*sin(tph*.5+q.y*1.7);float R=.6,v=q.y*2.,bd=8.,md=0.;bool got=false;id=vec2(0.);KR=vec2(0.);
  for(int a=2;a>=-1;a--){float jj=floor(v)+float(a),off=.5*mod(jj,2.),ii=floor(q.x-off+.5);vec2 cc=vec2(ii+off,jj*.5);float dd=length(q-cc);
   if(dd<R){bd=min(bd,min(R-dd,.5-abs(q.x-off-ii)));md=dd;KR=q-cc;id=vec2(ii*2.+mod(jj,2.),jj);got=true;break;}bd=min(bd,dd-R);}
  if(!got)bd=0.;return vec2(bd,md);}
 if(cut==3){float rr=length(q),ri=floor(rr*1.1),n=max(3.,floor(6.2832*(ri+.5)/1.1)),sg=6.2832/n,aa=mod(atan(q.y,q.x)+h21(vec2(ri,3.))*6.2832+jag*tph*.12*(mod(ri,2.)*2.-1.),6.2832),si=floor(aa/sg),fa=fract(aa/sg),fr=fract(rr*1.1);
  float am=atan(q.y,q.x)+(.5-fa)*sg;vec2 cc=(ri+.5)/1.1*vec2(cos(am),sin(am));id=vec2(ri,si);KR=q-cc;return vec2(min(min(fr,1.-fr)/1.1,min(fa,1.-fa)*sg*rr),length(KR));}
 return shards(q,id);}
/* the mirrors. wheel: two mirrors make a rosette. tiles: three make a field of triangles. facets: a cut lens repeats a small rosette.
   sm = how far this point is from the nearest join between mirrors */
vec2 wheelF(vec2 p,float n,out float sm){float sg=3.14159265/n,r=length(p),a=atan(p.y,p.x);a=abs(mod(a+sg,2.*sg)-sg);sm=min(a,sg-a)*r;return r*vec2(cos(a),sin(a));}
vec2 triF(vec2 p,float ri,out float sm){for(int k=0;k<40;k++){bool inside=true;for(int i=0;i<3;i++){float an=1.5707963+2.0943951*float(i);vec2 nn=vec2(cos(an),sin(an));float d=dot(p,nn)-ri;if(d>0.){p-=2.*d*nn;inside=false;}}if(inside)break;}
 sm=1e3;for(int i=0;i<3;i++){float an=1.5707963+2.0943951*float(i);sm=min(sm,ri-dot(p,vec2(cos(an),sin(an))));}return p;}
vec2 hexF(vec2 p,float sz,out float sm,out vec2 hc){vec2 s=vec2(1.,1.7320508)*sz,a=mod(p,s)-s*.5,b=mod(p-s*.5,s)-s*.5,l=dot(a,a)<dot(b,b)?a:b;hc=p-l;vec2 al=abs(l);sm=sz*.5-max(al.x,al.x*.5+al.y*.8660254);return l;}
void main(){float pxp=2.*(1.-pz*.5)*fwidth(uv.y);vec2 p=(uv-.5)*vec2(asp,1.)*2.*(1.-pz*.5);float r0=length(p),ca=cos(rot),sa=sin(rot);
 /* each hit sends one slow, wide ring out from the middle */
 float wave=0.;for(int i=0;i<6;i++){float ag=ons[i];if(ag<0.)continue;wave+=exp(-pow((r0-ag*.75)*2.4,2.))*exp(-ag*.65)*smoothstep(0.,.3,ag);}wave=min(wave,1.4);
 p+=p/max(r0,1e-3)*wave*ripple*.1;p=mat2(ca,-sa,sa,ca)*p;
 /* bulge: a lens over the middle makes the centre pieces bigger. twist: the mirrors wind into a spiral */
 p*=1.-bulge*.6*exp(-r0*r0*1.3);{float ta=twist*3.2*r0/(1.+r0*.9),tc=cos(ta),ts=sin(ta);p=mat2(tc,-ts,ts,tc)*p;}
 float sm,k=(3.+(1.-size)*8.)/(1.+swell*.34*sb.x);vec2 d;
 if(form==1)d=triF(p,.62-segs*.035,sm);
 else if(form==2){vec2 hc;float sz=1.5-segs*.085,s2;vec2 l=hexF(p,sz,sm,hc);d=wheelF(l*(2.2/sz),3.,s2)+hc*.37;sm=min(sm,s2*sz/2.2);k*=.5;pxp*=2.2/sz;sm*=2.2/sz;}
 else d=wheelF(p,segs,sm);
 float ct=cos(turn*.8),st=sin(turn*.8);vec2 q=mat2(ct,-st,st,ct)*d*k+vec2(sin(turn*.6),cos(turn*.47))*2.+vec2(tph*.11,-tph*.07);
 vec2 id;vec2 sh=cutF(q,id);float bd=sh.x,md=sh.y,px=pxp*k;
 float h=h21(id),h2=h21(id+31.7),h3=h21(id+57.3);
 /* each piece takes one of the three colours; a few are pale, nearly clear glass */
 float band=h3<.34?sb.x:(h3<.67?sb.y:sb.z);
 /* how the music changes the colours. ring: each hit sends a ring of new colour outward. swap: on each hit a share of the pieces trade to their next colour, one after another.
    flow: the colours drift through the palette, faster when the music is louder. bands: each piece shifts with its own part of the sound */
 float cs=colm==1?step(h3,wash)*(floor(cstep)+smoothstep(h2*.6,h2*.6+.4,fract(cstep))):colm==2?cflow+.3*sin(h3*6.2832+cflow*1.7):colm==3?wash*band*2.:wash*wave*1.3;
 vec3 pc=pal(floor(h*3.)+.3*(h2-.5)+cs+wash*sb.z*.35*sin(h3*6.2832+t*.3));pc=pc*pc*(.75+.5*h3)+pc*.12;pc=mix(pc,vec3(1.),step(.92,h2)*.45);
 /* the lamp behind the glass is steady and brightest in the middle; breathe lets each piece swell a little, slowly, with its own part of the sound */
 float back=.28+light*(.32+.42*exp(-r0*r0*.6))+breathe*band*.42+sfl*.1;
 float tex=1.-frost*.6+frost*(.6*fbm(q*2.3+id*3.7)+.35*vn(q*9.+id)+.13*sin(dot(q,vec2(cos(h*6.2832),sin(h*6.2832)))*14.+h2*6.)+.2);
 float lw=.02+lead*.1,aa=px*1.2,pane=smoothstep(lw,lw+aa,bd);vec3 col;
 if(surf==1){float dome=smoothstep(lw,lw+.26,bd);vec2 hl=KR-vec2(.14,-.14);
  col=pc*(.1+back*1.3*tex)*dome*(.5+.7*dome)+mix(pc,vec3(1.),.7)*exp(-dot(hl,hl)*42.)*pane*(.45+spark*.35+breathe*band*.3);}
 else if(surf==2){float e=abs(bd-lw-.03);col=pc*(exp(-e/(aa+.006))*1.1+exp(-e/.07)*.3*glow)*(.45+back*1.1)+pc*.06*pane*back;}
 else{col=pc*back*tex*pane*1.35*(.62+.38*smoothstep(lw,lw+.3,bd))+mix(pc,vec3(1.),.35)*smoothstep(lw+.08,lw+aa,bd)*pane*(.16+.16*light+.25*breathe*band)+vec3(.022,.022,.026)*(1.-pane);}
 /* layers: a second sheet of bigger, paler glass lies over the first and turns the other way, so colours mix where they overlap */
 if(layer>0.){vec2 kr=KR,id2;float lc=cos(1.-turn*.5),ls=sin(1.-turn*.5);vec2 s2=shards(mat2(lc,-ls,ls,lc)*d*k*.42+vec2(7.3-tph*.06,2.1+tph*.04),id2);KR=kr;
  float g1=h21(id2+11.),p2=smoothstep(.03,.03+px*.6,s2.x);col*=mix(vec3(1.),mix(vec3(1.),pal(floor(g1*3.)+.5),.55)*1.3*(.3+.7*p2),layer);}
 float tw=pow(max(sin(t*(.45+h*.8)+h2*40.),0.),6.)*spark*(.4+.35*sb.z);col+=vec3(1.)*tw*exp(-md*md*70.)*pane;
 /* the joins between mirrors show as faint dark lines, and the cut edges of a faceted lens catch the light */
 col*=mix(.35,1.,smoothstep(0.,pxp*1.5+.004,sm));if(form==2)col+=mix(c2,vec3(1.),.6)*exp(-sm/.05)*.1;
 col*=mix(1.,.55,smoothstep(.4,1.9,r0));
 /* psychedelic turns every piece's hue by its own amount. It can swing below zero (the LFO), which turns the hues the other way.
    pph is the slow drift, counted up outside so that moving the control never jumps the colours */
 if(psy!=0.)col=max(hrot(col,psy*(h*5.+r0*2.+9.)-pph),0.);
 o=vec4(col,1.);})GLSL";
static const char* const LOTUS = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform float rot,psy,pph,zf,zr,zw,zc,fa,fb,fc,fo,lead,frost,light,wash,cstep,cflow;uniform vec3 sb;uniform int surf,form,colm;uniform float ons[6];
void main(){float pxl=2.*(1.-pz*.5)*fwidth(uv.y);vec2 p=(uv-.5)*vec2(asp,1.)*2.*(1.-pz*.5);float r0=length(p),ca=cos(rot),sa=sin(rot);p=mat2(ca,-sa,sa,ca)*p;
 /* each hit sends one slow, wide ring out from the middle; it carries a change of colour, not light */
 float wave=0.;for(int i=0;i<6;i++){float ag=ons[i];if(ag<0.)continue;wave+=exp(-pow((r0-ag*.75)*2.4,2.))*exp(-ag*.65)*smoothstep(0.,.3,ag);}wave=min(wave,1.4);
 float r=max(r0,1e-5),N=4.+floor(fa*8.+.5),K=N/6.2831853,y=log(r)*K-zf,x=atan(p.y,p.x)*K+fb*.6*log(r)*K-zr,fw=K*pxl/r;
 /* the petal's outline. petals: round at the base, drawn in to a point. scales: short and round, like roof tiles. spikes: narrow stars that show the ring beneath */
 float R=.54+fo*.16+.07*sb.x,wb=form==2?1.6:1.,wp=form==1?.5:form==2?4.:2.4,ys=form==1?1.3:1.,bo=8.,bi=8.,tl=0.,dxo=0.,jo=0.,io=0.;bool got=false;
 for(int a=-1;a<=2;a++){float jj=floor(y*2.)+float(a),off=.5*mod(jj,2.),ii=floor(x-off+.5),dx=x-off-ii,dy=y-jj*.5,wd=wb+fc*wp*max(dy,0.),dd=length(vec2(dx*wd,dy>0.?dy*ys:dy));
  if(dd<R){bo=min(R-dd,(.5-abs(dx))*1.4);tl=dy/R;dxo=dx*wd;jo=jj;io=ii;got=true;break;}
  bi=min(bi,dd-R);}
 vec3 core=mix(c3,vec3(1.),.4)*(surf==1?.5+.6*light:1.05),col;float hp=0.;
 if(!got)col=vec3(.012);
 else{vec2 pid=vec2(mod(io,N),mod(jo-zw,128.));hp=h21(pid);float h2=h21(pid+31.7),h3=h21(pid+57.3),band=h3<.34?sb.x:(h3<.67?sb.y:sb.z);
  /* how the music changes the colours. ring: each hit sends a ring of new colour outward. swap: on each hit a share of the petals trade to their next colour, one after another.
     flow: the colours drift through the palette, faster when the music is louder. bands: each petal shifts with its own part of the sound */
  float cs=colm==1?step(h3,wash)*(floor(cstep)+smoothstep(h2*.6,h2*.6+.4,fract(cstep))):colm==2?cflow+.3*sin(h3*6.2832+cflow*1.7):colm==3?wash*band*2.:wash*wave*1.3;
  vec3 pc=pal(jo*.23+zc+.3*(hp-.5)+cs+wash*sb.z*.35*sin(h3*6.2832+t*.3));
  if(surf==1){/* glass: every petal is a pane of stained glass, leaded along its edges, with a steady lamp behind that is brightest in the middle */
   float eb=min(bo,bi),lw=.008+lead*.045,aa=fw*1.3,pane=smoothstep(lw,lw+aa,eb);vec2 q=vec2(dxo,tl);
   float tex=1.-frost*.6+frost*(.6*fbm(q*3.1+hp*37.)+.35*vn(q*11.+hp*9.)+.13*sin(dot(q,vec2(cos(hp*6.2832),sin(hp*6.2832)))*14.+h2*6.)+.2);
   float back=.28+light*(.32+.42*exp(-r0*r0*.6));
   pc=pc*pc*(.75+.5*h3)+pc*.12;pc=mix(pc,vec3(1.),step(.92,h2)*.45);
   col=pc*back*tex*pane*1.35*(.62+.38*smoothstep(lw,lw+.3,eb))+mix(pc,vec3(1.),.35)*smoothstep(lw+.08,lw+aa,eb)*pane*(.16+.16*light)+vec3(.022,.022,.026)*(1.-pane);}
  else if(surf==2){pc=pc*pc*.85+pc*.15;col=pc*(exp(-bo/(fw*1.5+.012))*1.1+exp(-bo/.1)*.3*glow)+pc*.05;}
  else{/* soft: each petal darkens toward its hidden base, carries the shadow of the petal lying over it, and catches light along its rim and its vein */
   pc=pc*pc*.85+pc*.15;col=pc*(.3+.75*smoothstep(-.6,.9,tl))*(.35+.65*smoothstep(0.,.3,bi));
   col+=mix(pc,vec3(1.),.5)*(exp(-bo*13.)*.3+exp(-abs(dxo)*24.)*.16*smoothstep(-.3,.4,tl));
   col*=smoothstep(0.,fw*1.6+.004,bo);}}
 /* the very middle, where the petals are too small to draw, is a small steady glow */
 col=mix(col,core,smoothstep(.12,.4,fw));
 col*=mix(1.,.6,smoothstep(.6,2.,r0));
 /* psychedelic turns every petal's hue by its own amount; it can swing below zero (the LFO). pph is the slow drift, counted up outside so moving the control never jumps the colours */
 if(psy!=0.)col=max(hrot(col,psy*(hp*5.+r0*2.+9.)-pph),0.);
 o=vec4(col,1.);})GLSL";
static const char* const PIC_STEP = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D pic,pic2;uniform float psz,pasp,plain,amt,lifted,reach;uniform int src,act;uniform vec2 pctr;
float plum(vec3 c){return dot(c,vec3(.3,.59,.11));}
/* where a point of the screen falls on the picture, 0 to 1 across it */
vec2 picUV(vec2 q){vec2 e=pasp>=1.?vec2(psz,psz/pasp):vec2(psz*pasp,psz);return (q-vec2(asp*.5,.5)-pctr)/e+.5;}
float inPic(vec2 u,float f){vec2 m=min(u,1.-u);return smoothstep(0.,f,min(m.x,m.y));}
/* a colour bright enough to see as smoke: the dark parts of a picture give pale grey smoke */
vec3 lift(vec3 c){float b=max(c.r,max(c.g,c.b));return mix(vec3(.7,.74,.8),c*max(1.,.7/max(b,.08)),smoothstep(.05,.2,b));}
/* how strongly each point of the picture gives off smoke. shape: everything that stands out from the picture's edge. edges: only its outlines. lights: only its bright parts */
float srcAt(vec2 u){float ins=inPic(u,.03);if(ins<=0.)return 0.;vec4 a=textureLod(pic,u,1.),b=textureLod(pic,u,4.);float lo=mix(.8,.04,amt),s;
 if(src==1){float e=(1.-abs(textureLod(pic,u,3.).a*2.-1.))*mix(.25,1.,plain)+abs(plum(a.rgb)-plum(b.rgb))*2.2*b.a;s=smoothstep(lo,lo+.25,e)*2.2;}
 else if(src==2)s=smoothstep(lo,lo+.2,plum(a.rgb)*mix(1.,a.a,plain));
 else s=smoothstep(lo,lo+.25,a.a);
 return s*ins;}
/* how far a point is from the outline of the shape, in screen heights: above zero outside it, below zero inside. sdN points straight away from the shape */
float sdAt(vec2 q){vec2 pu=picUV(q),cu=clamp(pu,0.,1.),t=texture(pic2,cu).rg,e=pasp>=1.?vec2(1.,1./pasp):vec2(pasp,1.);return (t.r-t.g+length((pu-cu)*e))*psz;}
vec2 sdN(vec2 q){float g=.02;vec2 n=vec2(sdAt(q+vec2(g,0.))-sdAt(q-vec2(g,0.)),sdAt(q+vec2(0.,g))-sdAt(q-vec2(0.,g)));return n/max(length(n),1e-4);}
/* the shape as a rounded 3D form, like a pressed pillow: nothing at its outline, rising quickly to a soft top inside */
float dome(float sd){float t=clamp(-sd/(psz*.17),0.,1.);return sqrt(max(t*(2.-t),0.));}
/* the outline that the 3D form is built on. A shape on a plain ground: the shape's own outline. A picture that fills its frame has no outline to round off, so its whole frame is the form */
float sdForm(vec2 q){if(plain>.5)return sdAt(q);vec2 pu=picUV(q),e=pasp>=1.?vec2(1.,1./pasp):vec2(pasp,1.),m=min(pu,1.-pu)*e;return -min(m.x,m.y)*psz;}
/* how much the picture's own detail raises the form, like a carving: its lights on a plain ground, or whatever stands out in a picture that fills its frame */
float carve(vec2 q){vec4 a=textureLod(pic,clamp(picUV(q),0.,1.),2.8);return plain>.5?.8+.4*plum(a.rgb):.4+.75*a.a;}
uniform sampler2D prev;uniform float dt,fade,swirl,wisp,rise,wind,puff,emit,cph,bv,cloud,heal,ringk,blow;uniform int dir,colm;uniform vec4 dp;uniform vec3 k1,k2,k3;uniform float ons[6];
vec2 curl(vec2 s){float e=.015;return vec2(fbm(s+vec2(0,e))-fbm(s-vec2(0,e)),-(fbm(s+vec2(e,0))-fbm(s-vec2(e,0))))/(2.*e);}
/* the colour of smoke that does not come straight off the picture: slow patches in the picture's three main colours (a little greyed, so it stays calm), or the hue ring's */
vec3 cloudCol(vec2 q){float n=fbm(q*1.6+vec2(ph*.03,-ph*.02)+7.3);
 vec3 k=colm==1?pal(n*4.+cph):mix(mix(k1,k2,smoothstep(.3,.5,n)),k3,smoothstep(.48,.68,n));return mix(vec3(plum(k)),k,.82);}
void main(){vec2 q=vec2(uv.x*asp,uv.y),pu=picUV(q);float sd=sdAt(q),so=max(sd,0.);vec2 n=sdN(q),fd=dir==2?vec2(0.,-1.):vec2(0.,1.);
 vec2 v=curl(q*1.5+vec2(ph*.05,-ph*.07))*swirl+curl(q*4.7+vec2(-ph*.11,ph*.09))*wisp;
 /* thick smoke moves a little faster than thin, so it gathers into plumes */
 float dn=min(1.,plum(texture(prev,uv).rgb)*1.2),push=rise*(.82+.18*dn),thin=1.;
 if(act==1){/* beats: the puff of cloud mostly hangs where it is. The shape pumps in and out like a drum skin, and each hit sends a short ring out through the puff */
  v*=.45;v+=(dir==1?n:fd)*push*.18*smoothstep(0.,.05,sd);v+=n*bv*exp(-sd*sd*25.);
  for(int i=0;i<6;i++){float ag=ons[i];if(ag<0.)continue;float x=(sd-ag*.5)*8.;v+=n*ringk*exp(-x*x)*exp(-ag*1.4);}}
 else if(act==2){/* parts: one stream. It cannot pass through the shape, so it slides round it, and it is drawn back toward the shape so it wraps it instead of drifting off. spread: it circles the shape */
  vec2 t=vec2(-n.y,n.x);v*=.5;v+=dir==1?t*push*.8:fd*push;
  /* whatever the shape blocks is turned along its outline, so the stream slides round it quickly instead of piling up */
  float w=smoothstep(.06,0.,sd),vn=min(dot(v,n),0.);v-=n*vn*w;v-=t*sign(dot(v,t))*vn*w*.8;v+=n*w*.05;v-=n*push*.5*smoothstep(reach*.15,reach*.7,so);}
 /* pours and melts. spread: the smoke leaves the shape in every direction. It has more and more room to fill, so it thins as it goes */
 else if(dir==0)v.y+=push;else if(dir==2)v.y-=push;else{float sp=push*(.35+.65/(1.+so*so*6.));v+=n*sp;thin=exp(-dt*.11*sp/(so+.5));}
 v.x+=wind*sin(ph*.13+q.y*2.3+2.*sin(ph*.05));
 /* each hit shoves the smoke off the outline of the shape */
 v+=n*puff*(act==2?.3:1.)*exp(-sd*sd*60.);
 /* melts: while the music is quiet the picture holds together and only frays at its edges; lows and hits blow right through it */
 if(act==3)v*=mix(1.,blow,min(srcAt(pu),1.));
 vec2 dd=q-dp.xy;v+=dp.zw*exp(-dot(dd,dd)*40.);
 vec2 bk=uv-v*dt*vec2(1./asp,1.)*.11,mb=min(bk,1.-bk);vec2 tx=1.5/vec2(textureSize(prev,0));
 /* a little of each neighbour is mixed in, so the smoke softens and spreads as it ages */
 vec3 c=mix(texture(prev,bk).rgb,(texture(prev,bk+vec2(tx.x,0.)).rgb+texture(prev,bk-vec2(tx.x,0.)).rgb+texture(prev,bk+vec2(0.,tx.y)).rgb+texture(prev,bk-vec2(0.,tx.y)).rgb)*.25,.12)*thin;
 /* Reach: smoke that strays this far from the shape thins away, so the smoke stays gathered round the shape and the rest of the screen stays dark */
 float far=reach*(act==1?.5:act==3?.7:1.);c*=smoothstep(0.,.012,min(mb.x,mb.y))*exp(-dt*6.*smoothstep(far*.6,far*1.4,so));
 if(act==1){/* beats: a puff of cloud that fills the shape and reaches a little way past its outline. It is always drifting back to rest, so whatever a beat does to it heals over */
  float prof=exp(-so*so/(reach*reach*.09)),d=.45+.55*smoothstep(.25,.7,fbm(q*2.6+vec2(-ph*.05,ph*.04)));vec3 bc=cloudCol(q);
  if(colm==0)bc=mix(bc,lift(textureLod(pic,clamp(pu,0.,1.),2.5).rgb),smoothstep(.01,-.02,sd)*inPic(pu,.02));
  c=mix(c,bc*d*cloud*prof,1.-exp(-dt*heal));}
 else if(act==2){/* parts: the stream starts in a band just upstream of the shape (all round it, for spread), in strands, and nothing gets inside the shape */
  c*=fade*smoothstep(-.012,.02,sd);float up=dir==1?1.:smoothstep(.1,-.5,dot(n,fd)),x=(sd-reach*(dir==1?.3:.4))/(reach*.2);
  c+=cloudCol(q)*up*exp(-x*x)*(.25+1.5*smoothstep(.3,.7,fbm(q*6.+vec2(ph*.21,-ph*.5))))*emit*dt*1.6;}
 else{c*=fade;float s=srcAt(pu);
  if(s>0.){vec3 pc=textureLod(pic,pu,act==3?0.:1.).rgb;
   if(act==3){/* melts: the picture is made of smoke. The flow carries it away and it keeps re-forming */
    pc=colm==1?pal(plum(pc)*1.6+pu.y*.9+cph):mix(pc,lift(pc),lifted);c=mix(c,pc,min(s,1.)*(1.-exp(-dt*heal)));}
   else{/* pours: the shape does not smoke evenly. Patches of it take turns, so the smoke leaves in strands */
    s*=.25+1.5*smoothstep(.3,.7,fbm(q*6.+vec2(ph*.21,-ph*.5)));c+=(colm==1?pal(plum(pc)*1.6+pu.y*.9+cph):lift(pc))*s*emit*dt;}}}
 /* however much smoke piles up it keeps its colour and never burns out to white */
 o=vec4(c*min(1.,2.2/max(max(c.r,max(c.g,c.b)),1e-4)),1.);})GLSL";
static const char* const PIC_SHOW = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D pic,pic2;uniform float psz,pasp,plain,amt,lifted,reach;uniform int src,act;uniform vec2 pctr;
float plum(vec3 c){return dot(c,vec3(.3,.59,.11));}
/* where a point of the screen falls on the picture, 0 to 1 across it */
vec2 picUV(vec2 q){vec2 e=pasp>=1.?vec2(psz,psz/pasp):vec2(psz*pasp,psz);return (q-vec2(asp*.5,.5)-pctr)/e+.5;}
float inPic(vec2 u,float f){vec2 m=min(u,1.-u);return smoothstep(0.,f,min(m.x,m.y));}
/* a colour bright enough to see as smoke: the dark parts of a picture give pale grey smoke */
vec3 lift(vec3 c){float b=max(c.r,max(c.g,c.b));return mix(vec3(.7,.74,.8),c*max(1.,.7/max(b,.08)),smoothstep(.05,.2,b));}
/* how strongly each point of the picture gives off smoke. shape: everything that stands out from the picture's edge. edges: only its outlines. lights: only its bright parts */
float srcAt(vec2 u){float ins=inPic(u,.03);if(ins<=0.)return 0.;vec4 a=textureLod(pic,u,1.),b=textureLod(pic,u,4.);float lo=mix(.8,.04,amt),s;
 if(src==1){float e=(1.-abs(textureLod(pic,u,3.).a*2.-1.))*mix(.25,1.,plain)+abs(plum(a.rgb)-plum(b.rgb))*2.2*b.a;s=smoothstep(lo,lo+.25,e)*2.2;}
 else if(src==2)s=smoothstep(lo,lo+.2,plum(a.rgb)*mix(1.,a.a,plain));
 else s=smoothstep(lo,lo+.25,a.a);
 return s*ins;}
/* how far a point is from the outline of the shape, in screen heights: above zero outside it, below zero inside. sdN points straight away from the shape */
float sdAt(vec2 q){vec2 pu=picUV(q),cu=clamp(pu,0.,1.),t=texture(pic2,cu).rg,e=pasp>=1.?vec2(1.,1./pasp):vec2(pasp,1.);return (t.r-t.g+length((pu-cu)*e))*psz;}
vec2 sdN(vec2 q){float g=.02;vec2 n=vec2(sdAt(q+vec2(g,0.))-sdAt(q-vec2(g,0.)),sdAt(q+vec2(0.,g))-sdAt(q-vec2(0.,g)));return n/max(length(n),1e-4);}
/* the shape as a rounded 3D form, like a pressed pillow: nothing at its outline, rising quickly to a soft top inside */
float dome(float sd){float t=clamp(-sd/(psz*.17),0.,1.);return sqrt(max(t*(2.-t),0.));}
/* the outline that the 3D form is built on. A shape on a plain ground: the shape's own outline. A picture that fills its frame has no outline to round off, so its whole frame is the form */
float sdForm(vec2 q){if(plain>.5)return sdAt(q);vec2 pu=picUV(q),e=pasp>=1.?vec2(1.,1./pasp):vec2(pasp,1.),m=min(pu,1.-pu)*e;return -min(m.x,m.y)*psz;}
/* how much the picture's own detail raises the form, like a carving: its lights on a plain ground, or whatever stands out in a picture that fills its frame */
float carve(vec2 q){vec4 a=textureLod(pic,clamp(picUV(q),0.,1.),2.8);return plain>.5?.8+.4*plum(a.rgb):.4+.75*a.a;}
uniform sampler2D dye;uniform vec2 px;uniform float rot,psy,pph,vis,haze,ash,bx,dent,ringk;uniform int surf,mir;uniform float ons[6];
float dl(vec2 u){vec3 c=texture(dye,u).rgb;return (c.r+c.g+c.b)*.42;}
/* how high the shape stands at a point: the rounded form, with the picture's own lights raised a little like a carving, on a low mound that falls away round it (so the smoke round the shape is lit as part of the same solid). beats: every hit punches the form in to a dent and it springs back out, and sends a short ring through the puff round it */
float form(vec2 q){float sd=sdForm(q),so=max(sd,0.),h=(dome(sd)*carve(q)+.32*exp(-so*so/(reach*reach*.12)))*dent;
 if(act==1){h*=.55-1.5*clamp(bx,-.5,1.1);float w=smoothstep(0.,.04,sd)*exp(-2.*max(sd,0.)/reach);
  for(int i=0;i<6;i++){float ag=ons[i];if(ag<0.)continue;float x=(sd-ag*.5)*10.;h+=ringk*x*exp(-x*x)*exp(-ag*1.4)*w;}}
 return h;}
void main(){vec2 d=(uv-.5)*vec2(asp,1.)*(1.-pz);float r0=length(d),ca=cos(rot),sa=sin(rot);
 /* spin turns the whole picture first, then the mirrors fold it. With 6 or 8 mirrors the fold sits at the foot of the smoke's field, so a whole wedge fits.
    Past its edges the smoke's field repeats as a mirror image, so spin and wide mirrors never run out of picture */
 d=kal(mat2(ca,-sa,sa,ca)*d,mir);vec2 q=d+(mir>2?vec2(asp*.5,0.):vec2(asp*.5,.5)),u=q/vec2(asp,1.);
 vec3 c=texture(dye,u).rgb*.4+(texture(dye,u+px).rgb+texture(dye,u-px).rgb+texture(dye,u+vec2(px.x,-px.y)).rgb+texture(dye,u+vec2(-px.x,px.y)).rgb)*.15;
 vec2 pk=px*1.6;float hx=dl(u+vec2(pk.x,0.))-dl(u-vec2(pk.x,0.)),hy=dl(u+vec2(0.,pk.y))-dl(u-vec2(0.,pk.y)),lm=c.r+c.g+c.b,edge=length(vec2(hx,hy)),ns=surf==1?8.:.9;
 /* the slope of the form tilts the light on the smoke and on the picture alike, which is what makes the shape read as solid */
 float g=.006,fh=form(q),gx=(form(q+vec2(g,0.))-form(q-vec2(g,0.)))/(2.*g),gy=(form(q+vec2(0.,g))-form(q-vec2(0.,g)))/(2.*g),sdq=sdForm(q);
 vec3 n=normalize(vec3(-hx*ns-gx*.2,-hy*ns-gy*.2,1.)),n2=normalize(vec3(-gx*.2,-gy*.2,1.)),ld=normalize(vec3(-.4,.55,.75));
 float dif=max(dot(n,ld),0.),dif2=max(dot(n2,ld),0.),mx=max(c.r,max(c.g,c.b));
 vec3 hue=c/max(mx,.1);
 /* ash: where the smoke thins out it loses its colour and goes grey */
 hue=mix(hue,vec3(plum(hue))*vec3(.94,.97,1.06)+.12,ash*(1.-smoothstep(0.,1.1,lm))*(surf==1?.3:1.)*(act==3?0.:1.));
 /* a picture made of smoke keeps its own lights and darks; other smoke just gets denser */
 float dens0=act==3?min(mx,1.):1.-exp(-lm*.75);
 vec3 col;float cov;
 if(surf==2){/* neon: the smoke drawn as thin glowing contour lines, which climb the form like the lines on a map */
  float lv=lm*1.7+fh*4.,f=abs(fract(lv)-.5),fw=max(fwidth(lv),1e-4),ln=smoothstep(fw*1.7,0.,f)+exp(-f/(fw*5.+.03))*.35*glow,sf=1.-exp(-lm*.8);col=hue*ln*.7*smoothstep(.02,.2,lm)+hue*sf*.05;cov=min(1.,sf*.5);}
 else if(surf==1){/* oil: thick and rich, with a wet shine */
  float dens=act==3?dens0:pow(1.-exp(-lm*2.6),.8),spec=pow(max(dot(reflect(-ld,n),vec3(0,0,1)),0.),40.);col=hue*hue*dens*(.24+.62*dif)+hue*dens*.08+vec3(1.)*spec*.35*smoothstep(0.,.04,edge+length(vec2(gx,gy))*.02)*min(dens*3.,1.);cov=dens;}
 else{/* smoke: thin and soft. The form gives it a lit side and a shaded side; its own folds are lit only gently */
  col=hue*dens0*(.32+.62*dif2+.3*(dif-dif2))*(act==3?mix(.8,1.2,smoothstep(.03,-.01,sdq)):1.);cov=dens0;}
 /* the picture itself, steady, lit as the same 3D form, with a soft shine where it turns toward the light. pours and parts: it stands in front of the smoke, bent a little by it like heat haze.
    beats: it sits on the puff and is punched in with it. melts: the smoke is the picture */
 vec2 pu=picUV(q)+vec2(hx,hy)/(1.+edge*6.)*haze*.09;vec4 P=texture(pic,pu);float pa=mix(inPic(pu,.07),P.a*inPic(pu,.02),plain);
 vec3 pc=mix(P.rgb,lift(P.rgb),lifted)*(.4+.8*dif2)+vec3(1.)*pow(max(dot(reflect(-ld,n2),vec3(0,0,1)),0.),18.)*.16;
 if(act==1)col=mix(col,pc,pa*vis*.9);
 else if(act!=3)col=mix(col,pc,pa*vis*(1.-cov*.15));
 /* the form throws a soft shadow on the smoke behind it, on the side away from the light */
 float up=dent*(act==1?max(.55-1.5*bx,0.):1.);col*=1.-.5*min(up*1.8,1.)*smoothstep(0.,-.025,sdForm(q+ld.xy*.05))*smoothstep(-.004,.012,sdq);
 /* psychedelic turns the hues; pph is the slow drift, counted up outside so moving the control never jumps the colours */
 if(psy!=0.)col=max(hrot(col,psy*(lm*2.+r0*2.+9.)-pph),0.);
 o=vec4(max(col,0.),1.);})GLSL";
static const char* const TV_SRC = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D vid;uniform vec2 vsc;uniform float vok,vbri,vtnt,vpmp;
uniform sampler2D prev,bm;uniform float grid;uniform vec2 res;uniform int form,colm,npt;uniform int pat,mir,tape,fsh,lsh;uniform float zones,vary,stk,rain,vnz,jit,head,tpy,tpk,ten,flag;uniform vec4 strk[6];uniform float pink,tear,fold,smear,track,steps,gt,gk,det,size,bend,dec,fz,fr,fh,wash,cstep,cflow,dph,psy,pph;uniform vec3 sb;uniform float ons[6];uniform vec2 pts[96];
float lu0(vec3 c){return dot(c,vec3(.299,.587,.114));}
float key0(vec2 p,vec2 c,float size,float lo){return smoothstep(.02,0.,length(p-c)-(.25+.45*size)*(.8+.4*lo));}
vec3 spec(float u){return clamp(abs(fract(u+vec3(0.,.667,.333))*6.-3.)-1.,0.,1.);}
float seg(vec2 p,vec2 a,vec2 b){vec2 pa=p-a,ba=b-a;float h=clamp(dot(pa,ba)/max(dot(ba,ba),1e-9),0.,1.);return length(pa-ba*h);}
/* how the music changes the colours, the same four ways as kaleido and lotus: ring, swap, flow, bands */
float csh(float id,float r){float h=h21(vec2(id,7.1)),h2=h21(vec2(id,3.3));
 if(colm==1)return step(h,wash)*(floor(cstep)+smoothstep(h2*.6,h2*.6+.4,fract(cstep)));
 if(colm==2)return cflow+.3*sin(h*6.2832+cflow*1.7);
 if(colm==3){float band=h<.34?sb.x:(h<.67?sb.y:sb.z);return wash*band*2.;}
 float wave=0.;for(int i=0;i<6;i++){float ag=ons[i];if(ag<0.)continue;wave+=exp(-pow((r-ag*.6)*3.,2.))*exp(-ag*.7)*smoothstep(0.,.3,ag);}return wash*min(wave,1.4)*1.3;}
vec3 ps(vec3 c,float id,float r){if(psy!=0.)c=max(hrot(c,psy*(h21(vec2(id,1.9))*5.+r*2.+9.)-pph),0.);return c;}
/* the scope beam: brightest where it moves slowly, faint where it races, as on a real oscilloscope */
vec4 beam(vec2 q,float sc){float best=0.,bi=0.,pw=2.2/res.y;for(int i=0;i<95;i++){if(i>=npt-1)break;vec2 a=pts[i]*sc,b=pts[i+1]*sc;float l=length(b-a),d=seg(q,a,b);
  float g=exp(-pow(d/pw,2.))*clamp(.07/(l+.012),.3,1.3);if(g>best){best=g;bi=float(i);}}
 return vec4(pal(bi/float(npt)*.7+csh(floor(bi/12.),length(q))),best);}
void main(){vec2 q=(uv-.5)*vec2(asp,1.)*2.;float r=length(q);vec3 col=vec3(0.);
 if(form==0){/* scope: the beam itself is drawn as thousands of points and lines into bm (see tvFig), adding up where it lingers, so slow parts
     and corners burn bright and fast parts thin out, as on a real tube. One phosphor colour, whitening where the beam is hottest.
     The graticule is the grid printed on the glass, with ticks along the two centre lines */
  float I=texture(bm,uv).r;vec3 bc=pal(csh(floor(r*3.),r));col=ps(mix(bc,vec3(1.),smoothstep(.9,2.4,I)*.65),1.,r)*min(I,1.7);
  if(grid>0.){vec2 gf=abs(fract(uv*vec2(10.,8.)+.5)-.5)*res/vec2(10.,8.);float g=step(min(gf.x,gf.y),.5)*.6
    +step(abs(uv.x-.5)*res.x,1.6)*step(abs(fract(uv.y*40.+.5)-.5)*res.y/40.,.5)+step(abs(uv.y-.5)*res.y,1.6)*step(abs(fract(uv.x*50.+.5)-.5)*res.x/50.,.5);
   col=max(col,c1*grid*.16*min(g,1.));}}
 else if(form==3){/* feedback: copies of the trace, each a step bigger, turned and further round the colour wheel than the one inside it, drifting outward for ever like a camera filming its own screen */
  float fp=fract(fz);for(int k=0;k<6;k++){float kk=float(k)+fp,sc=.18*pow(1.6,kk),an=-kk*fr,ca=cos(an),sa=sin(an);vec4 b=beam(mat2(ca,-sa,sa,ca)*q,sc);
   float w=b.a*pow(.7,kk)*smoothstep(0.,.6,kk);vec3 cc=ps(pal(kk*fh*4.+csh(float(k)-floor(fz),r)),kk,r);col=max(col,cc*w);}}
 else if(form==1){/* glitch: a small video circuit. Pattern makers (oscillator bars, a ramp, a round key) are mixed into one signal,
     folded and stepped, coloured by a colouriser, then damaged: lost sync tears bands of lines sideways, a tracking band rolls through,
     dropouts streak across, and the colour carrier drifts so edges fringe with hues. Hits shuffle the damage; the light stays low */
  float row=floor(uv.y*res.y),nbd=5.+det*9.,band=floor(uv.y*nbd+.37*floor(gt)),hb=h21(vec2(band,floor(gt)+3.1)),hk=h21(vec2(band,floor(gt*3.)+9.7));
  float sh=step(1.-tear*.55-gk*.35,hb)*(hk-.5)*(.35+gk*.5)*tear+tear*.006*(h21(vec2(row,floor(t*6.)))-.5)*(1.+sb.z*3.);
  /* the tracking band: a strip of lost signal that drifts up the screen */
  float ty=fract(uv.y-gt*.021-.3),tb=track*smoothstep(.0,.03,ty)*smoothstep(.11+track*.06,.06,ty);sh+=tb*(.04+.08*h21(vec2(row,floor(t*12.))));
  /* faults push the screen position first and the mirror folds the pushed position, so a tear slides the whole mirrored pattern one way, as on a real set */
  vec2 p=kal(q+vec2(sh*asp*2.,0.),mir);float a=dph;
  /* pattern makers: the background the circuit damages. bars: oscillator bars times a ramp, with a round key. blobs: dark figures against a busy textured ground.
     texture: marbled noise that the quantiser turns into false-colour contours. rings: a target that the lows push outward. lines: a field of raster lines, brighter in patches */
  vec2 kc=vec2(.55*sin(a*.23)*asp,.35*cos(a*.19));float sig;
  if(pat==1){float tx=fbm(p*vec2(.6,2.2)*(1.+det*1.6)+vec2(a*.12,-a*.09)),b1=length(p-kc)-(.32+.4*size)*(.85+.3*sb.x)*(1.+.35*(fbm(p*1.7+a*.05)-.5)),
    b2=length(p+kc*vec2(1.3,.7)-vec2(0.,.2))-(.22+.3*size)*(1.+.4*(fbm(p*2.1-a*.04)-.5));sig=(.25+.75*tx)*smoothstep(-.02,.03,min(b1,b2))+.06*smoothstep(.03,-.02,min(b1,b2))*tx;}
  else if(pat==2){vec2 w=vec2(fbm(p*1.6+a*.07),fbm(p*1.6+vec2(5.2,1.3)-a*.06));sig=fbm(p*vec2(.55,1.7)*(1.+det*1.6)+w*(1.2+bend*1.5+sb.x*1.2)+a*.05);sig=clamp((sig-.25)*1.8,0.,1.);}
  else if(pat==3){float rr=length(p-kc*.6);sig=(.5+.5*sin(rr*(6.+det*14.)-a*1.4-sb.x*3.*bend))*smoothstep(1.6+size,.2,rr);}
  else if(pat==4){float ln=pow(.5+.5*cos(p.y*(28.+det*50.)),2.);sig=ln*clamp(fbm(vec2(p.x*1.3-a*.15,p.y*2.2+a*.03))*1.6-.15+key0(p,kc,size,sb.x)*.5,0.,1.);}
  else{float bars=.5+.5*sin(p.x*(2.+det*7.)+a*.8+sin(p.y*1.3-a*.3)*(.6+bend*2.*sb.x)),ramp=.5+.5*sin(p.y*(1.2+det*2.)-a*.4+.6*sin(p.x*.7+a*.2));
   sig=bars*ramp*.85+key0(p,kc,size,sb.x)*.4;}
  /* wavefolder: the lows push the signal past its rails, so it folds back on itself into extra bands */
  sig=1.-abs(fract(sig*(1.+fold*3.+sb.x*fold*2.5)*.5)*2.-1.);
  /* stepped into a few flat levels, like a cheap quantiser */
  float nst=2.+floor((1.-steps)*6.),lv=floor(sig*nst+.5)/nst,ed=abs(sig*nst-floor(sig*nst+.5))/max(fwidth(sig*nst),1e-4);
  /* colouriser: each level gets a colour; the drifting carrier fringes the edges where the signal changes fast */
  float car=(fwidth(sig)*res.y*.08)*sin(uv.x*res.x*.9+row*2.1+t*.7)*fold;
  vec3 pc=pal(lv*1.6+car+csh(lv*7.,r)+.2*sb.y);col=ps(pc,lv*7.,r)*(.012+.16*pow(lv,3.)+.6*min(1.,fwidth(lv)*nst)*smoothstep(.1,.5,lv));
  /* damage: noise in the tracking band, dropouts on the highs, a desaturated tint where the sync tore */
  float nz=h21(vec2(floor(uv.x*res.x*.5),row)+fract(t*13.)*vec2(17.,31.));col=mix(col,vec3(nz)*.35*(.5+.5*lu0(pc)),tb*.8);
  float dr=step(.9975-sb.z*.006*track-gk*.002,h21(vec2(row,floor(t*9.))))*step(h21(vec2(row,floor(t*9.)+1.)),.7);col+=dr*vec3(.2)*smoothstep(.0,.3,fract(uv.x*1.3+h21(vec2(row,7.))));
  col=mix(col,vec3(lu0(col))*1.2,step(.001,abs(sh))*tear*.35);}
 else if(form==2){/* synth: two ramp oscillators, one bent by the other, folded, then keyed into bands of colour; only the edges between bands are lit */
  vec2 s=q*(.8+det*1.6);float a=dph;
  float v=sin(s.x*2.1+a*.7+bend*(.4+sb.x*2.)*sin(s.y*1.3+a*.4))+sin(s.y*1.7-a*.5+sin(s.x*.9+a*.3)*(1.+sb.y*1.5))+.6*sin(length(s)*1.6-a*.9+sb.z);
  v=sin(v*(.8+size*1.2));float nb=2.+floor(det*3.),lv=(v*.5+.5)*nb,k=floor(lv),f=fract(lv),e=min(f,1.-f)/max(fwidth(lv),1e-4);
  col=ps(pal(k*.29+csh(k,r)),k,r)*(.03+.65*exp(-e*e*1.1));}
 else if(form>=5){/* vhs, and video (a film of your own played through the same worn tape): a worn tape. The picture wobbles row by row (time-base error) and tears at the bottom where the heads switch,
     colour smears to the right and fringes into rainbows at edges, hits leave bright streaks split into spectra, a tracking band of
     coloured static drifts through, and dropouts fleck the black */
  /* two layers. Faults belong to the tape and the machine, so they are worked out on the real screen and never mirror: row wobble, the head-switch
     tear, the tracking band, zone splits and their seams, static, dropouts, streaks, smear. The picture (fields, their shapes and colours) is what
     the mirror folds. Faults that push the picture sideways do so first, and the fold is applied to the pushed position: the mirrored picture is torn, not a torn picture mirrored */
  float row=floor(uv.y*res.y),a=dph,rn=vn(vec2(row*.11,t*2.3))-.5,ty=fract(uv.y-tpy),tb=track*tpk*smoothstep(0.,.025,ty)*smoothstep(.09+track*.08,.05,ty);
  /* one transport behind the faults: the tracking error (tpy, tpk) decides where the noise band sits and how strong it is, and it crawls as the error
     drifts; tape tension (ten) loosens the time base, so the rows wobble more and the top of the picture bends sideways (flagging); the head-switch
     tear always sits in the bottom rows. Hits knock the transport, and the faults follow */
  float push=jit*(.006+.025*sb.x)*rn*(1.+ten*2.5)+jit*.12*pow(max(0.,1.-uv.y/.06),2.)*(h21(vec2(row,floor(t*15.)))-.3)*head*(1.+tpk)+tb*.05*(h21(vec2(row,floor(t*10.)))-.5)
   +flag*(.02+.2*ten)*pow(max(0.,(uv.y-.76)/.24),2.)*(.65+.35*sin(t*2.1+uv.y*7.));
  vec3 pic=vec3(0.);int tp=form==6?(vok>.5?3:2):tape;
  /* zones: the screen splits into horizontal bands, as when a tape is spliced or the tracking slips. Each band has its own offset, field count,
     colour, brightness and even its own field shape (with Vary up); strong hits move the splits */
  float zs=floor(gt*.5),nzn=1.+floor(zones*4.+.5),zy=uv.y+.12*zones*(h21(vec2(zs,2.))-.5),zi=floor(zy*nzn),zh=h21(vec2(zi,zs+11.)),zh2=h21(vec2(zi,zs+23.)),zf=fract(zy*nzn);
  float zon=nzn>1.?1.:0.;push+=zon*(zh-.5)*.35*zones;int fs=vary>.6&&zon>0.?int(mod(float(fsh)+floor(zh2*4.),4.)):fsh;
  float zb=mix(1.,.35+1.1*zh2,zon*vary),zhue=zon*vary*zh*.8;
  vec2 md=kal((vec2(uv.x+push,uv.y)-.5)*vec2(asp,1.),mir),mu=md/vec2(asp,1.)+.5;float x=mu.x;
  /* video: your own film, fitted to the screen (vsc), mirrored like the fields and then put through every fault of the tape. Its colours can lean
     towards the theme (by brightness), and the lows and mids lift it. With no film loaded the set shows a test card under snow */
  if(tp==3){vec2 vq=(mu-.5)*vsc+.5;vec3 vc=texture(vid,vec2(vq.x,1.-vq.y)).rgb*step(0.,vq.x)*step(vq.x,1.)*step(0.,vq.y)*step(vq.y,1.);
   float vl=lu0(vc);vc=mix(vc,pal(vl*.9+csh(floor(vl*4.),r))*vl*1.5,vtnt);pic=vc*(.1+.9*vbri)*(1.+vpmp*(1.1*sb.x+.45*sb.y));}
  if(tp==0||tp==2){/* fields: soft vertical bands of colour, bright at their left edge and smeared off to the right, some left black.
     static: the same bands as a faded test card under heavy snow. Shapes: bars, waves (edges bend down the screen), blocks (each band broken
     into stacked pieces), ramps (bands that brighten towards their right edge). Vary makes widths, brightness and timing uneven */
   float N=(tp==2?7.:3.+floor(det*5.))*mix(1.,.5+zh*1.3,zon*vary),xw=x+vary*.075*sin(x*8.3+zs*1.7+zi*2.1),
    xf=xw*N+.18*sin(mu.y*2.6+a*.4)+.05*sin(mu.y*17.+a)*sb.x;
   if(fs==1)xf+=(.55+.3*sb.x)*sin(mu.y*(3.+det*6.)+a*.6+floor(xf)*.9)+.15*sin(mu.y*21.-a*1.3);
   float i=floor(xf),f=fract(xf),on=tp==2?1.:step(.3,h21(vec2(i,floor(gt*.5)+1.)));
   if(fs==2){float nb=3.+floor(det*6.),yb=floor(mu.y*nb+h21(vec2(i,5.))),hb=h21(vec2(i,yb+zs));on*=step(.3,hb);f=fract(f+(hb-.5)*.5*vary);}
   /* colour smears to the right of the real screen, also in the mirrored half, where the picture runs backwards */
   if(dFdx(mu.x)<0.)f=1.-f;
   vec3 pc=mix(pal(i*.37+csh(i,r)+zhue+(fs==3?f*.35:0.)),spec(h21(vec2(i,3.))+zhue),rain*.55);float lvl=(tp==2?.16:.12+.3*h21(vec2(i,7.))*(.6+.6*sb.y))*(1.+size*.6)*zb*(1.+vary*(h21(vec2(i,9.))-.5));
   float prof=fs==3?mix(1.,pow(f,1.6)*1.3,.85):mix(1.,exp(-f*2.6),.85);
   pic=pc*on*lvl*(tp==2?1.:prof);
   /* rainbow fringe where a field starts: the colour carrier lags the picture, so edges split into spectra (at the bright end for ramps) */
   float fe=fs==3?1.-f:f;pic+=spec(fe*6.-.2)*rain*on*.5*exp(-fe*9.)*(tp==2?.6:1.)*zb;}
  /* a thin torn seam where two zones meet */
  if(zon>0.){float sd=min(zf,1.-zf)*res.y/nzn;pic+=(spec(zh+.2)*rain*.5+vec3(.25))*exp(-sd*sd*.5)*zones*smoothstep(.2,.6,h21(vec2(floor(uv.x*9.),zi)));}
  /* streaks: each hit leaves a bright line, white at its core and split into a spectrum above and below, fading to the right and over time.
     Shapes: thin, wide (thick soft bands of colour), broken (torn into dashes), bent (curving across the screen) */
  /* streaks are faults laid over the finished picture, so they ignore the mirror, the zones and the fields' warping: straight across the real screen */
  float kx=uv.x;
  for(int k=0;k<6;k++){vec4 s4=strk[k];if(s4.y<0.)continue;float fk=float(k),sw=s4.w*(1.+vary*(h21(vec2(fk,s4.x))-.5));
   float yo=lsh==3?(.025+.03*sb.x)*sin(kx*(4.+fk)+fk*2.+a*.3):0.,dy=(uv.y-s4.x-yo)*res.y,th=(.9+sw*1.8)*(lsh==1?3.2:1.),
    hx=smoothstep(s4.z-.03,s4.z+.04,kx)*exp(-(kx-s4.z)/(.15+sw*.8)),fa=exp(-s4.y*(.25+.35*(1.-stk)))*min(1.,stk*1.4);
   if(lsh==2)hx*=step(.4,h21(vec2(floor(kx*(6.+sw*18.)+fk*3.),fk+floor(s4.y*3.))));
   float core=lsh==1?.35:.9;
   pic+=(spec(.55+dy/(th*4.))*exp(-dy*dy/(th*th*5.))*.75*rain*1.4*(lsh==1?1.3:1.)+mix(vec3(.75,.9,1.),vec3(1.),.5)*exp(-dy*dy/(th*th*.6))*core)*hx*fa;}
  /* noise: dropouts are short white flecks; static fills the tracking band and, on the static tape, the whole screen */
  /* static is coarser sideways than up and down: the beam smears each speck along its row */
  float sx=floor(uv.x*res.x/(2.+3.5*h21(vec2(row,floor(t*11.))))),nz=h21(vec2(sx,row)+fract(t*11.)*vec2(13.,29.)),nc2=h21(vec2(sx+5.,row)+fract(t*11.)*vec2(7.,3.));
  float stc=tp==2?.35+.4*vnz:tb;pic=mix(pic,pic*.6+spec(nc2)*nz*nz*.35+vec3(nz)*.08,clamp(stc,0.,1.)*step(.25,nz));
  /* dropouts, where the tape has lost its oxide: a short dash that starts sharply and trails off to the right like a comet. Most are patched by the
     deck with the row above (so that row repeats), some flash white, a few go black. More of them in the tracking band */
  {float slot=floor(t*9.),dh=h21(vec2(row,slot));if(dh<.01+vnz*.03+sb.z*.015+tb*.25){float x0=h21(vec2(row,slot+3.)),ln=.02+.1*h21(vec2(row,slot+5.)),dx=uv.x-x0;
    if(dx>0.){float kind=h21(vec2(row,slot+7.)),tl=exp(-dx/ln)*step(dx,ln*4.);
     if(kind<.45){if(dx<ln*1.5)pic=texture(prev,uv+vec2(0.,1./res.y)).rgb;}else if(kind<.82)pic+=vec3(.55)*tl;else pic*=1.-tl;}}}
  col=ps(pic,1.,r);}
 else{/* scan: rows of a raster, each lifted by a hidden landscape that the lows raise and the highs ripple. No hidden lines, like the real thing */
  float nl=14.+floor(det*40.),I=0.,id=0.,hh=0.;
  for(int j=0;j<54;j++){if(float(j)>=nl)break;float y0=-.86+(float(j)+.5)/nl*1.72,h=(fbm(vec2(q.x*1.2+dph*.12,y0*1.6-dph*.08))-.42)*(.25+size*.8)*(.45+sb.x*1.1+bend*.3)+.035*sb.z*sin(q.x*15.+dph*2.+float(j));
   float g=exp(-pow(abs(q.y-y0-h)*res.y*.5/.85,2.));if(g>I){I=g;id=float(j);hh=h;}}
  col=ps(pal(id/nl*.8+csh(id,r)),id,r)*I*(.35+hh*2.);}
 vec3 pv=texture(prev,uv).rgb*dec;
 /* glitch smear: slow circuits drag bright parts to the right */
 float pa=0.;
 if(form==1||form>=5){/* the fader's lower half is the old range; the upper half lets the drag run most of the way across the screen.
     No two rows drag alike: each has its own reach and its own strength, re-dealt now and then, so the smear is a comb of lines of different
     lengths and brightness, not a flat wash */
  float rw=floor(uv.y*res.y),sl=floor(gt*.7),hr=mix(h21(vec2(rw,sl)),h21(vec2(floor(rw/3.),sl+7.)),.5),hb=h21(vec2(rw,sl+3.));
  float sk=smear<.5?smear*1.64:mix(.82,.965,(smear-.5)*2.);sk*=mix(1.,.62+.38*hr*hr+.06*hr,min(1.,smear*1.6));
  pv=max(pv,texture(prev,uv-vec2(1.5/res.x,0.)).rgb*sk*mix(1.,.55+.6*hb,min(1.,smear*1.5)));
  /* pink: worn tape bleeds a hot pink cast off to the left of bright parts, again row by row. It rides in the spare channel so it never feeds
     back into the picture; the set adds it on top */
  if(pink>0.){vec4 nb=texture(prev,uv+vec2(1.5/res.x,0.));float hp=mix(h21(vec2(rw,sl+11.)),h21(vec2(floor(rw/4.),sl+13.)),.5);
   pa=min(1.,max(nb.a*mix(.86,.985,pink)*(.8+.2*hp),smoothstep(.03,.3,dot(nb.rgb,vec3(.299,.587,.114)))*(.5+.5*hp)));}}
 o=vec4(min(max(pv,col),vec3(1.2)),pa);})GLSL";
static const char* const TV_SHOW = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D src;uniform vec2 res,scr;uniform int look;uniform int evon;uniform vec4 ev[4],ev2[4];uniform sampler2D old;uniform vec4 shut;uniform float clog,chue,cband,hum;uniform float pink,par,chroma,age,sig,skw,pull,lace,ring,fld;uniform float split,streak,scram,burn,keyk,gt,curve,scan,mask,bloomk,glass,bleed,ghost,snow,roll,wob,tear;uniform vec3 sb;
const float FR=1.08;/* one frame plus the black bar between frames, seen only while the picture rolls */
/* the pink cast arrives in the spare channel and goes over the picture, strongest on the dark parts */
float lu(vec3 c){return dot(c,vec3(.299,.587,.114));}
/* the processor: colour tools that belong to the picture itself, so they are applied as it is read and every fault after them lands on top.
   scramble: each brightness level gets its own hue, reshuffled by strong hits. burn: bright parts turn to their negative. key: dark parts cut to black */
vec3 proc(vec3 c,vec2 p){float l=lu(c);
 if(scram>0.){float lv=floor(l*14.),hh=h21(vec2(lv,floor(gt)+.5))+.2*h21(vec2(floor(p.y/3.),floor(gt)+2.));c=max(hrot(c,hh*6.2832*min(1.,scram*1.3)),0.);c=max(mix(vec3(lu(c)),c,1.+scram*.5),0.);}
 if(burn>0.)c=mix(c,(vec3(.85)-c)*l*1.3,smoothstep(.22,.55,l)*burn);
 if(keyk>0.)c*=smoothstep(keyk*.3,keyk*.3+.04,l);return c;}
/* pink is laid on last, after the other colour tools, so they cannot turn it into another colour. Far from its source the cast is a deep blue
   violet, nearer it is hot pink, and at its strongest it burns towards white. Lit parts of the picture turn pink too. The cast takes the
   place of the picture under it, so it stays pink and does not wash out to white */
vec3 pinkOn(vec3 c,vec2 p){float y=mod(p.y,res.y*FR);if(pink<=0.||y>=res.y)return c;float a=texture(src,vec2(clamp(p.x,0.,res.x-1.),y)/res).a,l=min(1.,dot(c,vec3(.299,.587,.114)));
 float rw=floor(p.y),sl=floor(gt*.7),hr=h21(vec2(rw,sl+31.)),hs=h21(vec2(floor(rw/2.),sl+37.));
 /* the flipside: where pink runs off to the left of lit parts, a deep blue runs off to their right and settles in the dark, line by line,
    and the edge between light and dark glints cyan */
 float rch=res.x*(.06+.3*hr)*pink,b=0.,lp=dot(texelFetch(src,ivec2(clamp(p.x-1.,0.,res.x-1.),y),0).rgb,vec3(.299,.587,.114));
 for(int k=1;k<6;k++){float lk=dot(texelFetch(src,ivec2(clamp(p.x-rch*float(k)/5.,0.,res.x-1.),y),0).rgb,vec3(.299,.587,.114));b=max(b,smoothstep(.03,.3,lk)*(1.-float(k)/6.5));}
 float dark=1.-smoothstep(.06,.3,l);
 c=mix(c,vec3(.06,.1,.95)*(.14+.75*b)*(.65+.5*hr),min(1.,pink*1.3)*dark*(.35+.65*b));
 c+=vec3(.25,.95,1.)*smoothstep(.06,.3,abs(l-lp))*pink*.7*step(.5,hs);
 vec3 pc=mix(vec3(.3,.1,.95),vec3(1.,.08,.62),smoothstep(.05,.4,a))+vec3(.1,.5,.3)*smoothstep(.8,1.,a);
 c=mix(c,vec3(1.,.12,.66)*(l*1.5+.08)*(.7+.6*hr)+vec3(.25,.4,.3)*smoothstep(.6,1.,l),min(1.,pink*1.15)*smoothstep(.05,.3,l));
 c=mix(c,pc*(.3+.9*a)*(.7+.6*hr),min(1.,a*pink*2.)*(1.-.5*smoothstep(.3,.9,l)));
 /* streaks of brightness: on some rows the pink burns through to a pale hot line, for as far as the cast or the lit part runs */
 float sk=step(.8,hs)*(.5+.5*h21(vec2(rw,sl+41.)));c+=vec3(1.,.72,.92)*sk*pink*max(a*.9,smoothstep(.1,.4,l)*.7);
 return c;}
vec3 fet(vec2 p){p.x=clamp(p.x,0.,res.x-1.);float y=mod(p.y,res.y*FR);if(y>=res.y)return vec3(0.);return proc(texelFetch(src,ivec2(floor(vec2(p.x,y))),0).rgb,p);}
vec3 soft(vec2 p){float y=mod(p.y,res.y*FR);if(y>=res.y)return vec3(0.);return proc(texture(src,vec2(p.x,y)/res).rgb,p);}
vec3 spec2(float u){return clamp(abs(fract(u+vec3(0.,.667,.333))*6.-3.)-1.,0.,1.);}
vec3 feto(vec2 p){p.x=clamp(p.x,0.,res.x-1.);float y=mod(p.y,res.y*FR);if(y>=res.y)return vec3(0.);return proc(texelFetch(old,ivec2(floor(vec2(p.x,y))),0).rgb,p);}
/* interlace: the picture arrives as two fields, every other row each time. The rows of the other field are a frame old and a little dimmer, so
   moving edges comb */
vec3 fetf(vec2 p){vec3 c=fet(p);if(lace>0.&&mod(floor(p.y)+fld,2.)>.5)c=mix(c,feto(p),lace)*(1.-lace*.25);return c;}
/* the signal, as a set receives it: brightness and colour travel apart. Brightness keeps its detail (less on a worn tape). Colour has far less
   detail, arrives a little late (so it sits to the right), wanders row by row on its own, and is shared with the row next to it */
vec3 sg(vec2 p){vec3 c=fetf(p);
 if(age>0.)c=mix(c,(c*2.+fet(p-vec2(1.,0.))+fet(p+vec2(1.,0.))+.5*fet(p-vec2(2.,0.))+.5*fet(p+vec2(2.,0.)))/5.,min(1.,age*1.2));
 float cq=chroma+age*.5+sig*.3;if(cq<=0.)return c;
 float dl=cq*2.2+(vn(vec2(floor(p.y)*.23,t*3.))-.5)*cq*3.,ws=0.;vec3 ch=vec3(0.);
 for(int j=0;j<4;j++){float w=exp(-float(j)*.6);vec3 cj=fet(p-vec2(dl+float(j)*cq*1.6,0.));ch+=(cj-lu(cj))*w;ws+=w;}
 {float w=.7*min(1.,cq);vec3 cj=fet(p-vec2(dl,-1.));ch+=(cj-lu(cj))*w;ws+=w;}
 return max(lu(c)+ch/ws,0.);}
void main(){vec2 d=uv*2.-1.;/* par: the tube's own shape, wide or 4:3; a 4:3 tube sits in the middle with the case either side */
 d.x*=asp/par;float k=curve*.2;d*=1.+k*d.yx*d.yx;d*=1.-k*.25;
 float rc=.035+curve*.07;vec2 a=(abs(d)-1.+rc)*vec2(par,1.);float sd=length(max(a,0.))+min(max(a.x,a.y),0.)-rc*par;float fw=fwidth(sd);float inside=smoothstep(fw,-fw,sd);
 /* pull: the more light the tube has to make, the more its picture swells (here, with the lows) */
 vec2 s=d*.5+.5,px=((s-.5)/(1.+pull*.035*(sb.x+.5*sb.y))+.5)*res;
 /* the two fields sit half a row apart, so the picture shivers up and down very slightly */
 px.y+=(fld-.5)*lace*.5;
 /* hold: the lows wobble the lines sideways, a hit tears the top of the picture, and the picture can roll */
 px.x+=res.x*(wob*.005*(.3+sb.x)*sin(s.y*7.+t*1.1)+tear*.035*exp(-(1.-s.y)*12.)*sin(s.y*40.+t*3.));px.y+=roll*res.y*FR;
 /* pull: a bright row drags itself sideways, so edges under bright parts lean. sync: when the set loses lock the whole picture slants and wraps round */
 if(pull>0.){float rb=0.;for(int j=0;j<4;j++)rb+=lu(soft(vec2((float(j)+.5)*.25*res.x,floor(px.y)+1.5)));px.x-=pull*res.x*.05*rb;}
 if(skw!=0.){px.x+=skw*(s.y-.5)*res.x*1.5;px.x=mod(px.x,res.x);}
 /* disturbances (glitch and vhs): short events that hits set off, each with its own place, size, length and seed, so no two look alike.
    melt: below a ragged, slanted tear the columns drag the tear's colours downward into stripes. hook: a band slips sideways, hard at its top
    and easing below, so stripes bend into hooks, with the colour guns split. bars: a band of grey static. shear: a band slants and jags */
 float esp=0.,est=0.,edim=1.,eadd=0.;
 /* hum bars: mains hum leaking into the picture as one or two wide soft dark bands that roll slowly up the screen, bending the picture a touch as they pass */
 float hb=hum>0.?pow(.5+.5*sin(6.2832*(s.y-t*.06)),3.)*.75+pow(.5+.5*sin(6.2832*(s.y*2.-t*.047)+1.3),4.)*.4:0.;px.x+=hum*res.x*.008*hb;
 /* shuttle: the deck is paused or winding with the picture still on. Thick bars of static cross the screen, holding still (pause) or sweeping
    through (winding), and every row shakes. shut = on, bar position, how many bars, seed. It snaps on and off */
 if(shut.x>.5){float yy=fract((s.y+shut.y)*shut.z),bw=.2+.25*h21(vec2(shut.w,floor(yy*0.)+2.)),rj=h21(vec2(floor(px.y),floor(t*30.)+shut.w))-.5;px.x+=rj*3.;
  if(yy<bw){est=1.;px.x+=rj*res.x*.08;}else px.x+=res.x*.02*(yy-bw)*sin(shut.w*9.);}
 if(evon==1)for(int k=0;k<4;k++){vec4 e=ev[k],e2=ev2[k];if(e.x<.5)continue;float life=e.y,sy=s.y,sd=e2.z;
  /* timing: a disturbance snaps on at once, holds, then breaks up and drops out in stutters (whole video frames on or off), the way a tape loses and regains lock.
     The stutter rate and pattern are its own, from its seed */
  float ch=floor(t*(9.+h21(vec2(sd,1.))*12.)),st=h21(vec2(ch,sd)),tail=smoothstep(.5,1.,life),env=step(tail*1.02,st)*step(life,.999),jmp=.75+.5*h21(vec2(ch,sd+5.));
  if(e.x<1.5){/* melt, after the reference: below a sharp tear every column of the picture is dragged dead straight to the edge of the screen.
     The tear is a slanted line broken into steps, with fine saw teeth: one tooth per column, so each column starts from its own row and carries that
     row's colour. Nothing is added: the stripes are only as fine and as varied as the picture under the tear. Above the tear the picture shears
     sideways along the slant, row by row, in a ragged band */
   float col=floor(px.x),hc=h21(vec2(col,sd+3.)),nst=3.+floor(h21(vec2(sd,2.))*6.),grp=floor(s.x*nst+h21(vec2(sd,5.))),
    yt=e.z+e2.y*(s.x-.5)+(.05+.09*h21(vec2(sd,4.)))*(h21(vec2(grp,sd))-.5)+(.012+.03*h21(vec2(grp,sd+1.)))*(hc-.5),
    front=min(1.,life*(3.+2.*h21(vec2(sd,7.))))*1.6*(.8+.4*hc)*(h21(vec2(col,sd+21.))<.45?.12+.88*h21(vec2(col,sd+22.)):1.),dd=e2.x>0.?yt-sy:sy-yt,cw=.05+.1*h21(vec2(sd,6.));
   if(env>.5){
    if(dd>0.&&dd<front){px.y=(yt+(e2.x>0.?1.:-1.)*(h21(vec2(col,sd+23.))<.4?h21(vec2(col,sd+24.))*cw*1.6:0.))*res.y+roll*res.y*FR;float kk=0.;for(int j=0;j<2;j++)kk+=step(h21(vec2(sd,float(j)+9.))*.8+.1,dd)*(h21(vec2(sd,float(j)+13.))<.5?-1.:1.);px.x+=kk;}
    else if(dd<=0.&&dd>-cw){float u=1.+dd/cw,rw=floor(px.y),hr=h21(vec2(rw,sd+11.));px.x+=u*res.x*(clamp(e2.y,-.6,.6)*.25+sign(e2.y+.001)*.03)*(.5+hr)+u*(hr-.5)*4.;}}}
  else if(e.x<2.5){float dd=(e.z-sy)/max(e.w,.01);if(dd>0.&&dd<1.){px.x+=env*jmp*e2.x*res.x*1.4*(exp(-dd*6.)+.15*(1.-dd));esp+=env*(.6+abs(e2.x)*2.);}}
  else if(e.x<3.5){float yb=e.z+life*e2.y*.25+.01*(jmp-1.);if(abs(sy-yb)<e.w*.22*jmp)est=max(est,env);}
  else{float dd=(e.z-sy)/max(e.w,.01);if(dd>0.&&dd<1.)px.x+=env*(jmp*e2.x*res.x*dd*1.6+(h21(vec2(floor(px.y),sd))-.5)*e2.y*res.x*.15);}}
 /* ORDER OF EFFECTS. The picture travels the way a real one does, and each stage only sees what came before it:
    1 the picture and its processor (scramble, burn, key are applied as the picture is read, in proc)
    2 the tape: streak, pink and blue, static bars from disturbances and shuttle, head clog, tape age
    3 the aerial: ghost, hum, snow
    4 the set's circuits: brightness and colour decoded apart (sg, bleed), ring, colour lock, then the colour killer of a weak signal
    5 the tube: gun split, phosphor colour, interlace, beam, mask, glow, glass
    (positions are undone in the reverse order above: glass, then sync, then hum, then tape.) */
 vec3 c=sg(px);
 /* split: the red and blue guns drift apart, fringing edges magenta and cyan. It is a fault of the tube, but it has to be read here, from three places in the picture */
 float spl=split+esp;if(spl>0.){float o=spl*(2.5+sb.x*3.);c=vec3(sg(px+vec2(o,0.)).r,c.g,sg(px-vec2(o,0.)).b);}
 /* colour bleeds to the right, as on a weak signal: brightness stays sharp, colour smears */
 if(bleed>0.){vec3 ch=vec3(0.);float wsum=0.;for(int j=0;j<5;j++){float w=exp(-float(j)*.7);vec3 cj=fet(px-vec2(float(j)*bleed*1.4,0.));ch+=(cj-lu(cj))*w;wsum+=w;}c=lu(c)+mix(c-lu(c),ch/wsum,min(1.,bleed*1.5));c=max(c,0.);}
 /* --- 2 the tape --- */
 /* streak: on some rows the colour gets stuck and drags far to the right; hits pick new rows */
 if(streak>0.){float rw=floor(px.y),hs=h21(vec2(rw*.37,floor(gt*2.)));if(hs<streak*.6){float L=4.+h21(vec2(rw,floor(gt)))*res.x*.25*streak;vec3 st=vec3(0.);
  for(int j=1;j<7;j++){vec3 cj=fet(px-vec2(L*float(j)/6.,0.));st=max(st,cj*(1.-float(j)/8.));}c=max(c,st*(.6+.4*hs));}}
 c=pinkOn(c,px);
 if(est>0.){float n=h21(floor(px/vec2(2.,1.))+fract(t*23.)*vec2(41.,17.));c=mix(c,vec3(.12+.32*n*n)*vec3(.95,1.,1.05),est);}
 c=c*edim+vec3(eadd)*step(.03,lu(c));
 /* head clog: dirt on the tape head. The picture goes weak and breaks into streaks of noise, in bands that wander, more and more until a knock clears it */
 if(clog>0.){float rw=floor(px.y),tt=floor(t*13.),n=h21(vec2(floor(px.x/(5.+22.*h21(vec2(rw,tt)))),rw)+tt*vec2(7.,13.)),bd=vn(vec2(s.y*5.+t*.6,t*1.1)),
   k=smoothstep(1.05-clog*1.1,1.25-clog*.9,bd*.7+n*.55);c=mix(c*(1.-.6*clog),vec3(.06+.5*n*n)*vec3(.95,1.,1.05),k);}
 /* a worn tape: grain that is longer than it is tall, big soft blotches of wrong colour, washed out colour and lifted blacks */
 if(age>0.){float an=h21(vec2(floor(px.x/3.),floor(px.y))+fract(t*17.)*vec2(31.,57.));vec3 cb=spec2(vn(vec2(px.x/13.,px.y/3.)+floor(t*20.)*vec2(17.,9.))*2.);
  c=max(c+(an-.5)*age*.13+(cb-lu(cb))*age*.16*(.25+lu(c)),0.);c=mix(c,vec3(lu(c)),age*.25)+age*.012;}
 /* --- 3 the aerial --- */
 {float gho=ghost+sig*.5;if(gho>0.)c+=gho*.3*fet(px-vec2(res.x*.045,0.))*vec3(.9,.95,1.);}
 c*=1.-min(.85,hum*.9*hb);
 /* snow is noise in the signal, so it is made of picture pixels and goes through the beam and the mask like everything else */
 {float sn=snow+sig*.7;if(sn>0.){float n=h21(floor(px/vec2(1.6,1.))+fract(t*29.7)*vec2(91.3,37.9));c=c*(1.-sn*.2)+vec3(n*n)*sn*.3;}}
 /* --- 4 the set's circuits --- */
 /* ring: the circuits overshoot at a sharp edge and take a moment to settle, leaving a bright lip and faint echoes to its right */
 if(ring>0.){float l0=lu(c),l2=lu(fet(px-vec2(2.,0.))),l4=lu(fet(px-vec2(4.,0.))),l6=lu(fet(px-vec2(6.,0.)));c=max(c+ring*(.55*(l0-l2)-.5*(l2-l4)+.25*(l4-l6)),0.);}
 /* colour lock: the set's colour reference drifts, so every hue slides round together and then snaps back; when it loses lock altogether the hues run down the screen in bands */
 if(chue!=0.||cband>0.)c=max(hrot(c,chue+cband*(s.y*18.85+t*11.)),0.);
 /* a weak signal: the picture fades and the set keeps losing the colour, in whole frames or in bands, and showing black and white */
 if(sig>0.){float kb=step(vn(vec2(s.y*1.7+floor(t*7.)*3.1,floor(t*7.))),sig*.75);c=mix(c,vec3(lu(c)),kb)*(1.-.25*sig);}
 /* --- 5 the tube --- */
 if(look==2){float l=lu(c)*1.25;c=mix(c1*.95,mix(c1,vec3(1.),.45),clamp(l-.6,0.,1.))*l;}
 /* bright parts bloom: a hard-driven beam is fatter, so bright pixels spill into their neighbours while dark ones stay thin */
 if(bloomk>0.){vec3 nb=max(fet(px-vec2(1.,0.)),fet(px+vec2(1.,0.)));c=max(c,nb*smoothstep(.55,1.1,lu(nb))*bloomk*.8);}
 c*=1.-lace*.05*fld;
 /* each row of pixels is a beam: thinner in the dark, fatter where it is bright, with a dark gap between rows */
 vec2 f=fract(px)-.5;float lm=max(c.r,max(c.g,c.b)),wd=mix(.5,.2,scan)*(1.+lm*.6);c*=mix(1.,exp(-f.y*f.y/(2.*wd*wd))*1.3,scan);
 /* the phosphor mask: dots in threes (tube), stripes (grille), or one phosphor (mono). Each picture pixel shows a little gap at its sides */
 float P=scr.x/res.x,cx=px.x*3.,lx=fract(cx)-.5;vec3 oh=vec3(0.);float ci=mod(floor(cx),3.);oh[int(ci)]=1.;
 vec3 m;if(look==0){float ly=fract(px.y*2.+.5*mod(floor(cx/3.),2.))-.5;m=oh*smoothstep(.5,.28,length(vec2(lx,ly*.85)))*2.2;}
 else if(look==1)m=oh*smoothstep(.5,.25,abs(lx))*2.;else m=vec3(.7+.6*smoothstep(.5,.2,abs(lx)));
 c*=mix(vec3(1.),m,mask)*mix(1.,smoothstep(.5,.38,abs(f.x))*1.1,mask*.5);
 /* glow round bright parts, as light spreads inside the thick glass */
 if(bloomk>0.){vec3 g=vec3(0.);for(int i=0;i<8;i++){float an=float(i)*.785+.39;g+=soft(px+vec2(cos(an),sin(an))*(i%2==0?2.5:5.5));}if(look==2)g=c1*lu(g);c+=g/8.*bloomk*.55;}
 /* the glass: never quite black, a little darker at the edges, a soft sheen from a window behind you */
 vec3 base=vec3(.03,.034,.033);c+=base;
 c*=1.-.42*curve*pow(length(d)*.72,3.);
 c+=vec3(.75,.8,.85)*glass*(.05*exp(-pow(length((d-vec2(-.5,.55))*vec2(.85,1.7)),2.)*2.6)+.02*smoothstep(.85,1.,d.y)*(1.-abs(d.x)));
 /* the case round the screen, catching a little of the screen's light near its edge */
 /* a thin lit rim where the glass meets the case */
 vec3 bz=vec3(.011,.011,.012)+vec3(.05,.055,.06)*exp(-abs(sd)*90.)+soft(clamp(s,.02,.98)*res)*.08*exp(-max(sd,0.)*14.);
 o=vec4(mix(bz,c,inside),1.);})GLSL";
static const char* const WK_VEL = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D pic,pic2;uniform float psz,pasp;
vec2 wkE(){return pasp>=1.?vec2(psz,psz/pasp):vec2(psz*pasp,psz);}
vec2 wkPU(vec2 q,float sa){return (q-vec2(sa*.5,.5))/wkE()+.5;}
float wkSD(vec2 q,float sa){vec2 e=wkE(),u=(q-vec2(sa*.5,.5))/e+.5,s=texture(pic2,clamp(u,0.,1.)).rg;return (s.r-s.g)*psz+length(max(abs(u-.5)-.5,0.)*e);}
vec2 wkSG(vec2 q,float sa){float e=.006;return vec2(wkSD(q+vec2(e,0),sa)-wkSD(q-vec2(e,0),sa),wkSD(q+vec2(0,e),sa)-wkSD(q-vec2(0,e),sa))/(2.*e);}
uniform sampler2D vel,dye;uniform vec2 px,cur;uniform float dt,grav,curl,visc,turb,tsc,tend,hold,brk;uniform int puse,ns;uniform vec4 sp[16];uniform vec2 sv[16];uniform float whirl,shear;
float cu(vec2 u){vec2 d=px*3.5;return texture(vel,u+vec2(d.x,0)).y-texture(vel,u-vec2(d.x,0)).y-texture(vel,u+vec2(0,d.y)).x+texture(vel,u-vec2(0,d.y)).x;}
float dm(vec2 u){vec3 c=texture(dye,u).rgb;return c.r+c.g+c.b;}
void main(){vec2 q=vec2(uv.x*asp,uv.y),v0=texture(vel,uv).xy,v=texture(vel,uv-dt*v0*vec2(1./asp,1.)).xy;
 vec2 nb=(texture(vel,uv+vec2(px.x,0)).xy+texture(vel,uv-vec2(px.x,0)).xy+texture(vel,uv+vec2(0,px.y)).xy+texture(vel,uv-vec2(0,px.y)).xy)*.25;
 v=mix(v,nb,clamp(visc*dt*14.,0.,.85));v*=exp(-dt*(.2+visc*1.6));
 float m=min(dm(uv),2.5);v.y-=grav*m*dt;
 vec2 g=vec2(dm(uv+vec2(px.x,0))-dm(uv-vec2(px.x,0)),dm(uv+vec2(0,px.y))-dm(uv-vec2(0,px.y)));
 v+=tend*dt*smoothstep(.01,.2,length(g))*(vec2(vn(q*7.+vec2(t*.07,0.)),vn(q*7.+vec2(7.1,-t*.06)))-.5)*5.;
 {float e=.05;vec2 s=q*tsc+vec2(t*.04,-t*.03);float n0=vn(s)+.5*vn(s*1.9+3.1);vec2 cn=vec2(vn(s+vec2(0,e))+.5*vn((s+vec2(0,e))*1.9+3.1)-vn(s-vec2(0,e))-.5*vn((s-vec2(0,e))*1.9+3.1),-(vn(s+vec2(e,0))+.5*vn((s+vec2(e,0))*1.9+3.1)-vn(s-vec2(e,0))-.5*vn((s-vec2(e,0))*1.9+3.1)))/(2.*e);v+=turb*dt*cn*(.2+mid*.8)*.5;}
 v+=cur*dt;
 {vec2 d=q-vec2(asp*.5,.5);float r=length(d);v+=whirl*dt*vec2(-d.y,d.x)/(r*r+.04)*.16*smoothstep(.75,.2,r);v.x+=shear*dt*.9*sin(q.y*9.42+t*.07);}
 float wc=cu(uv);vec2 N=vec2(abs(cu(uv+vec2(px.x*4.,0)))-abs(cu(uv-vec2(px.x*4.,0))),abs(cu(uv+vec2(0,px.y*4.)))-abs(cu(uv-vec2(0,px.y*4.))));float nl=length(N);N/=nl+1e-5;
 v+=curl*dt*clamp(vec2(N.y,-N.x)*wc*smoothstep(.002,.02,nl)*7.,-.8,.8);
 for(int i=0;i<16;i++){if(i>=ns)break;vec2 dd=q-sp[i].xy;v+=sv[i]*exp(-dot(dd,dd)/(sp[i].z*sp[i].z));}
 if((puse>0&&puse<4)||puse>=5){float sd=wkSD(q,asp);vec2 gr=wkSG(q,asp);gr/=length(gr)+1e-4;float h=hold*(1.-brk);vec2 tg=vec2(-gr.y,gr.x);
  if(puse==1){v+=-gr*h*dt*1.2*smoothstep(.5,.1,sd)*step(0.,sd);float ins=smoothstep(.01,-.03,sd);v*=1.-clamp(ins*h*dt*9.,0.,.9);v+=tg*h*dt*.25*ins;}
  else if(puse==2){float nr=exp(-abs(sd)/.05);v=mix(v,tg*.35*h,clamp(nr*h*dt*6.,0.,.6));v-=gr*sd*h*dt*24.*exp(-abs(sd)/.12);}
  else if(puse==5){float ins=smoothstep(.01,-.03,sd);v+=-gr*h*dt*1.4*smoothstep(.35,.04,sd)*step(0.,sd);v*=1.-clamp(ins*h*dt*5.,0.,.85);v+=tg*h*dt*.2*ins;}
  else if(puse==6){float ins=smoothstep(.006,-.006,sd);v=mix(v,gr*.25,ins);v+=gr*dt*2.*exp(-abs(sd)/.02);}
  else{float ins=smoothstep(.006,-.006,sd);v=mix(v,gr*.12,ins*min(1.,h*1.5));v+=gr*h*dt*3.*exp(-abs(sd)/.025);}}
 float l=length(v);if(l>2.2)v*=2.2/l;o=vec4(v,0.,1.);})GLSL";
static const char* const WK_JAC = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D vel,pr;uniform vec2 px;
void main(){float dv=(texture(vel,uv+vec2(px.x,0)).x-texture(vel,uv-vec2(px.x,0)).x+texture(vel,uv+vec2(0,px.y)).y-texture(vel,uv-vec2(0,px.y)).y)*.5;
 float s=texture(pr,uv+vec2(px.x,0)).r+texture(pr,uv-vec2(px.x,0)).r+texture(pr,uv+vec2(0,px.y)).r+texture(pr,uv-vec2(0,px.y)).r;o=vec4((s-dv*px.y)*.25,0.,0.,1.);})GLSL";
static const char* const WK_PROJ = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D vel,pr;uniform vec2 px;
void main(){vec2 v=texture(vel,uv).xy,gp=vec2(texture(pr,uv+vec2(px.x,0)).r-texture(pr,uv-vec2(px.x,0)).r,texture(pr,uv+vec2(0,px.y)).r-texture(pr,uv-vec2(0,px.y)).r)/(2.*px.y);o=vec4(v-gp,0.,1.);})GLSL";
static const char* const WK_DYE = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D pic,pic2;uniform float psz,pasp;
vec2 wkE(){return pasp>=1.?vec2(psz,psz/pasp):vec2(psz*pasp,psz);}
vec2 wkPU(vec2 q,float sa){return (q-vec2(sa*.5,.5))/wkE()+.5;}
float wkSD(vec2 q,float sa){vec2 e=wkE(),u=(q-vec2(sa*.5,.5))/e+.5,s=texture(pic2,clamp(u,0.,1.)).rg;return (s.r-s.g)*psz+length(max(abs(u-.5)-.5,0.)*e);}
vec2 wkSG(vec2 q,float sa){float e=.006;return vec2(wkSD(q+vec2(e,0),sa)-wkSD(q-vec2(e,0),sa),wkSD(q+vec2(0,e),sa)-wkSD(q-vec2(0,e),sa))/(2.*e);}
uniform sampler2D dye,vel;uniform vec2 px;uniform float dt,fade,bleed,feed,detail,hold;uniform int puse,ns,drain,pmatch;uniform vec4 sp[16];uniform vec3 sc[16];uniform float sl[16];uniform vec3 p1,p2,p3;
void main(){vec2 q=vec2(uv.x*asp,uv.y),v=texture(vel,uv).xy;vec4 c4=texture(dye,uv-dt*v*vec2(1./asp,1.));vec3 c=c4.rgb;float la=c4.a*fade*exp(-dt*.7);
 vec3 nb=(texture(dye,uv+vec2(px.x,0)).rgb+texture(dye,uv-vec2(px.x,0)).rgb+texture(dye,uv+vec2(0,px.y)).rgb+texture(dye,uv-vec2(0,px.y)).rgb)*.25;
 c=mix(c,nb,clamp(bleed*dt*9.,0.,.8))*fade;
 float dr=drain==0?smoothstep(.1,0.,uv.y):drain==1?smoothstep(.9,1.,uv.y):drain==2?smoothstep(.9,1.,uv.x):smoothstep(.42,.5,max(abs(uv.x-.5),abs(uv.y-.5)));c*=1.-dt*1.6*dr;
 for(int i=0;i<16;i++){if(i>=ns)break;vec2 dd=q-sp[i].xy;float gs=sp[i].w*exp(-dot(dd,dd)/(sp[i].z*sp[i].z));c+=sc[i]*gs;la+=sl[i]*gs;}
 if(puse==6){float ins=smoothstep(.004,-.004,wkSD(q,asp)),k6=1.-clamp(dt*14.*ins,0.,1.);c*=k6;la*=k6;}
 else if(puse>0&&puse<5){float sd=wkSD(q,asp);vec2 u=wkPU(q,asp);vec3 pc=textureLod(pic,clamp(u,0.,1.),1.).rgb;
  float lu=dot(pc,vec3(.3,.59,.11));vec3 w;
  /* picture colours: each part feeds the ink whose colour is nearest. the ink's colours: the picture's darks, mids and lights feed inks 1, 2 and 3 */
  if(pmatch==1)w=vec3(exp(-dot(pc-p1,pc-p1)*7.),exp(-dot(pc-p2,pc-p2)*7.),exp(-dot(pc-p3,pc-p3)*7.));
  else w=vec3(1.-smoothstep(.2,.5,lu),1.-abs(lu-.5)*2.4,smoothstep(.5,.8,lu))+.05;w/=w.x+w.y+w.z+1e-4;
  float tone=mix(1.,.3+1.4*lu,detail),ins=smoothstep(0.,-.025,sd),k=clamp(feed*dt*2.5,0.,1.);
  /* the ink settles toward a set thickness inside the shape, so the shape fills and holds without flooding */
  /* a clear band just outside the shape keeps its outline readable (the hold fader sets how clear) */
  if(puse==1){vec3 tg=w*1.15*tone*(.75+.5*vn(q*7.+t*.15));c=max(c,mix(c,tg,k*ins));c*=1.-clamp(dt*hold*5.*smoothstep(.0,.05,sd)*smoothstep(.3,.12,sd),0.,.6);}
  else if(puse==2){float rim=exp(-abs(sd)/.016);vec3 tg=w*1.2*(.6+.6*vn(q*12.-t*.25));c=max(c,mix(c,tg,k*rim*1.5));c*=1.-clamp(dt*hold*5.*smoothstep(.03,.07,abs(sd))*smoothstep(.3,.12,abs(sd)),0.,.6);}
  else if(puse==3)c*=1.-dt*6.*smoothstep(.004,-.004,sd);
  else{vec3 tg=w*.55*tone*(.6+.6*vn(q*6.+t*.12));c=max(c,mix(c,tg,k*ins*.6));}}
 o=vec4(min(c,vec3(2.4)),clamp(la*(1.-dt*1.6*dr),0.,2.4));})GLSL";
static const char* const WK_SHOW = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D pic,pic2;uniform float psz,pasp;
vec2 wkE(){return pasp>=1.?vec2(psz,psz/pasp):vec2(psz*pasp,psz);}
vec2 wkPU(vec2 q,float sa){return (q-vec2(sa*.5,.5))/wkE()+.5;}
float wkSD(vec2 q,float sa){vec2 e=wkE(),u=(q-vec2(sa*.5,.5))/e+.5,s=texture(pic2,clamp(u,0.,1.)).rg;return (s.r-s.g)*psz+length(max(abs(u-.5)-.5,0.)*e);}
vec2 wkSG(vec2 q,float sa){float e=.006;return vec2(wkSD(q+vec2(e,0),sa)-wkSD(q-vec2(e,0),sa),wkSD(q+vec2(0,e),sa)-wkSD(q-vec2(0,e),sa))/(2.*e);}
uniform sampler2D dye;uniform vec2 mctr,lpos;uniform float sasp,rot,mang,seam,bend,nest,look,zm,mtw,npc,lev,dark,shad,soft,shaft,haze,rim,glowin,sheen,gsz,contr,beam,fill,blend,feather,lines,psy,brk,outl,spill,depth,heat,gdet,gph,gtint,hi,plev,pshow,plift,pglow,pback,pshad,pmu;
uniform int mt,flip,ltype,gobo,mixm,surf,puse,gstyle;uniform vec3 lcol,fcol,gw;
float LD;
float sab(float x,float s){return sqrt(x*x+s*s)-s;}
vec2 mapq(vec2 p){if(mt==0){LD=9.;p*=min(zm,1.);return p/vec2(sasp,1.)+.5;}p-=mctr;if(mt==5)p.y+=.5;float ca=cos(rot+mang),sa=sin(rot+mang);p=mat2(ca,-sa,sa,ca)*p;float r=length(p);LD=9.;
 if(nest>0.){float R=mix(1.5,.16,nest),rr=R*(1.-abs(1.-mod(r/R,2.)));p*=rr/max(r,1e-4);r=rr;}
 if(mt==1){LD=abs(p.x);p.x=sab(p.x,seam*.07);}
 else if(mt==2){LD=min(abs(p.x),abs(p.y));p=vec2(sab(p.x,seam*.07),sab(p.y,seam*.07));}
 else if(mt==3||mt==5){float a=atan(p.x,p.y)+bend*r*2.2,sg=(mt==5?3.14159265:6.2831853)/npc,k=floor(a/sg+.5),ai=a-k*sg;
  bool rf=flip==0||(flip==2&&mod(k,2.)<.5);LD=r*sin(max(sg*.5-abs(ai),0.));if(rf){LD=min(LD,r*abs(sin(ai)));ai=sab(ai,seam*.22);}p=r*vec2(sin(ai),cos(ai));}
 else if(mt==4){float s=2.2/(1.+npc*.6);vec2 g=p/s+.5,f=flip==1?fract(g):flip==2?vec2(1.-abs(1.-mod(g.x,2.)),fract(g.y)):1.-abs(1.-mod(g,2.));p=(f-.5)*s;LD=min(s*.5-abs(p.x),s*.5-abs(p.y));}
 float cb=cos(mtw),sb=sin(mtw);p=mat2(cb,-sb,sb,cb)*p;p.y+=look*.5;p*=zm;return p/vec2(sasp,1.)+.5;}
float densP(vec2 p){vec3 c=texture(dye,mapq(p)).rgb;return c.r+c.g+c.b;}
/* paint: each ink soaks up the light its colour lacks, so blue and yellow make green. light: colours add. layers: the thickest ink wins, softly */
vec3 kab(vec3 c){return -log(max(c,vec3(.035)));}
vec3 inkCol(vec3 a){float s=a.r+a.g+a.b+1e-4;vec3 w=a/s,col;
 if(mixm==0)col=exp(-(kab(c1)*w.x+kab(c2)*w.y+kab(c3)*w.z));
 else if(mixm==1)col=w.x*c1+w.y*c2+w.z*c3;
 else{vec3 e=pow(w,vec3(5.));e/=e.x+e.y+e.z;col=e.x*c1+e.y*c2+e.z*c3;}
 return col/max(max(col.r,col.g),max(col.b,.16));}
float gobF(vec2 g){g*=mix(.5,2.3,gsz);
 if(gobo==1)return smoothstep(.2,.62,abs(fract(g.x*6.)-.5)*2.);
 if(gobo==2)return smoothstep(.44,.6,fbm(g*3.+vec2(t*.03,t*.02)+low*.12));
 if(gobo==3){vec2 f=abs(fract(g*vec2(2.,1.5)+.5)-.5);return smoothstep(.015,.05,min(f.x,f.y));}
 if(gobo==4){vec2 z=g*5.;float cz=abs(sin(z.x+sin(z.y*1.3+t*.5)*1.4)+sin(z.y*1.1+sin(z.x*.9-t*.45)*1.4));return .2+1.15*pow(1.-clamp(cz*.5,0.,1.),3.);}
 return 1.;}
void main(){vec2 p=(uv-.5)*vec2(asp,1.);
 if(surf==1)p+=.0035*vec2(sin(p.y*22.+t*.8),cos(p.x*19.-t*.7));
 vec2 u0=mapq(p);float ld0=LD;vec3 cs=texture(dye,u0).rgb;
 vec3 cb=vec3(0.);float br=.004+blend*.04;for(int i=0;i<8;i++){float a=float(i)*.7854+.2;cb+=texture(dye,u0+vec2(cos(a),sin(a))*br*(i%2==0?1.:.6)*vec2(1./sasp,1.)).rgb;}cb/=8.;
 vec2 tx=vec2(1.5/(240.*sasp),1.5/240.);vec3 cf=(texture(dye,u0+vec2(tx.x,0)).rgb+texture(dye,u0-vec2(tx.x,0)).rgb+texture(dye,u0+vec2(0,tx.y)).rgb+texture(dye,u0-vec2(0,tx.y)).rgb)*.25;
 float ms=cs.r+cs.g+cs.b,mb=cb.r+cb.g+cb.b,m=max(0.,ms+feather*2.*(ms-(cf.r+cf.g+cf.b)));
 vec3 C=inkCol(mix(cs,cb,blend*.9)+1e-4);
 float e=.0035;vec2 gr=vec2(densP(p+vec2(e,0))-densP(p-vec2(e,0)),densP(p+vec2(0,e))-densP(p-vec2(0,e)))/(2.*e);float edge=1.-exp(-length(gr)*.06);vec2 n2=gr/(length(gr)+1e-4);
 /* the glow inside the ink: which ink glows, how deep the light sits, and the shape it takes */
 vec3 cw=vec3(0.);float bw=.018+spill*.09;for(int i=0;i<8;i++){float a=float(i)*.7854+.4;cw+=texture(dye,u0+vec2(cos(a),sin(a))*bw*vec2(1./sasp,1.)).rgb;}cw/=8.;
 float fs=dot(cs+cb,gw)/(ms+mb+1e-4),md=mix(m,mb,depth*.85);vec3 Cg=inkCol((mix(cs,cb,.5+depth*.4))*gw+1e-4);
 float G=0.;
 if(gstyle==0){float mh=mix(m,mb,depth*.5);G=pow(smoothstep(.04,1.25,mh),1.3)*1.9+(1.-exp(-m*1.6))*.25;}
 else if(gstyle==1){float th=1.-exp(-md*1.5);G=th*(1.-th)*3.6*(.55+.9*edge)+edge*.25*th;}
 else if(gstyle==2){float k=1.6+gdet*6.,v=abs(fract(md*k+fbm(u0*vec2(sasp,1.)*2.6)*.7-gph*.3)-.5);G=smoothstep(.045+depth*.13,0.,v)*smoothstep(.04,.4,md)*1.7+smoothstep(.2,1.6,md)*.12;}
 else if(gstyle==3){vec2 q=u0*vec2(sasp,1.)*(10.+gdet*34.)+vec2(gph*.6,-gph*.35);vec2 id=floor(q),f=fract(q)-.5;float sp=0.;
  for(int j=0;j<4;j++){vec2 o=vec2(float(j%2),float(j/2))-step(f,vec2(0.));vec2 c0=id+o;float h=h21(c0);vec2 pp=o+vec2(h21(c0+3.1),h21(c0+7.7))*.8-.4;float d=length(f-pp);
   float tw=.35+.65*pow(.5+.5*sin(t*(.6+h*2.2)+h*40.+gph*2.),3.);sp+=exp(-d*d/(.006+depth*.025))*tw*step(.35,h);}
  G=sp*smoothstep(.04,.45,md)*(1.4+hi*2.2)+(1.-exp(-md*1.4))*.3;}
 else if(gstyle==4){float ph=md*(1.3+gdet*3.4)-gph;G=pow(.5+.5*cos(6.2832*ph),3.+(1.-depth)*9.)*smoothstep(.04,.42,md)*2.+smoothstep(.2,1.6,md)*.1;}
 else G=(1.-exp(-md*1.3))*1.15;
 G*=fs;
 vec3 GC=mix(Cg,lcol,gtint);GC=mix(GC,vec3(1.,.93,.82),heat*smoothstep(.45,1.7,G*lev));GC*=mix(1.,.55,heat*(1.-smoothstep(.1,.8,G*lev)));
 vec3 glo=GC*G*lev;
 /* the anywhere plumes carry their own light, fed by the music (plev) */
 {float A=texture(dye,u0).a;glo+=mix(inkCol(cs+1e-4),lcol,gtint*.5)*(1.-exp(-A*2.2))*plev*1.6;}
 float mw=cw.r+cw.g+cw.b;vec3 Cw=mix(inkCol(cw*gw+1e-4),lcol,gtint);float fsw=dot(cw,gw)/(mw+1e-4);
 vec3 halo=Cw*lev*spill*smoothstep(0.,1.3,mw)*fsw*(gstyle==5?1.5:.65);
 /* where the light is, which way it comes from, and how far it travels through the water to get here */
 vec2 rel=p-lpos,Ld;float Lm=0.,mask=1.,s1=p.x,s2=p.y;
 if(ltype==0){vec2 D=normalize(-lpos+vec2(1e-3,0.));float al=dot(rel,D),ac=dot(rel,vec2(-D.y,D.x)),wd=.08+beam*.5+max(al,0.)*(.04+beam*.3);
  mask=(1.-smoothstep(wd*(.75-.65*soft),wd,abs(ac)))*smoothstep(-.08,.12,al);Ld=-D;Lm=clamp(al+.04,0.,1.8);s1=ac/max(wd,.05)*.35;s2=al*.6;}
 else if(ltype==1||ltype==4){float dl=length(rel);Ld=-rel/max(dl,1e-4);Lm=min(dl,1.6);mask=1./(1.+dl*dl*mix(7.,.7,beam));s1=atan(rel.y,rel.x)*.45;s2=dl;}
 else{Ld=normalize(-rel+vec2(1e-3,0.));mask=ltype==2?exp(-dot(rel,rel)*mix(5.,.45,beam)):1.;s1=rel.x;s2=rel.y;}
 float Tr=1.;if(Lm>0.){float acc=0.,st=Lm/14.;vec2 pe=vec2(-Ld.y,Ld.x);
  for(int i=0;i<14;i++){float s=(float(i)+.6)*st;acc+=densP(p+Ld*s+pe*(mod(float(i),2.)-.5)*soft*s*.5)*st;}Tr=exp(-acc*shad*4.5);}
 float g=gobF(vec2(s1,s2));
 if(puse==4){float sh=smoothstep(.01,-.015,wkSD(u0*vec2(sasp,1.),sasp));g*=mix(1.,sh,1.-brk*.7);mask=max(mask,sh*.75);}
 if(ltype<0){Lm=0.;mask=0.;}
 float I=outl*mask*Tr*g,I0=outl*mask*g;
 float amb=(1.-dark)*.2,ak=surf==3?.9:surf==1?1.15:1.4,al=1.-exp(-m*ak);
 if(surf==2)C=mix(vec3(dot(C,vec3(.33))),C,clamp(I*1.6+G*lev*1.2,0.,1.));
 float face=max(-dot(n2,Ld),0.);vec3 col;
 if(ltype==2){col=lcol*I0*(.1+.9*shaft)*exp(-(kab(c1)*cs.r+kab(c2)*cs.g+kab(c3)*cs.b)*shad*1.3-m*shad*.3)+C*al*amb;}
 else{col=C*al*(amb+I*2.)*(ltype==4?.35:1.);
  col+=mix(C,vec3(1.),.35)*lcol*rim*face*edge*I0*(.35+.65*Tr)*(ltype==4?3.:1.2);
  float hz=.5+.5*fbm(p*3.+vec2(t*.02,-t*.015));col+=lcol*shaft*I*(1.-al)*hz*(.04+haze*.4)*(surf==1?1.8:1.)*(ltype==0?1.:.6);}
 col+=glo*(surf==3?.8:1.)+halo*(1.-al*.7);
 {vec2 fp=-lpos-p;float f2=max(-dot(n2,normalize(fp)),0.);col+=fcol*C*al*fill*(.3+mid*.6)*(.35+.65*f2)*.55*(ltype<0?.25:1.);}
 if(sheen>0.||surf==3){vec3 nn=normalize(vec3(-gr*.012,1.)),l3=normalize(vec3(Ld,.55));float spc=pow(max(dot(reflect(-l3,nn),vec3(0,0,1)),0.),surf==3?32.:14.);col+=lcol*spc*(sheen+(surf==3?.55:0.))*al*(.12+outl*.9+G*lev*.5)*(.4+.6*Tr);}
 if(surf==3){float fil=abs(fract(m*2.6+fbm(u0*vec2(sasp,1.)*6.)*1.3)-.5);col+=C*lcol*smoothstep(.07,0.,fil)*al*.35*(.15+I+G*lev);}
 if(surf==4){col*=.6;col+=mix(C,vec3(1.,.86,.62),.3)*edge*pow(al,.7)*(.2+lev*1.1)*1.1+C*pow(al,3.)*.25*lev;}
 if(lines>0.&&mt>0){float fw=.0022+.0015*glow,ln=exp(-ld0/fw)*.85+exp(-ld0/(fw*7.))*.22*glow;col+=lcol*lines*ln*(.1+.5*lev+.5*I)*(.25+.75*smoothstep(.0,.5,al))*exp(-length(p-mctr)*.8);}
 col+=C*al*flash*.22;
 col=max(col,0.);col=pow(col,vec3(1.+contr*.8))*(1.+contr*.7);
 if(abs(psy)>.001){float band=al*2.6+length(p)*3.5-t*.5+low*1.5;col=max(hrot(col,psy*(2.2*sin(band)+1.4*sin(band*.37+t*.3))),0.);}
 col/=1.+max(col.r,max(col.g,col.b))*.25;
 /* the picture in front: a shadow and a backlight in the water round it, the picture itself (or its dark shape), and a lit outline; the music lifts it */
 if(puse>=5){vec2 qq=p+vec2(sasp*.5,.5);float sd=wkSD(qq,sasp),ins=smoothstep(.003,-.003,sd),ou=max(sd,0.);
  vec3 pc=texture(pic,clamp(wkPU(qq,sasp),0.,1.)).rgb;pc=pow(pc,vec3(1.-plift*.45))*(.55+plift*.9)*(1.+pmu*.7);
  col*=1.-pshad*.85*exp(-ou/.05)*(1.-ins);
  col+=lcol*pback*exp(-ou/(.02+.08*pback))*(1.-ins)*(.35+pmu*.9)*.9;
  col=mix(col,pc*pshow,ins);
  col+=mix(lcol,inkCol(cs+1e-4),.5)*exp(-abs(sd)/.006)*pglow*(.5+pmu*1.2);}
 o=vec4(col,1.);})GLSL";
static const char* const WK_TRAIL = R"GLSL(#version 330 core
precision highp float;in vec2 uv;out vec4 o;
uniform float t,asp,glow,flash,low,mid,high,lvl,ph,pz;uniform vec3 c1,c2,c3;
vec3 pal(float i){i=mod(i,3.);return i<1.?mix(c1,c2,i):i<2.?mix(c2,c3,i-1.):mix(c3,c1,i-2.);}
float h21(vec2 p){p=fract(p*vec2(123.34,456.21));p+=dot(p,p+45.32);return fract(p.x*p.y);}
float vn(vec2 p){vec2 i=floor(p),f=fract(p);f=f*f*(3.-2.*f);return mix(mix(h21(i),h21(i+vec2(1,0)),f.x),mix(h21(i+vec2(0,1)),h21(i+1.),f.x),f.y);}
float fbm(vec2 p){float s=0.,a=.5;for(int i=0;i<4;i++){s+=a*vn(p);p=p*2.03+vec2(1.7,9.2);a*=.5;}return s;}
vec3 hrot(vec3 c,float a){const vec3 k=vec3(.57735);float ca=cos(a),sa=sin(a);return c*ca+cross(k,c)*sa+k*dot(k,c)*(1.-ca);}
/* mirror: off, 2, 4, 6 or 8 matching pieces. 6 and 8 fold the picture round the middle like a kaleidoscope, always matching left to right */
vec2 kal(vec2 d,int m){if(m==1)d.x=abs(d.x);else if(m==2)d=abs(d);else if(m>2){float sg=6.2831853/(m==3?3.:4.),a=atan(d.x,d.y);a=abs(mod(a+sg*.5,sg)-sg*.5);d=length(d)*vec2(sin(a),cos(a));}return d;}
float L(float d){float fw=max(fwidth(d),1e-4);return smoothstep(fw*1.5,0.,abs(d))+exp(-abs(d)/(fw*4.+.01))*.32*glow;}
uniform sampler2D cur,trail;uniform float tdec,tzoom,psy,cap,trot,drift,shift;uniform int tm;
void main(){vec2 d=(uv-.5)*vec2(asp,1.);vec3 pv;vec2 px=vec2(1./asp,1.);
 if(tm<2){float a=trot*(.45+.75/(1.+dot(d,d)*5.)),ca=cos(a),sa=sin(a);d=mat2(ca,-sa,sa,ca)*d*tzoom;pv=texture(trail,d/vec2(asp,1.)+.5).rgb;}
 else if(tm==2){float w=(vn(uv*vec2(asp,1.)*5.+vec2(0.,-t*.5))-.5)*2.;vec2 q=uv+vec2(sin(uv.y*24.+t*1.6)*.0011*drift*1.7+w*.0018*drift*1.7,-drift*.0085);
  float h=.0012+drift*.0012;pv=texture(trail,q).rgb*.5+(texture(trail,q+vec2(h,0.)*px).rgb+texture(trail,q-vec2(h,0.)*px).rgb)*.25;}
 else{float r=drift*.0072;vec3 b=vec3(0.);for(int i=0;i<8;i++){float a=float(i)*.7854+t*.3;b+=texture(trail,uv+vec2(cos(a),sin(a))*r*px).rgb;}b/=8.;
  pv=mix(texture(trail,(uv-.5)*(1.-.0008*drift)+.5).rgb,b,.8);float mx=max(max(pv.r,pv.g),max(pv.b,1e-4));pv=mix(pv,pv*pv/mx,.035);}
 if(shift>0.)pv=max(hrot(pv,shift*.07),0.);
 if(psy>0.)pv=max(hrot(pv,psy*.22),0.);pv=pv*tdec-.003;
 o=vec4(max(texture(cur,uv).rgb*cap,pv),1.);})GLSL";
}
