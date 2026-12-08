// Forest: small OpenGL helpers (port of 03_gl.js). Included inside the body of Forest::Engine.

struct Uni { GLint loc = -1; GLenum type = 0; GLint n = 0; };
struct Prog { GLuint p = 0; std::unordered_map<std::string, Uni> u; };
struct Tex { GLuint id = 0; int w = 0, h = 0; };
struct Fbo { GLuint id = 0; int w = 0, h = 0; };
std::string glError;
Prog* curP = nullptr; int texUnit = 0;

GLuint compile (GLenum type, const char* src, const char* what)
{
    const GLuint x = glCreateShader (type); glShaderSource (x, 1, &src, nullptr); glCompileShader (x);
    GLint ok = 0; glGetShaderiv (x, GL_COMPILE_STATUS, &ok);
    if (! ok) { char log[2048] = {}; glGetShaderInfoLog (x, sizeof (log) - 1, nullptr, log); if (glError.empty()) glError = std::string ("forest ") + what + ": " + log; glDeleteShader (x); return 0; }
    return x;
}
bool makeProg (Prog& pr, const char* vs, const char* fs, std::initializer_list<const char*> attrs, const char* what)
{
    const GLuint v = compile (GL_VERTEX_SHADER, vs, what), f = compile (GL_FRAGMENT_SHADER, fs, what);
    if (v == 0 || f == 0) return false;
    pr.p = glCreateProgram(); glAttachShader (pr.p, v); glAttachShader (pr.p, f);
    GLuint i = 0; for (auto* a : attrs) glBindAttribLocation (pr.p, i++, a);
    glLinkProgram (pr.p); glDeleteShader (v); glDeleteShader (f);
    GLint ok = 0; glGetProgramiv (pr.p, GL_LINK_STATUS, &ok);
    if (! ok) { char log[2048] = {}; glGetProgramInfoLog (pr.p, sizeof (log) - 1, nullptr, log); if (glError.empty()) glError = std::string ("forest ") + what + " link: " + log; return false; }
    GLint n = 0; glGetProgramiv (pr.p, GL_ACTIVE_UNIFORMS, &n);
    for (GLint k = 0; k < n; ++k)
    {
        char name[128] = {}; GLint size = 0; GLenum type = 0; glGetActiveUniform (pr.p, (GLuint) k, sizeof (name) - 1, nullptr, &size, &type, name);
        std::string nm (name); const GLint loc = glGetUniformLocation (pr.p, name);
        if (auto b = nm.find ("[0]"); b != std::string::npos) nm.erase (b, 3);
        pr.u[nm] = { loc, type, size };
    }
    return true;
}
void use (Prog& pr) { glUseProgram (pr.p); curP = &pr; texUnit = 0; auto f = pr.u.find ("uO"); if (f != pr.u.end()) glUniform3f (f->second.loc, (GLfloat) RO[0], (GLfloat) RO[1], (GLfloat) RO[2]); }
const Uni* uni (const char* n) { auto f = curP->u.find (n); return f == curP->u.end() ? nullptr : &f->second; }
void UA (const char* n, const float* v)
{
    const Uni* d = uni (n); if (d == nullptr) return;
    switch (d->type)
    {
        case GL_FLOAT:      glUniform1fv (d->loc, d->n, v); break;
        case GL_FLOAT_VEC2: glUniform2fv (d->loc, d->n, v); break;
        case GL_FLOAT_VEC3: glUniform3fv (d->loc, d->n, v); break;
        case GL_FLOAT_VEC4: glUniform4fv (d->loc, d->n, v); break;
        case GL_FLOAT_MAT4: glUniformMatrix4fv (d->loc, 1, GL_FALSE, v); break;
        default: break;
    }
}
void U (const char* n, D v)
{
    const Uni* d = uni (n); if (d == nullptr) return;
    if (d->type == GL_INT || d->type == GL_BOOL) glUniform1i (d->loc, (GLint) v); else if (d->type == GL_FLOAT) glUniform1f (d->loc, (GLfloat) v);
}
void U (const char* n, const M4& m) { UA (n, m.data()); }
void U (const char* n, const V3& v) { const float f[3] = { (float) v[0], (float) v[1], (float) v[2] }; UA (n, f); }
void U (const char* n, std::initializer_list<D> v) { float f[16] = {}; size_t i = 0; for (D q : v) if (i < 16) f[i++] = (float) q; UA (n, f); }
void UT (const char* n, GLuint tex)
{
    const Uni* d = uni (n); if (d == nullptr) return;
    glActiveTexture ((GLenum) (GL_TEXTURE0 + texUnit)); glBindTexture (d->type == GL_SAMPLER_2D_ARRAY ? GL_TEXTURE_2D_ARRAY : GL_TEXTURE_2D, tex); glUniform1i (d->loc, texUnit++);
}
Tex tex2d (int w, int h, GLint ifmt, GLenum fmt, GLenum type, GLint filt, GLint wrap = GL_CLAMP_TO_EDGE)
{
    Tex t; t.w = w; t.h = h; glGenTextures (1, &t.id); glBindTexture (GL_TEXTURE_2D, t.id); glTexImage2D (GL_TEXTURE_2D, 0, ifmt, w, h, 0, fmt, type, nullptr);
    glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, filt); glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, filt);
    glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, wrap); glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, wrap); return t;
}
Tex hdrTex (int w, int h, GLint f = GL_LINEAR) { return tex2d (w, h, GL_RGBA16F, GL_RGBA, GL_HALF_FLOAT, f); }
Tex depthTex (int w, int h) { return tex2d (w, h, GL_DEPTH_COMPONENT24, GL_DEPTH_COMPONENT, GL_UNSIGNED_INT, GL_NEAREST); }
Fbo fbo (std::initializer_list<Tex> cols, const Tex* depth = nullptr)
{
    Fbo f; glGenFramebuffers (1, &f.id); glBindFramebuffer (GL_FRAMEBUFFER, f.id); GLenum bufs[4]; int n = 0;
    for (auto& c : cols) { glFramebufferTexture2D (GL_FRAMEBUFFER, (GLenum) (GL_COLOR_ATTACHMENT0 + n), GL_TEXTURE_2D, c.id, 0); bufs[n] = (GLenum) (GL_COLOR_ATTACHMENT0 + n); ++n; if (f.w == 0) { f.w = c.w; f.h = c.h; } }
    if (depth != nullptr) { glFramebufferTexture2D (GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, depth->id, 0); if (f.w == 0) { f.w = depth->w; f.h = depth->h; } }
    if (n > 0) glDrawBuffers (n, bufs); else { glDrawBuffer (GL_NONE); glReadBuffer (GL_NONE); }
    if (glCheckFramebufferStatus (GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE && glError.empty()) glError = "forest: a drawing target could not be made";
    return f;
}
void target (const Fbo& f) { glBindFramebuffer (GL_FRAMEBUFFER, f.id); glViewport (0, 0, f.w, f.h); }
GLuint emptyVAO = 0;
void fsq() { glBindVertexArray (emptyVAO); glDrawArrays (GL_TRIANGLES, 0, 3); }

// a mesh: interleaved floats [pos3 nrm3 uv2 ext4], drawn many times over with 3 vec4 for each
void meshAttribs()
{
    const int lay[4][3] = { { 0, 3, 0 }, { 1, 3, 12 }, { 2, 2, 24 }, { 3, 4, 32 } };
    for (auto& a : lay) { glEnableVertexAttribArray ((GLuint) a[0]); glVertexAttribPointer ((GLuint) a[0], a[1], GL_FLOAT, GL_FALSE, 48, (const void*) (intptr_t) a[2]); }
}
void instAttribs() { for (int i = 0; i < 3; ++i) { glEnableVertexAttribArray ((GLuint) (4 + i)); glVertexAttribPointer ((GLuint) (4 + i), 4, GL_FLOAT, GL_FALSE, 48, (const void*) (intptr_t) (i * 16)); glVertexAttribDivisor ((GLuint) (4 + i), 1); } }
void makeMesh (ShapeGL& m, const float* verts, size_t nv, const void* idx, size_t ni, bool wide)
{
    glGenVertexArrays (1, &m.vao); glBindVertexArray (m.vao);
    glGenBuffers (1, &m.vb); glBindBuffer (GL_ARRAY_BUFFER, m.vb); glBufferData (GL_ARRAY_BUFFER, (GLsizeiptr) (nv * 48), verts, GL_STATIC_DRAW); meshAttribs();
    glGenBuffers (1, &m.ib); glBindBuffer (GL_ELEMENT_ARRAY_BUFFER, m.ib); glBufferData (GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr) (ni * (wide ? 4 : 2)), idx, GL_STATIC_DRAW);
    glGenBuffers (1, &m.inst); glBindBuffer (GL_ARRAY_BUFFER, m.inst); instAttribs();
    glBindVertexArray (0); m.n = (int) ni; m.type = wide ? GL_UNSIGNED_INT : GL_UNSIGNED_SHORT; m.count = 0;
}
void setInst (ShapeGL& m, const float* a, size_t floats) { glBindBuffer (GL_ARRAY_BUFFER, m.inst); glBufferData (GL_ARRAY_BUFFER, (GLsizeiptr) (floats * 4), a, GL_DYNAMIC_DRAW); m.count = (int) (floats / 12); }
void drawMesh (const ShapeGL& m) { if (m.count <= 0 || m.vao == 0) return; glBindVertexArray (m.vao); glDrawElementsInstanced (GL_TRIANGLES, m.n, m.type, nullptr, m.count); }
void freeMesh (ShapeGL& m) { if (m.vao) glDeleteVertexArrays (1, &m.vao); for (GLuint* b : { &m.vb, &m.ib, &m.inst }) if (*b) glDeleteBuffers (1, b); m = {}; }
