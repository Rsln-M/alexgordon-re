#include "alexgordon/quad_renderer.hpp"
#include <GLES2/gl2.h>
#include <cmath>
#include <cstddef>
#include <limits>
#include <map>
#include <stdexcept>
#include <type_traits>

namespace ag {
namespace {
void check_gl(const char* action) {
    const auto error=glGetError();
    if (error!=GL_NO_ERROR) throw std::runtime_error(std::string(action)+": GLES error "+std::to_string(error));
}
GLuint compile(GLenum type,const char* source) {
    const GLuint shader=glCreateShader(type);
    glShaderSource(shader,1,&source,nullptr);glCompileShader(shader);
    GLint okay=0;glGetShaderiv(shader,GL_COMPILE_STATUS,&okay);
    if (!okay) {
        char message[4096]{};glGetShaderInfoLog(shader,sizeof(message),nullptr,message);glDeleteShader(shader);
        throw std::runtime_error(std::string("Quad shader: ")+message);
    }
    return shader;
}
}
struct QuadRenderer::Impl {
    GLuint program=0,buffer=0;
    GLint maximum_texture=0;
    struct Texture { std::shared_ptr<const Image> image; GLuint id=0; };
    std::map<const Image*,Texture> textures;
    ~Impl() {
        clear();if (buffer) glDeleteBuffers(1,&buffer);if (program) glDeleteProgram(program);
    }
    void clear() {
        for (const auto& pair:textures) glDeleteTextures(1,&pair.second.id);
        textures.clear();
    }
    GLuint texture(const std::shared_ptr<const Image>& image) {
        if (!image) throw std::runtime_error("DrawQuad image is missing");
        const auto found=textures.find(image.get());
        if (found!=textures.end()) return found->second.id;
        if (image->width<=0 || image->height<=0 || image->width>maximum_texture || image->height>maximum_texture)
            throw std::runtime_error("DrawQuad image dimensions are invalid or exceed GL_MAX_TEXTURE_SIZE");
        const auto width=static_cast<std::size_t>(image->width),height=static_cast<std::size_t>(image->height);
        if (width>std::numeric_limits<std::size_t>::max()/4/height || image->rgba.size()!=width*height*4)
            throw std::runtime_error("DrawQuad RGBA byte count does not match dimensions");
        GLuint id=0;glGenTextures(1,&id);glBindTexture(GL_TEXTURE_2D,id);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);
        glPixelStorei(GL_UNPACK_ALIGNMENT,1);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,image->width,image->height,0,GL_RGBA,GL_UNSIGNED_BYTE,image->rgba.data());
        try {check_gl("Quad texture upload");textures.emplace(image.get(),Texture{image,id});}
        catch (...) {glDeleteTextures(1,&id);throw;}
        return id;
    }
};
QuadRenderer::QuadRenderer():impl_(std::make_unique<Impl>()) {}
QuadRenderer::~QuadRenderer()=default;
void QuadRenderer::clear_textures() { impl_->clear(); }
void QuadRenderer::abandon_context() noexcept {
    impl_->program=0;impl_->buffer=0;impl_->maximum_texture=0;
    impl_->textures.clear();
}
void QuadRenderer::init() {
    if (impl_->program) throw std::runtime_error("QuadRenderer already initialized");
    static_assert(std::is_standard_layout<QuadVertex>::value,"QuadVertex must have standard layout");
    const GLuint vertex=compile(GL_VERTEX_SHADER,
        "attribute vec2 position; attribute vec2 uv; attribute vec4 color;"
        "varying mediump vec2 texcoord; varying lowp vec4 tint;"
        "void main(){gl_Position=vec4(position.x/400.0-1.0,1.0-position.y/300.0,0.0,1.0);"
        "texcoord=uv;tint=color;}");
    GLuint fragment=0;
    try {fragment=compile(GL_FRAGMENT_SHADER,
        "precision mediump float;varying mediump vec2 texcoord;varying lowp vec4 tint;uniform sampler2D image;"
        "uniform float repeat_uv;"
        "void main(){gl_FragColor=texture2D(image,mix(texcoord,fract(texcoord),repeat_uv))*tint;}");}
    catch (...) {glDeleteShader(vertex);throw;}
    const GLuint program=glCreateProgram();glAttachShader(program,vertex);glAttachShader(program,fragment);
    glBindAttribLocation(program,0,"position");glBindAttribLocation(program,1,"uv");glBindAttribLocation(program,2,"color");
    glLinkProgram(program);glDeleteShader(vertex);glDeleteShader(fragment);
    GLint okay=0;glGetProgramiv(program,GL_LINK_STATUS,&okay);
    if (!okay) {
        char message[4096]{};glGetProgramInfoLog(program,sizeof(message),nullptr,message);glDeleteProgram(program);
        throw std::runtime_error(std::string("Quad program: ")+message);
    }
    impl_->program=program;glGenBuffers(1,&impl_->buffer);glGetIntegerv(GL_MAX_TEXTURE_SIZE,&impl_->maximum_texture);
    check_gl("Quad renderer initialization");
}
void QuadRenderer::draw(const std::vector<DrawQuad>& quads,const Viewport& vp,int width,int height) {
    if (!impl_->program) throw std::runtime_error("QuadRenderer requires init");
    if (width<=0 || height<=0 || vp.x<0 || vp.y<0 || vp.width<=0 || vp.height<=0 ||
        vp.width>width || vp.height>height || vp.x>width-vp.width || vp.y>height-vp.height)
        throw std::runtime_error("Invalid quad drawable/viewport");
    glDisable(GL_SCISSOR_TEST);glDisable(GL_DEPTH_TEST);glDisable(GL_CULL_FACE);glDisable(GL_DITHER);
    glColorMask(GL_TRUE,GL_TRUE,GL_TRUE,GL_TRUE);
    glViewport(0,0,width,height);glClearColor(0,0,0,1);glClear(GL_COLOR_BUFFER_BIT);
    glViewport(vp.x,height-vp.y-vp.height,vp.width,vp.height);
    glEnable(GL_BLEND);glBlendEquation(GL_FUNC_ADD);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glUseProgram(impl_->program);glActiveTexture(GL_TEXTURE0);glUniform1i(glGetUniformLocation(impl_->program,"image"),0);
    glBindBuffer(GL_ARRAY_BUFFER,impl_->buffer);
    for (GLuint i=0;i<3;++i) glEnableVertexAttribArray(i);
    glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,sizeof(QuadVertex),reinterpret_cast<const void*>(offsetof(QuadVertex,x)));
    glVertexAttribPointer(1,2,GL_FLOAT,GL_FALSE,sizeof(QuadVertex),reinterpret_cast<const void*>(offsetof(QuadVertex,u)));
    glVertexAttribPointer(2,4,GL_UNSIGNED_BYTE,GL_TRUE,sizeof(QuadVertex),reinterpret_cast<const void*>(offsetof(QuadVertex,color)));
    for (const auto& quad:quads) {
        for (const auto& v:quad.vertices)
            if (!std::isfinite(v.x) || !std::isfinite(v.y) || !std::isfinite(v.u) || !std::isfinite(v.v))
                throw std::runtime_error("DrawQuad requires finite vertices/UVs");
        glBindTexture(GL_TEXTURE_2D,impl_->texture(quad.image));
        glBlendFunc(GL_SRC_ALPHA,quad.additive?GL_ONE:GL_ONE_MINUS_SRC_ALPHA);
        glUniform1f(glGetUniformLocation(impl_->program,"repeat_uv"),quad.repeat?1.0f:0.0f);
        glBufferData(GL_ARRAY_BUFFER,sizeof(quad.vertices),quad.vertices.data(),GL_STREAM_DRAW);
        glDrawArrays(GL_TRIANGLE_FAN,0,4);
    }
    check_gl("Quad draw");
}
} // namespace ag
