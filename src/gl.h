#pragma once
// Tiny OpenGL 3.3 loader: only the entry points this game uses.
#include <SDL.h>
#include <SDL_opengl.h>
#define GLFNS(X) \
 X(CREATESHADER,CreateShader) \
 X(SHADERSOURCE,ShaderSource) \
 X(COMPILESHADER,CompileShader) \
 X(GETSHADERIV,GetShaderiv) \
 X(GETSHADERINFOLOG,GetShaderInfoLog) \
 X(CREATEPROGRAM,CreateProgram) \
 X(ATTACHSHADER,AttachShader) \
 X(LINKPROGRAM,LinkProgram) \
 X(GETPROGRAMIV,GetProgramiv) \
 X(GETPROGRAMINFOLOG,GetProgramInfoLog) \
 X(DELETESHADER,DeleteShader) \
 X(DELETEPROGRAM,DeleteProgram) \
 X(USEPROGRAM,UseProgram) \
 X(GETUNIFORMLOCATION,GetUniformLocation) \
 X(UNIFORM1I,Uniform1i) \
 X(UNIFORM1F,Uniform1f) \
 X(UNIFORM2F,Uniform2f) \
 X(UNIFORM3F,Uniform3f) \
 X(UNIFORM4F,Uniform4f) \
 X(UNIFORM3FV,Uniform3fv) \
 X(UNIFORM4FV,Uniform4fv) \
 X(UNIFORMMATRIX4FV,UniformMatrix4fv) \
 X(GENBUFFERS,GenBuffers) \
 X(BINDBUFFER,BindBuffer) \
 X(BUFFERDATA,BufferData) \
 X(BUFFERSUBDATA,BufferSubData) \
 X(DELETEBUFFERS,DeleteBuffers) \
 X(GENVERTEXARRAYS,GenVertexArrays) \
 X(BINDVERTEXARRAY,BindVertexArray) \
 X(DELETEVERTEXARRAYS,DeleteVertexArrays) \
 X(ENABLEVERTEXATTRIBARRAY,EnableVertexAttribArray) \
 X(DISABLEVERTEXATTRIBARRAY,DisableVertexAttribArray) \
 X(VERTEXATTRIBPOINTER,VertexAttribPointer) \
 X(VERTEXATTRIBIPOINTER,VertexAttribIPointer) \
 X(VERTEXATTRIBDIVISOR,VertexAttribDivisor) \
 X(DRAWELEMENTSINSTANCED,DrawElementsInstanced) \
 X(DRAWARRAYSINSTANCED,DrawArraysInstanced) \
 X(DRAWELEMENTSBASEVERTEX,DrawElementsBaseVertex) \
 X(MULTIDRAWELEMENTS,MultiDrawElements) \
 X(GENFRAMEBUFFERS,GenFramebuffers) \
 X(BINDFRAMEBUFFER,BindFramebuffer) \
 X(DELETEFRAMEBUFFERS,DeleteFramebuffers) \
 X(FRAMEBUFFERTEXTURE2D,FramebufferTexture2D) \
 X(FRAMEBUFFERTEXTURELAYER,FramebufferTextureLayer) \
 X(FRAMEBUFFERRENDERBUFFER,FramebufferRenderbuffer) \
 X(GENRENDERBUFFERS,GenRenderbuffers) \
 X(BINDRENDERBUFFER,BindRenderbuffer) \
 X(DELETERENDERBUFFERS,DeleteRenderbuffers) \
 X(RENDERBUFFERSTORAGEMULTISAMPLE,RenderbufferStorageMultisample) \
 X(BLITFRAMEBUFFER,BlitFramebuffer) \
 X(CHECKFRAMEBUFFERSTATUS,CheckFramebufferStatus) \
 X(TEXIMAGE3D,TexImage3D) \
 X(TEXSUBIMAGE3D,TexSubImage3D) \
 X(GENERATEMIPMAP,GenerateMipmap) \
 X(ACTIVETEXTURE,ActiveTexture) \
 X(DRAWBUFFERS,DrawBuffers) \
 X(BINDATTRIBLOCATION,BindAttribLocation)
#define X(T,N) extern PFNGL##T##PROC k_gl##N;
GLFNS(X)
#undef X
bool loadGL();
#define glCreateShader k_glCreateShader
#define glShaderSource k_glShaderSource
#define glCompileShader k_glCompileShader
#define glGetShaderiv k_glGetShaderiv
#define glGetShaderInfoLog k_glGetShaderInfoLog
#define glCreateProgram k_glCreateProgram
#define glAttachShader k_glAttachShader
#define glLinkProgram k_glLinkProgram
#define glGetProgramiv k_glGetProgramiv
#define glGetProgramInfoLog k_glGetProgramInfoLog
#define glDeleteShader k_glDeleteShader
#define glDeleteProgram k_glDeleteProgram
#define glUseProgram k_glUseProgram
#define glGetUniformLocation k_glGetUniformLocation
#define glUniform1i k_glUniform1i
#define glUniform1f k_glUniform1f
#define glUniform2f k_glUniform2f
#define glUniform3f k_glUniform3f
#define glUniform4f k_glUniform4f
#define glUniform3fv k_glUniform3fv
#define glUniform4fv k_glUniform4fv
#define glUniformMatrix4fv k_glUniformMatrix4fv
#define glGenBuffers k_glGenBuffers
#define glBindBuffer k_glBindBuffer
#define glBufferData k_glBufferData
#define glBufferSubData k_glBufferSubData
#define glDeleteBuffers k_glDeleteBuffers
#define glGenVertexArrays k_glGenVertexArrays
#define glBindVertexArray k_glBindVertexArray
#define glDeleteVertexArrays k_glDeleteVertexArrays
#define glEnableVertexAttribArray k_glEnableVertexAttribArray
#define glDisableVertexAttribArray k_glDisableVertexAttribArray
#define glVertexAttribPointer k_glVertexAttribPointer
#define glVertexAttribIPointer k_glVertexAttribIPointer
#define glVertexAttribDivisor k_glVertexAttribDivisor
#define glDrawElementsInstanced k_glDrawElementsInstanced
#define glDrawArraysInstanced k_glDrawArraysInstanced
#define glDrawElementsBaseVertex k_glDrawElementsBaseVertex
#define glMultiDrawElements k_glMultiDrawElements
#define glGenFramebuffers k_glGenFramebuffers
#define glBindFramebuffer k_glBindFramebuffer
#define glDeleteFramebuffers k_glDeleteFramebuffers
#define glFramebufferTexture2D k_glFramebufferTexture2D
#define glFramebufferTextureLayer k_glFramebufferTextureLayer
#define glFramebufferRenderbuffer k_glFramebufferRenderbuffer
#define glGenRenderbuffers k_glGenRenderbuffers
#define glBindRenderbuffer k_glBindRenderbuffer
#define glDeleteRenderbuffers k_glDeleteRenderbuffers
#define glRenderbufferStorageMultisample k_glRenderbufferStorageMultisample
#define glBlitFramebuffer k_glBlitFramebuffer
#define glCheckFramebufferStatus k_glCheckFramebufferStatus
#define glTexImage3D k_glTexImage3D
#define glTexSubImage3D k_glTexSubImage3D
#define glGenerateMipmap k_glGenerateMipmap
#define glActiveTexture k_glActiveTexture
#define glDrawBuffers k_glDrawBuffers
#define glBindAttribLocation k_glBindAttribLocation
