// Function: je_render_0059cd10
// Address:  0x0059cd10 (36 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T01:19:37.401Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0059cd10
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp. sub_0059cd10 initialises a 3x3 float basis matrix (36 bytes = nine consecutive dwords at this+0x00..+0x20) to the identity: m11=m22=m33=1.0f, all other six elements 0.0f. Signature is __fastcall with the matrix pointer in ECX, so the prologue copies ecx into eax (mov eax,ecx) and eax becomes the store base for all nine dword writes. ecx is reused as the scratch zero register (xor ecx,ecx) because all six off-diagonal stores share the same immediate 0. edx holds the single 1.0f immediate (mov edx,0x3f800000) reused by the three diagonal writes. The store order (offsets 4, 8, 0, 0xc, 0x10, 0x14, 0x18, 0x1c, 0x20) reflects source-level statement order, and the two leading zero stores at +0x4/+0x8 precede the diagonal load because each assignment lives in its own nested scope, so the constant stays unhoisted. Frame is frameless: no push ebp, no sub esp, single ret.
 */

struct CMatrix4 { float m11, m12, m13, m21, m22, m23, m31, m32, m33; };

CMatrix4* __fastcall sub_0059cd10(CMatrix4* p) {
    {
        float* q = (float*)p;
        {
            float* t = q + 1;
            *t = 0.0f;
        }
        {
            float* t = q + 2;
            *t = 0.0f;
        }
        {
            float* t = q;
            *t = 1.0f;
        }
        {
            float* t = q + 3;
            *t = 0.0f;
        }
        {
            float* t = q + 4;
            *t = 1.0f;
        }
        {
            float* t = q + 5;
            *t = 0.0f;
        }
        {
            float* t = q + 6;
            *t = 0.0f;
        }
        {
            float* t = q + 7;
            *t = 0.0f;
        }
        {
            float* t = q + 8;
            *t = 1.0f;
        }
    }
    return p;
}
