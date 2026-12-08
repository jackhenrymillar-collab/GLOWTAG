#include "VisualiserRender.h"
#include <juce_opengl/juce_opengl.h>

// Forest in the visualiser: hands the settings and the music to the forest scene (Source/UI/Forest), which draws
// itself into a texture, and puts that on the screen in the picture shape that was chosen.
using namespace juce::gl;

namespace Vis
{
static_assert (F::f_sharp - F::f_gill + 1 == Forest::K::count, "the forest's faders sit together, in the forest's own order");

static const char* const forestOutShader = R"GLSL(#version 330 core
in vec2 uv;out vec4 o;uniform sampler2D tex;uniform float gain;
void main(){o=vec4(texture(tex,uv).rgb*gain,1.);})GLSL";

float forestShapeAspect (int shape)
{
    return shape == 1 ? 16.0f / 9.0f : shape == 2 ? 21.0f / 9.0f : shape == 3 ? 32.0f / 9.0f : 0.0f;
}

void Renderer::drawForest (const Settings& S, float dt, const Out& o, Readout& readout)
{
    if (forestScene == nullptr && ! forestFailed)
    {
        juce::String error;
        forestScene = std::make_unique<Forest::Scene>();
        const bool made = forestScene->create (error) && forestOut.build (forestOutShader, error);
        if (! made)
        {
            forestFailed = true; forestScene->destroy(); forestScene.reset();
            const juce::SpinLock::ScopedLockType sl (readout.lock);
            readout.error = error;
        }
    }
    glBindFramebuffer (GL_FRAMEBUFFER, o.framebuffer);
    glViewport (o.x, o.y, o.w, o.h);
    if (forestScene == nullptr)
    {
        glEnable (GL_SCISSOR_TEST); glScissor (o.x, o.y, o.w, o.h); glClearColor (0.0f, 0.0f, 0.0f, 1.0f); glClear (GL_COLOR_BUFFER_BIT); glDisable (GL_SCISSOR_TEST);
        return;
    }

    // The picture's shape: the window's own, or one that was picked, fitted inside the window with black round it
    int x = o.x, y = o.y, w = o.w, h = o.h;
    const float want = forestShapeAspect (S.w[C::fshape]);
    if (want > 0.0f)
    {
        if ((float) o.w / (float) o.h > want) { w = juce::jmax (8, juce::roundToInt ((float) o.h * want)); x = o.x + (o.w - w) / 2; }
        else                                  { h = juce::jmax (8, juce::roundToInt ((float) o.w / want)); y = o.y + (o.h - h) / 2; }
    }

    Forest::Params p;
    for (int i = 0; i < Forest::K::count; ++i) p.v[i] = S.v[(size_t) (F::f_gill + i)];
    p.look = S.w[C::flook]; p.form = S.w[C::fform]; p.cap = S.w[C::fcap]; p.tree = S.w[C::ftree];
    p.water = S.w[C::fwater]; p.place = S.w[C::fplace]; p.placeGeometry = S.w[C::fpgeo] == 0; p.leafShadows = S.w[C::fleafsh] == 0; p.quality = S.w[C::fqual];
    for (int i = 0; i < 5; ++i) p.pulse[i] = S.w[(size_t) (C::fpulse1 + i)];
    for (int i = 0; i < 4; ++i) p.glowWith[i] = S.w[(size_t) (C::fwith1 + i)];
    p.lo = juce::jlimit (0.0f, 1.0f, band[0]); p.mid = juce::jlimit (0.0f, 1.0f, band[1]); p.hi = juce::jlimit (0.0f, 1.0f, band[2]);
    p.hit = forestHit; forestHit = 0.0f;
    if (forestStart >= 0.0f) { p.startAt = forestStart; }
    if (forestCamOn) { p.testCamera = true; for (int i = 0; i < 6; ++i) p.camera[i] = forestCam[i]; }

    const GLuint picture = forestScene->frame (p, dt, w, h);

    // back to the visualiser's own way of drawing, and the picture onto the screen
    glBindFramebuffer (GL_FRAMEBUFFER, o.framebuffer);
    glBindVertexArray (vao);
    glDisable (GL_BLEND); glDisable (GL_DEPTH_TEST); glDisable (GL_SCISSOR_TEST); glDisable (GL_CULL_FACE);
    glDepthMask (GL_TRUE); glColorMask (GL_TRUE, GL_TRUE, GL_TRUE, GL_TRUE);
    if (w != o.w || h != o.h)
    {
        glEnable (GL_SCISSOR_TEST); glScissor (o.x, o.y, o.w, o.h); glClearColor (0.0f, 0.0f, 0.0f, 1.0f); glClear (GL_COLOR_BUFFER_BIT); glDisable (GL_SCISSOR_TEST);
    }
    glViewport (x, y, w, h);
    glUseProgram (forestOut.id);
    glActiveTexture (GL_TEXTURE0); glBindTexture (GL_TEXTURE_2D, picture); glUniform1i (forestOut.u ("tex"), 0);
    glUniform1f (forestOut.u ("gain"), o.gain);
    glDrawArrays (GL_TRIANGLES, 0, 3);
}
}
