#include "alexgordon/quad_renderer.hpp"
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <iostream>
#include <stdexcept>

namespace {
void check(bool value,const char* message) {if(!value)throw std::runtime_error(message);}
struct Context {
    EGLDisplay display=EGL_NO_DISPLAY;EGLSurface surface=EGL_NO_SURFACE;
    EGLContext context=EGL_NO_CONTEXT;EGLConfig config{};
    ~Context() {
        if(display!=EGL_NO_DISPLAY) {
            eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
            if(context!=EGL_NO_CONTEXT)eglDestroyContext(display,context);
            if(surface!=EGL_NO_SURFACE)eglDestroySurface(display,surface);
            eglTerminate(display);
        }
    }
    bool init() {
        display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
        if(display==EGL_NO_DISPLAY||!eglInitialize(display,nullptr,nullptr))return false;
        check(eglBindAPI(EGL_OPENGL_ES_API),"EGL GLES binding failed");
        const EGLint attributes[]{EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RENDERABLE_TYPE,EGL_OPENGL_ES2_BIT,
            EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_NONE};
        EGLint count=0;
        check(eglChooseConfig(display,attributes,&config,1,&count)&&count,"EGL pbuffer config missing");
        const EGLint size[]{EGL_WIDTH,800,EGL_HEIGHT,600,EGL_NONE};
        surface=eglCreatePbufferSurface(display,config,size);
        check(surface!=EGL_NO_SURFACE,"EGL pbuffer creation failed");
        create();return true;
    }
    void create() {
        const EGLint version[]{EGL_CONTEXT_CLIENT_VERSION,2,EGL_NONE};
        context=eglCreateContext(display,config,EGL_NO_CONTEXT,version);
        check(context!=EGL_NO_CONTEXT,"EGL GLES context creation failed");
        check(eglMakeCurrent(display,surface,surface,context),"EGL make-current failed");
    }
    void destroy() {
        check(eglMakeCurrent(display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT),"EGL unbind failed");
        check(eglDestroyContext(display,context),"EGL context destruction failed");context=EGL_NO_CONTEXT;
    }
};
ag::DrawQuad quad(const std::shared_ptr<const ag::Image>& image,float x,float y,float w,float h) {
    ag::DrawQuad q;q.image=image;
    q.vertices={ag::QuadVertex{x,y,0,0},ag::QuadVertex{x+w,y,1,0},
                ag::QuadVertex{x+w,y+h,1,1},ag::QuadVertex{x,y+h,0,1}};
    return q;
}
}
int main() {try {
    Context context;if(!context.init()){std::cout<<"SKIP: surfaceless EGL unavailable\n";return 77;}
    std::cout<<"GLES="<<glGetString(GL_VERSION)<<" renderer="<<glGetString(GL_RENDERER)<<'\n';
    auto image=std::make_shared<ag::Image>();image->width=2;image->height=1;
    image->rgba={255,64,0,255,0,128,255,128};
    auto white=std::make_shared<ag::Image>();white->width=white->height=1;white->rgba={255,255,255,255};
    auto tinted=quad(white,300,200,200,200);
    for(auto& v:tinted.vertices)v.color={80,160,240,128};
    auto repeating=quad(image,500,300,250,250);repeating.repeat=true;repeating.additive=true;
    repeating.vertices[0].u=repeating.vertices[3].u=-1;
    repeating.vertices[1].u=repeating.vertices[2].u=3;
    const std::vector<ag::DrawQuad> quads{quad(image,40,40,400,300),tinted,repeating};
    ag::QuadRenderer renderer;renderer.init();
    auto pixels=[&] {
        renderer.draw(quads,ag::Viewport::fit(800,600),800,600);
        std::vector<unsigned char> result(800*600*4);glFinish();
        glReadPixels(0,0,800,600,GL_RGBA,GL_UNSIGNED_BYTE,result.data());
        check(glGetError()==GL_NO_ERROR,"GLES readback error");return result;
    };
    const auto baseline=pixels();
    const auto sample=(std::size_t(600-1-100)*800+100)*4;
    check(baseline[sample]==255&&baseline[sample+1]==64,"baseline must contain rendered texture");
    for(unsigned cycle=0;cycle<3;++cycle) {
        context.destroy();
        if(cycle==0)renderer.abandon_context(); // Also works with no current context.
        context.create();
        GLuint texture=0,buffer=0;glGenTextures(1,&texture);glBindTexture(GL_TEXTURE_2D,texture);
        glGenBuffers(1,&buffer);glBindBuffer(GL_ARRAY_BUFFER,buffer);
        const auto program=glCreateProgram();
        // Names may be recycled in the new context. Never delete the lost names.
        renderer.abandon_context();renderer.abandon_context();
        check(glIsTexture(texture)&&glIsBuffer(buffer)&&glIsProgram(program),"abandon deleted replacement-context resources");
        glDeleteTextures(1,&texture);glDeleteBuffers(1,&buffer);glDeleteProgram(program);
        renderer.init();
        check(pixels()==baseline,"framebuffer differs after graphics recovery");
        check(pixels()==baseline,"cached textures differ after graphics recovery");
    }
    std::cout<<"graphics recovery PASS: 3 destroyed/recreated contexts, identical RGBA frames\n";return 0;
} catch(const std::exception& e){std::cerr<<e.what()<<'\n';return 1;}}
