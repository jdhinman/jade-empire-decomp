// Function: je_crt_00503c30
// Address:  0x00503c30 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:37.607Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00503c30
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall destructor (VA 0x00503C30, 148 bytes, 0 stack args, plain ret) for an object containing four unwind-tracked subobjects. On entry it installs a standard MSVC /EHsc frame with initial EH state 3 and saves `this` to `[esp+0x8]`. The destructor body invokes two internal cleanup methods on `this` (`je_crt_00503730` and `je_crt_005032b0`), shuts down the audio subobject at `+0x64` by calling `je_audio_00676460(this + 0x64, 1)`, and decrements a global active-instance counter (`sub dword ptr [addr], 1`). Member destruction then executes in reverse declaration order: `+0x64` (`je_audio_006766e0`, EH state 3->2), `+0x58` (`je_render_005a1a50`, EH state 2->1), `+0x44` (`je_render_005a1a50`, EH state 1->0), and finally an inlined buffer-owner destructor at `+0x08` (EH state 0->-1) that guards against null before passing `[this+0x08]` to CRT `operator delete` (`je_crt_006b2306`). Modders extending this type should preserve the `+0x08`, `+0x44`, `+0x58`, and `+0x64` member offsets and ensure the `+0x08` pointer is heap-allocated with matching CRT `new[]` or null when uninitialized.
 */

#include "je_common.h"

extern int32_t g_nActiveInstances;

struct OwnedBuffer {
    char *m_pData;
    ~OwnedBuffer() {
        if (m_pData != 0) {
            delete[] m_pData;
        }
    }
};

struct RenderResource {
    uint32_t m_aData[3];
    ~RenderResource();
};

struct AudioResource {
    uint32_t m_nState;
    void Shutdown(int32_t flag);
    ~AudioResource();
};

struct sub_00503c30 {
    uint32_t m_nField00;
    uint32_t m_nField04;
    OwnedBuffer m_Buffer;
    uint32_t m_aPad0C[14];
    RenderResource m_RenderA;
    uint32_t m_aPad50[2];
    RenderResource m_RenderB;
    AudioResource m_Audio;

    void CleanupPhase1();
    void CleanupPhase2();
    ~sub_00503c30();
};

sub_00503c30::~sub_00503c30() {
    CleanupPhase1();
    CleanupPhase2();
    m_Audio.Shutdown(1);
    g_nActiveInstances--;
}
