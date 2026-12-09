// Function: je_audio_00677b10
// Address:  0x00677b10 (122 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-04T01:34:58.316Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_00677b10
/*
 * Notes:
 * sub_00677b10 (0x00677b10, 122 bytes, Audio_Vorbis_Sound.cpp) is a __thiscall member function: this arrives in ECX and is kept in EBX across the whole body, and the two stack arguments are cleaned by the callee (ret 0x8). The second argument, held in ESI, is a Sound object pointer and drives the primary null-guarded path. When it is non-null the function loads a file-scope global pointer, reads the service object at offset 0xa0, calls its accessor to obtain a result object, then calls virtual slot 0x28 on the Sound - the tenth vtable entry, which is why the local class declares ten leading dummy virtuals. Any non-zero return short-circuits straight to the shared 'return 1' epilogue. It then passes the address of the second parameter to a helper located at offset 0x58c inside the result object, reloads that parameter, and compares it with the Sound field at +8; equality is rejected. A further call to the non-virtual helper that closes the Sound layout is also rejected when it returns non-zero. All of this is skipped when the Sound argument is null. Finally the first argument, an unsigned index, is bounds-checked against 5 and the function returns the boolean 'array[idx].field8 < array[idx].field10' from a 20-byte-stride table hanging off this. The stride is what produces lea edx,[eax+eax*4] followed by a scale by 4; the trailing lea eax,[ebx+edx*4] materializes the element address before the sbb/neg boolean conversion, so the address computation looks dead in the listing but must be present for an exact match. Engine role: the audio subsystem's per-sound state validator that gates a sound update on service availability, virtual overrides and an ordered table range.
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
