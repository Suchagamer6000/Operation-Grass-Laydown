// The Windows heap keeps what it is given back. Big blocks therefore bypass it: freeing one returns it to the system at once.
// Sixteen bytes in front of every block say which kind it is.
#ifdef _WIN32
#include <windows.h>
#include <new>
#include <cstdlib>
#include <cstdint>
static void* take(size_t n){ const size_t H=16; if(n>=65536){ char*p=(char*)VirtualAlloc(nullptr,n+H,MEM_COMMIT|MEM_RESERVE,PAGE_READWRITE); if(!p)return nullptr; *(uint64_t*)p=0x4749424B434F4C42ull; return p+H; } char*p=(char*)malloc(n+H); if(!p)return nullptr; *(uint64_t*)p=0; return p+H; }
static void give(void*q){ if(!q)return; char*p=(char*)q-16; if(*(uint64_t*)p==0x4749424B434F4C42ull)VirtualFree(p,0,MEM_RELEASE); else free(p); }
void* operator new(size_t n){ if(void*p=take(n))return p; throw std::bad_alloc(); }
void* operator new[](size_t n){ if(void*p=take(n))return p; throw std::bad_alloc(); }
void* operator new(size_t n,const std::nothrow_t&)noexcept{ return take(n); }
void* operator new[](size_t n,const std::nothrow_t&)noexcept{ return take(n); }
void operator delete(void*p)noexcept{give(p);} void operator delete[](void*p)noexcept{give(p);} void operator delete(void*p,size_t)noexcept{give(p);} void operator delete[](void*p,size_t)noexcept{give(p);}
#endif
