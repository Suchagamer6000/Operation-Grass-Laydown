#include "gl.h"
#define X(T,N) PFNGL##T##PROC k_gl##N=nullptr;
GLFNS(X)
#undef X
bool loadGL(){ bool ok=true;
#define X(T,N) k_gl##N=(PFNGL##T##PROC)SDL_GL_GetProcAddress("gl" #N); if(!k_gl##N){SDL_Log("Missing OpenGL function gl%s",#N);ok=false;}
GLFNS(X)
#undef X
 return ok; }
