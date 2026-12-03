// Function: je_audio_006776e0
// Address:  0x006776e0 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T14:50:01.791Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_006776e0
/*
 * Notes:
 * Audio_Vorbis_Sound 95B frameless __thiscall Destroy (void* Destroy(unsigned)): re-inits object via explicit base dtor (mov [esi],Base-vtable, no null check), unregisters from global Mgr1 (mov ecx,g_mgr1 + push this), if global Eng present and active flag at +0x260 then virtual Stop(0) via slot 0x10 (mov eax,[esi] + push 0 + call [eax+0x10]), if buf ptr at +8 set with non-zero flag then clears flag and nulls ptr, if stack flags&1 calls operator delete (extern OpDelete for bare push+call without MSVC delete null-check), returns this. MSVC2003 /O2 inlines trivial base dtor to single vtable store. Base has 4 dummy virtuals + Stop so Stop lands at index 4. Frameless push esi, ret 0x4. Used for Vorbis sound voice management.
 */

#include "je_common.h"
struct BufHead { int flag; };
struct Mgr1 { void Unreg(void* p); };
struct Eng { unsigned char pad[0x260]; int active; };
extern Mgr1* g_mgr1;
extern Eng* g_eng2;
extern "C" void __cdecl OpDelete(void* p);
struct AudioBase {
    virtual void U0();
    virtual void U1();
    virtual void U2();
    virtual void U3();
    virtual void Stop(int x);
    ~AudioBase() {}
};
struct AudioSound : public AudioBase {
    int m_f4;
    BufHead* m_pBuf;
    void* Destroy(unsigned int flags);
};
void* AudioSound::Destroy(unsigned int flags) {
    this->AudioBase::~AudioBase();
    g_mgr1->Unreg(this);
    if (g_eng2 && g_eng2->active) Stop(0);
    if (m_pBuf && m_pBuf->flag) {
        m_pBuf->flag = 0;
        m_pBuf = 0;
    }
    if (flags & 1) OpDelete(this);
    return this;
}
