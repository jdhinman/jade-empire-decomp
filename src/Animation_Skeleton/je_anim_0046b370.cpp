// Function: je_anim_0046b370
// Address:  0x0046b370 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:32:44.062Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_0046b370
/*
 * Notes:
 * Animation_Skeleton.cpp __thiscall destructor/cleanup method (VA 0x0046B370, 41 bytes, ret) that releases a heap-allocated array of 204-byte (0xCC) animation skeleton elements stored at offset +0x00 of the owning object (this->m_pElems). When m_pElems is non-null, MSVC 2003 emits an inline null check followed by a call to CRT __ehvec_dtor (je_crt_006b2816, __stdcall) using the hidden element count stored at [m_pElems - 0x4], element size 0xCC, and the non-virtual element destructor pointer, then frees the raw base allocation [m_pElems - 0x4] via __cdecl operator delete[] (je_crt_006b2306) without zeroing m_pElems. Edge cases: safely returns immediately when m_pElems is NULL; assumes m_pElems was allocated with C++ array new[] (4-byte element-count cookie preceding the array pointer).
 */

#include "je_common.h"

struct AnimElem {
    uint8_t data[0xCC];
    ~AnimElem();
};

struct AnimOwner {
    AnimElem* m_pElems;
    void sub_0046b370();
};

void AnimOwner::sub_0046b370() {
    delete[] m_pElems;
}
