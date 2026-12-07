// ---------------------------------------------------------------- WebGL helpers
const cv=document.getElementById('cv');const gl=cv.getContext('webgl2',{antialias:false,alpha:false,powerPreference:'high-performance'});
const HF=!!gl.getExtension('EXT_color_buffer_float')||!!gl.getExtension('EXT_color_buffer_half_float');gl.getExtension('OES_texture_float_linear');
const ANISO=gl.getExtension('EXT_texture_filter_anisotropic');
const GLSL='#version 300 es\nprecision highp float;precision highp int;precision highp sampler2DArray;precision highp sampler2DShadow;\n';
function sh(t,s){const x=gl.createShader(t);gl.shaderSource(x,GLSL+s);gl.compileShader(x);if(!gl.getShaderParameter(x,gl.COMPILE_STATUS)){const e=gl.getShaderInfoLog(x);console.error(e+'\n'+s.split('\n').slice(0,3).join('\n'));throw new Error(e)}return x}
function prog(vs,fs,attrs){const p=gl.createProgram();gl.attachShader(p,sh(gl.VERTEX_SHADER,vs));gl.attachShader(p,sh(gl.FRAGMENT_SHADER,fs));(attrs||[]).forEach((a,i)=>gl.bindAttribLocation(p,i,a));gl.linkProgram(p);
 if(!gl.getProgramParameter(p,gl.LINK_STATUS)){console.error(gl.getProgramInfoLog(p));throw new Error('link')}
 const u={},n=gl.getProgramParameter(p,gl.ACTIVE_UNIFORMS);for(let i=0;i<n;i++){const a=gl.getActiveUniform(p,i);const nm=a.name.replace('[0]','');u[nm]={l:gl.getUniformLocation(p,a.name),t:a.type,n:a.size}}return{p,u}}
let curP=null,texUnit=0;
let RO=[0,0,0];function use(pr,U){gl.useProgram(pr.p);curP=pr;texUnit=0;if(pr.u.uO)gl.uniform3fv(pr.u.uO.l,RO);if(U)setU(U)}
function setU(U){const pr=curP;for(const k in U){const d=pr.u[k];if(!d)continue;const v=U[k];
 switch(d.t){case gl.FLOAT:d.n>1?gl.uniform1fv(d.l,v):gl.uniform1f(d.l,v);break;case gl.FLOAT_VEC2:gl.uniform2fv(d.l,v);break;case gl.FLOAT_VEC3:gl.uniform3fv(d.l,v);break;case gl.FLOAT_VEC4:gl.uniform4fv(d.l,v);break;
  case gl.FLOAT_MAT4:gl.uniformMatrix4fv(d.l,false,v);break;case gl.INT:case gl.BOOL:gl.uniform1i(d.l,v);break;
  default:{const tg=d.t===gl.SAMPLER_2D_ARRAY?gl.TEXTURE_2D_ARRAY:gl.TEXTURE_2D;gl.activeTexture(gl.TEXTURE0+texUnit);gl.bindTexture(tg,v);gl.uniform1i(d.l,texUnit++)}}}}
function tex2d(w,h,ifmt,fmt,type,filt,wrap){const t=gl.createTexture();gl.bindTexture(gl.TEXTURE_2D,t);gl.texImage2D(gl.TEXTURE_2D,0,ifmt,w,h,0,fmt,type,null);
 gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MIN_FILTER,filt);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_MAG_FILTER,filt);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_S,wrap||gl.CLAMP_TO_EDGE);gl.texParameteri(gl.TEXTURE_2D,gl.TEXTURE_WRAP_T,wrap||gl.CLAMP_TO_EDGE);t.w=w;t.h=h;return t}
const hdrTex=(w,h,f)=>HF?tex2d(w,h,gl.RGBA16F,gl.RGBA,gl.HALF_FLOAT,f||gl.LINEAR):tex2d(w,h,gl.RGBA8,gl.RGBA,gl.UNSIGNED_BYTE,f||gl.LINEAR);
const depthTex=(w,h)=>tex2d(w,h,gl.DEPTH_COMPONENT24,gl.DEPTH_COMPONENT,gl.UNSIGNED_INT,gl.NEAREST);
function fbo(cols,depth){const f=gl.createFramebuffer();gl.bindFramebuffer(gl.FRAMEBUFFER,f);const bufs=[];cols.forEach((c,i)=>{gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.COLOR_ATTACHMENT0+i,gl.TEXTURE_2D,c,0);bufs.push(gl.COLOR_ATTACHMENT0+i)});
 if(depth)gl.framebufferTexture2D(gl.FRAMEBUFFER,gl.DEPTH_ATTACHMENT,gl.TEXTURE_2D,depth,0);gl.drawBuffers(bufs.length?bufs:[gl.NONE]);
 const s=gl.checkFramebufferStatus(gl.FRAMEBUFFER);if(s!==gl.FRAMEBUFFER_COMPLETE)console.error('fbo incomplete '+s);f.w=(cols[0]||depth).w;f.h=(cols[0]||depth).h;gl.bindFramebuffer(gl.FRAMEBUFFER,null);return f}
function target(f){gl.bindFramebuffer(gl.FRAMEBUFFER,f);if(f)gl.viewport(0,0,f.w,f.h);else gl.viewport(0,0,cv.width,cv.height)}
const FSV=`void main(){vec2 p=vec2(gl_VertexID&1,gl_VertexID>>1)*2.;gl_Position=vec4(p*2.-1.,0,1);}`;
const emptyVAO=gl.createVertexArray();
function fsq(){gl.bindVertexArray(emptyVAO);gl.drawArrays(gl.TRIANGLES,0,3)}
// a mesh: interleaved floats [pos3 nrm3 uv2 ext4], optional instancing with 3 vec4 per instance
const VSTR=12*4;
function mesh(verts,idx){const vao=gl.createVertexArray();gl.bindVertexArray(vao);const vb=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,vb);gl.bufferData(gl.ARRAY_BUFFER,verts instanceof Float32Array?verts:new Float32Array(verts),gl.STATIC_DRAW);
 [[0,3,0],[1,3,12],[2,2,24],[3,4,32]].forEach(([i,n,o])=>{gl.enableVertexAttribArray(i);gl.vertexAttribPointer(i,n,gl.FLOAT,false,VSTR,o)});
 const ib=gl.createBuffer();gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,ib);const I=idx.length>65535||verts.length/12>65535?new Uint32Array(idx):new Uint16Array(idx);gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,I,gl.STATIC_DRAW);
 const inst=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,inst);for(let i=0;i<3;i++){gl.enableVertexAttribArray(4+i);gl.vertexAttribPointer(4+i,4,gl.FLOAT,false,48,i*16);gl.vertexAttribDivisor(4+i,1)}
 gl.bindVertexArray(null);return{vao,vb,ib,inst,n:idx.length,type:I instanceof Uint32Array?gl.UNSIGNED_INT:gl.UNSIGNED_SHORT,count:0,del(){gl.deleteVertexArray(vao);gl.deleteBuffer(vb);gl.deleteBuffer(ib);gl.deleteBuffer(inst)}}}
function setInst(m,arr,count){gl.bindBuffer(gl.ARRAY_BUFFER,m.inst);gl.bufferData(gl.ARRAY_BUFFER,arr,gl.DYNAMIC_DRAW);m.count=count}
function drawMesh(m){if(!m.count)return;gl.bindVertexArray(m.vao);gl.drawElementsInstanced(gl.TRIANGLES,m.n,m.type,0,m.count)}
const ATTR=['aP','aN','aUV','aE','iA','iB','iC'];
