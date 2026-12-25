; ============================================================================
;  OPERATION GRASS LAYDOWN - hand written x86-64 SSE2 hot paths (NASM)
;  Assembles for Linux (elf64, System V ABI) and Windows (win64 ABI).
;  Every routine takes <= 4 integer/pointer args so one prologue can translate
;  Win64 registers into System V ones; bodies are then written once.
;  Reference C++ versions live in asm_ref.cpp; tests/tests.cpp compares both.
; ============================================================================
bits 64
default rel

%ifidn __OUTPUT_FORMAT__, win64
  %define WIN 1
%else
  %define WIN 0
%endif

%macro FN 1
global %1
%1:
%if WIN
    push rdi
    push rsi
    sub  rsp, 168
    movups [rsp+0],   xmm6
    movups [rsp+16],  xmm7
    movups [rsp+32],  xmm8
    movups [rsp+48],  xmm9
    movups [rsp+64],  xmm10
    movups [rsp+80],  xmm11
    movups [rsp+96],  xmm12
    movups [rsp+112], xmm13
    movups [rsp+128], xmm14
    movups [rsp+144], xmm15
    mov  rdi, rcx
    mov  rsi, rdx
    mov  rdx, r8
    mov  rcx, r9
%endif
%endmacro

%macro ENDFN 0
%if WIN
    movups xmm6,  [rsp+0]
    movups xmm7,  [rsp+16]
    movups xmm8,  [rsp+32]
    movups xmm9,  [rsp+48]
    movups xmm10, [rsp+64]
    movups xmm11, [rsp+80]
    movups xmm12, [rsp+96]
    movups xmm13, [rsp+112]
    movups xmm14, [rsp+128]
    movups xmm15, [rsp+144]
    add  rsp, 168
    pop  rsi
    pop  rdi
%endif
    ret
%endmacro

section .rodata align=16
absmask:  times 4 dd 0x7fffffff
f_big:    times 4 dd 1.0e30
f_32767:  times 4 dd 32767.0
f_ramp:   dd 0.0, 1.0, 2.0, 3.0
f_four:   times 4 dd 4.0

section .text

; void k_mat4_mul(float out[16], const float a[16], const float b[16])  out = a*b
FN k_mat4_mul
    movups xmm4, [rsi]
    movups xmm5, [rsi+16]
    movups xmm6, [rsi+32]
    movups xmm7, [rsi+48]
%assign i 0
%assign r 8
%rep 4
    movups xmm0, [rdx+i]
    movaps xmm1, xmm0
    movaps xmm2, xmm0
    movaps xmm3, xmm0
    shufps xmm0, xmm0, 0x00
    shufps xmm1, xmm1, 0x55
    shufps xmm2, xmm2, 0xAA
    shufps xmm3, xmm3, 0xFF
    mulps  xmm0, xmm4
    mulps  xmm1, xmm5
    mulps  xmm2, xmm6
    mulps  xmm3, xmm7
    addps  xmm0, xmm1
    addps  xmm2, xmm3
    addps  xmm0, xmm2
    movaps xmm %+ r, xmm0         ; hold columns so out may alias a or b
%assign i i+16
%assign r r+1
%endrep
    movups [rdi],    xmm8
    movups [rdi+16], xmm9
    movups [rdi+32], xmm10
    movups [rdi+48], xmm11
ENDFN

; void k_cull_boxes(const float* const soa[6], const float planes[24], uint8_t* vis, uint32 n)
;  soa = cx,cy,cz,ex,ey,ez ; n is rounded up to 4 ; vis[i] = 1 if box touches frustum
FN k_cull_boxes
    push rbx
    push rbp
    push r12
    push r13
    mov  r8,  [rdi]
    mov  r9,  [rdi+8]
    mov  r10, [rdi+16]
    mov  r11, [rdi+24]
    mov  r12, [rdi+32]
    mov  r13, [rdi+40]
    movaps xmm15, [absmask]
    mov  ecx, ecx
    xor  rax, rax
.boxes:
    cmp  rax, rcx
    jae  .done
    movups xmm0, [r8+rax*4]
    movups xmm1, [r9+rax*4]
    movups xmm2, [r10+rax*4]
    movups xmm3, [r11+rax*4]
    movups xmm4, [r12+rax*4]
    movups xmm5, [r13+rax*4]
    pcmpeqd xmm14, xmm14          ; all visible so far
    mov  rbx, rsi
    mov  ebp, 6
