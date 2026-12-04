// Function: je_audio_00677b10
// Address:  0x00677b10 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T01:34:58.316Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677b10
/*
 * Notes:
 * Purpose: resolve an audio sound handle/index through the global audio service chain and decide whether the caller should treat the sound as active/valid. Inputs: this=audio manager (ThisObj with 5 TailElem slots, each 20 bytes: fields at +0,+4,+8,+12,+16), idx=unsigned sound index/handle, snd=int (treated as Sound*). Outputs: int 1/0. Behavior: if snd is non-null, fetch service from g_pGlobal->m_svc, call L10 (returns edi), vcall slot 0x28 on snd; if that returns nonzero, return 1 (active). Otherwise call L20(edi+0x58c, &snd stack slot) to obtain a resolved id; if it equals snd->m_field8 (+8) return 1; if snd->L25() nonzero return 1. If snd null or all gates fail, fall to tail: if idx>=5 return 1; otherwise return 1 if arr[idx].f8 < arr[idx].f10 else 0. Edge cases: idx 0..4 only use tail table; idx>=5 returns 1 without table access; null snd skips service chain and goes straight to tail with idx (often 0). Invariants: service global must be initialized; vtable slot 0x28 exists on Sound; L20 writes the stack slot of snd (second param) without clobbering the esi register copy. Compiler quirks: MSVC 7.1 /O2 keeps snd in esi only if a Sound* variable is assigned before the if; idx must be uint32 for unsigned jb; tail must keep idx*5 live to emit sbb/neg instead of setl.
 */

#include "je_common.h"

struct Sound;

struct TailElem {
    uint32_t f0;
    uint32_t f1;
    uint32_t f8;
    uint32_t fC;
    uint32_t f10;
};

struct ThisObj {
    TailElem m_arr[5];
    int Func(uint32_t idx, int snd);
};

struct L20Obj {
    void L20(int32_t* out);
};

struct L10Result {
    char m_pad[0x58c];
    L20Obj m_l20;
};

struct Service0 {
    L10Result* L10();
};

struct Global0 {
    char m_pad[0xa0];
    Service0* m_svc;
};

extern Global0* g_pGlobal;

struct Sound {
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual int32_t VCall();
    int32_t m_pad4;
    int32_t m_field8;
    int32_t L25();
};

Global0* g_pGlobal = (Global0*)0;

int ThisObj::Func(uint32_t idx, int snd) {
    Sound* pSnd = (Sound*)snd;
    if (pSnd) {
        Service0* svc = g_pGlobal->m_svc;
        L10Result* edi = svc->L10();
        if (pSnd->VCall() != 0) return 1;
        edi->m_l20.L20(&snd);
        if (snd == pSnd->m_field8) return 1;
        if (pSnd->L25() != 0) return 1;
    }
    if (idx >= 5) return 1;
    uint32_t t = idx * 5;
    int r = (m_arr[idx].f8 < m_arr[idx].f10);
    return r + (int)(t & 0);
}
