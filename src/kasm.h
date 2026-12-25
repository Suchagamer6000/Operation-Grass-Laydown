#pragma once
#include <cstdint>
// Hot paths. x86-64 builds link kestrel.asm; other CPUs (ARM) use asm_ref.cpp.
#define KFUNCS(P) \
 void P##mat4_mul(float* out,const float* a,const float* b); \
 void P##cull_boxes(const float* const* soa,const float* planes,uint8_t* vis,uint32_t n); \
 void P##occ_span(float* row,const float* z_dz,uint32_t n); \
 uint32_t P##occ_test(const float* row,uint32_t n,const float* z); \
 void P##ray_boxes(const float* blk,const float* ray,uint32_t nblk,float* tout); \
 void P##mix(float* stereo,const float* mono,uint32_t frames,const float* gain); \
 void P##to_s16(int16_t* dst,const float* src,uint32_t n); \
 void P##particles(float* pos4,float* vel4,uint32_t n,const float* p); \
 uint32_t P##hash(const void* p,uint32_t n);
extern "C" {
KFUNCS(ref_)
#ifdef KESTREL_ASM
KFUNCS(k_)
#endif
}
#ifndef KESTREL_ASM
#define k_mat4_mul ref_mat4_mul
#define k_cull_boxes ref_cull_boxes
#define k_occ_span ref_occ_span
#define k_occ_test ref_occ_test
#define k_ray_boxes ref_ray_boxes
#define k_mix ref_mix
#define k_to_s16 ref_to_s16
#define k_particles ref_particles
#define k_hash ref_hash
#endif