.plane:
    movups xmm6, [rbx]
    movaps xmm7, xmm6
    movaps xmm8, xmm6
    movaps xmm9, xmm6
    shufps xmm6, xmm6, 0x00
    shufps xmm7, xmm7, 0x55
    shufps xmm8, xmm8, 0xAA
    shufps xmm9, xmm9, 0xFF
    movaps xmm10, xmm6
    movaps xmm11, xmm7
    movaps xmm12, xmm8
    andps  xmm10, xmm15
    andps  xmm11, xmm15
    andps  xmm12, xmm15
    mulps  xmm6, xmm0
    mulps  xmm7, xmm1
    mulps  xmm8, xmm2
    mulps  xmm10, xmm3
    mulps  xmm11, xmm4
    mulps  xmm12, xmm5
    addps  xmm9, xmm6
    addps  xmm9, xmm7
    addps  xmm9, xmm8
    addps  xmm9, xmm10
    addps  xmm9, xmm11
    addps  xmm9, xmm12
    xorps  xmm13, xmm13
    cmpleps xmm13, xmm9           ; 0 <= dist
    andps  xmm14, xmm13
    add  rbx, 16
    dec  ebp
    jnz  .plane
    psrld  xmm14, 31
    packssdw xmm14, xmm14
    packuswb xmm14, xmm14
    movd [rdx+rax], xmm14
    add  rax, 4
    jmp  .boxes
.done:
    pop  r13
    pop  r12
    pop  rbp
    pop  rbx
ENDFN

; void k_occ_span(float* row, const float z_dz[2], uint32 n)
;   row[i] = max(row[i], z + dz*i)     (depth is 1/w, larger = nearer)
FN k_occ_span
    movss  xmm0, [rsi]
    movss  xmm1, [rsi+4]
    shufps xmm0, xmm0, 0
    shufps xmm1, xmm1, 0
    movaps xmm2, xmm1
    mulps  xmm2, [f_ramp]
    addps  xmm0, xmm2
    mulps  xmm1, [f_four]
    mov  ecx, edx
    shr  ecx, 2
    jz   .tail
.l: movups xmm3, [rdi]
    maxps  xmm3, xmm0
    movups [rdi], xmm3
    addps  xmm0, xmm1
    add  rdi, 16
    dec  ecx
    jnz  .l
.tail:
    and  edx, 3
    jz   .e
.t: movss  xmm3, [rdi]
    maxss  xmm3, xmm0
    movss  [rdi], xmm3
    shufps xmm0, xmm0, 0x39
    add  rdi, 4
    dec  edx
    jnz  .t
.e:
ENDFN

; uint32 k_occ_test(const float* row, uint32 n, const float* z)
;   1 if any row[i] < z (a pixel of the box is in front of the occluders)
FN k_occ_test
    movss  xmm0, [rdx]
    shufps xmm0, xmm0, 0
    xor  eax, eax
    mov  ecx, esi
    shr  ecx, 2
    jz   .tail
.l: movups xmm1, [rdi]
    cmpltps xmm1, xmm0
    movmskps r8d, xmm1
    test r8d, r8d
    jnz  .vis
    add  rdi, 16
    dec  ecx
    jnz  .l
.tail:
    and  esi, 3
    jz   .e
.t: movss xmm1, [rdi]
    comiss xmm0, xmm1
    ja   .vis
    add  rdi, 4
    dec  esi
    jnz  .t
    jmp  .e
.vis:
    mov  eax, 1
.e:
ENDFN

; void k_ray_boxes(const float (*blk)[4], const float ray[7], uint32 nblk, float* tout)
;   blk = groups of 6 vec4: minx[4] miny[4] minz[4] maxx[4] maxy[4] maxz[4]
;   ray = ox oy oz 1/dx 1/dy 1/dz tmax ; tout = entry distance or 1e30 on a miss
FN k_ray_boxes
    movss xmm8,  [rsi]
    movss xmm9,  [rsi+4]
    movss xmm10, [rsi+8]
    movss xmm11, [rsi+12]
    movss xmm12, [rsi+16]
    movss xmm13, [rsi+20]
    movss xmm14, [rsi+24]
    shufps xmm8, xmm8, 0
    shufps xmm9, xmm9, 0
    shufps xmm10, xmm10, 0
    shufps xmm11, xmm11, 0
    shufps xmm12, xmm12, 0
    shufps xmm13, xmm13, 0
    shufps xmm14, xmm14, 0
    mov  edx, edx
    test edx, edx
    jz   .e
.l: movups xmm0, [rdi]
    movups xmm1, [rdi+48]
    subps  xmm0, xmm8
    subps  xmm1, xmm8
    mulps  xmm0, xmm11
    mulps  xmm1, xmm11
    movaps xmm2, xmm0
    minps  xmm0, xmm1             ; near
    maxps  xmm2, xmm1             ; far
    movups xmm3, [rdi+16]
    movups xmm4, [rdi+64]
    subps  xmm3, xmm9
    subps  xmm4, xmm9
    mulps  xmm3, xmm12
    mulps  xmm4, xmm12
    movaps xmm5, xmm3
    minps  xmm3, xmm4
    maxps  xmm5, xmm4
    maxps  xmm0, xmm3
    minps  xmm2, xmm5
    movups xmm3, [rdi+32]
    movups xmm4, [rdi+80]
    subps  xmm3, xmm10
    subps  xmm4, xmm10
    mulps  xmm3, xmm13
    mulps  xmm4, xmm13
    movaps xmm5, xmm3
    minps  xmm3, xmm4
    maxps  xmm5, xmm4
    maxps  xmm0, xmm3
    minps  xmm2, xmm5
    xorps  xmm6, xmm6
    maxps  xmm0, xmm6             ; clamp start to the origin
    minps  xmm2, xmm14            ; clamp end to tmax
    movaps xmm7, xmm0
    cmpleps xmm7, xmm2            ; hit mask
    andps  xmm0, xmm7
    andnps xmm7, [f_big]
    orps   xmm0, xmm7
    movups [rcx], xmm0
    add  rdi, 96
    add  rcx, 16
    dec  edx
    jnz  .l
.e:
ENDFN

; void k_mix(float* stereo, const float* mono, uint32 frames, const float gain[2])
FN k_mix
    movsd  xmm4, [rcx]
    movlhps xmm4, xmm4            ; L R L R
    mov  eax, edx
    shr  eax, 2
    jz   .tail
.l: movups xmm0, [rsi]
    movaps xmm1, xmm0
    unpcklps xmm0, xmm0
    unpckhps xmm1, xmm1
    mulps  xmm0, xmm4
    mulps  xmm1, xmm4
    movups xmm2, [rdi]
    movups xmm3, [rdi+16]
    addps  xmm0, xmm2
    addps  xmm1, xmm3
    movups [rdi], xmm0
    movups [rdi+16], xmm1
    add  rsi, 16
    add  rdi, 32
    dec  eax
    jnz  .l
.tail:
    and  edx, 3
    jz   .e
.t: movss xmm0, [rsi]
    unpcklps xmm0, xmm0
    mulps  xmm0, xmm4
    movsd  xmm2, [rdi]
    addps  xmm0, xmm2
    movlps [rdi], xmm0
    add  rsi, 4
    add  rdi, 8
    dec  edx
    jnz  .t
.e:
ENDFN

; void k_to_s16(int16_t* dst, const float* src, uint32 n)   n multiple of 8
FN k_to_s16
    movaps xmm4, [f_32767]
    shr  edx, 3
    jz   .e
.l: movups xmm0, [rsi]
    movups xmm1, [rsi+16]
    mulps  xmm0, xmm4
    mulps  xmm1, xmm4
    minps  xmm0, xmm4             ; stop cvtps2dq overflowing to INT_MIN
    minps  xmm1, xmm4
    cvtps2dq xmm0, xmm0
    cvtps2dq xmm1, xmm1
    packssdw xmm0, xmm1
    movups [rdi], xmm0
    add  rsi, 32
    add  rdi, 16
    dec  edx
    jnz  .l
.e:
ENDFN

; void k_particles(float* pos4, float* vel4, uint32 n, const float p[4])
;   p = dt, drag factor. vel4.w holds each particle's gravity (m/s^2).
FN k_particles
    movss  xmm4, [rcx]            ; dt
    movss  xmm5, [rcx+4]          ; drag multiplier
    shufps xmm4, xmm4, 0
    shufps xmm5, xmm5, 0
    test edx, edx
    jz   .e
    xorps  xmm7, xmm7
.l: movups xmm0, [rsi]            ; vx vy vz g
    movaps xmm6, xmm0
    shufps xmm6, xmm6, 0xFF
    mulss  xmm6, xmm4             ; g*dt
    movaps xmm1, xmm0
    mulps  xmm1, xmm5
    xorps  xmm3, xmm3
    movss  xmm3, xmm6
    shufps xmm3, xmm3, 0x51       ; 0, g*dt, 0, 0
    subps  xmm1, xmm3
    movaps xmm2, xmm1
    mulps  xmm2, xmm4
    movups xmm6, [rdi]
    movaps xmm3, xmm6
    addps  xmm3, xmm2
    ; keep pos.w and vel.w untouched
    movaps xmm2, xmm3
    unpckhps xmm2, xmm6           ; z, pz, w', pw
    shufps xmm3, xmm2, 0xC4       ; x y z pw
    movups [rdi], xmm3
    movaps xmm2, xmm1
    unpckhps xmm2, xmm0
    shufps xmm1, xmm2, 0xC4
    movups [rsi], xmm1
    add  rdi, 16
    add  rsi, 16
    dec  edx
    jnz  .l
.e:
ENDFN

; uint32 k_hash(const void* p, uint32 n)   FNV-1a, guards every network packet
FN k_hash
    mov  eax, 0x811C9DC5
    test esi, esi
    jz   .e
.l: movzx ecx, byte [rdi]
    xor  eax, ecx
    imul eax, eax, 0x01000193
    inc  rdi
    dec  esi
    jnz  .l
.e:
ENDFN

; ---- baked human meshes and photographic textures, linked straight into the program
section .rodata align=16
global k_people
global k_people_size
k_people: incbin "people.bin"
k_people_end:
align 4
k_people_size: dd k_people_end - k_people

; photographed surfaces and scanned props (tools/photo)
global k_world, k_world_size, k_props, k_props_size
align 16
k_world: incbin "world.bin"
k_world_end:
align 16
k_props: incbin "props.bin"
k_props_end:
align 4
k_world_size: dd k_world_end-k_world
k_props_size: dd k_props_end-k_props

%if WIN == 0
section .note.GNU-stack noalloc noexec nowrite progbits
%endif
