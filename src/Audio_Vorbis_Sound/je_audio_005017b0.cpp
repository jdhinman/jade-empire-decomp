// Function: je_audio_005017b0
// Address:  0x005017b0 (148 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:03:52.841Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_audio_005017b0
/*
 * Notes:
 * Gamma/fade cleanup routine `ResetGammaAndCleanup()` (`0x005017b0`) in `Audio_Vorbis_Sound.cpp`, restoring an identity 256-entry RGB ramp at gamma `0.8f` and tearing down the global listener object if active.
 * 
 * ABI and layout: Free `__cdecl` `void` function taking no parameters (`ret`). Allocates a `0x108`-byte stack frame protected by an MSVC 7.1 `/GS` security cookie at `[esp+0x104]` (`__security_cookie` / `__security_check_cookie`), holding a 256-byte `unsigned char aRamp[256]` table at `[esp+0x4..0x103]` and a 4-byte temporary `CGammaListener*` slot at `[esp+0x0]`. Accesses globals `g_bGammaOverrideActive` (`0x76c9f0`), `g_pGammaListener` (`0x76c9f4`), and `g_pEngineSystem` (`0x76c924`, whose listener container sits at `+0xebb0`).
 * 
 * Algorithm and side effects: Clears `g_bGammaOverrideActive = 0`, fills `aRamp[i] = (unsigned char)i` for `0 <= i < 256`, and calls `SetGammaRamp(aRamp, aRamp, aRamp, 0.8f)` (`0x5c9300`, `0x3f4ccccd`). If `g_pGammaListener != NULL`, copies it to a local `pTemp`, passes `&pTemp` to `g_pEngineSystem->m_listeners.Remove(pTemp)` (`0x5015a0`), invokes `delete g_pGammaListener` (virtual scalar deleting destructor, vtable slot 0 with flag `1`), and nulls `g_pGammaListener`.
 * 
 * Codegen details: Under MSVC 7.1 `/O2 /GS`, the 256-byte `unsigned char` buffer triggers `/GS`, and passing `pTemp` by `const&` creates the `[esp+0]` slot while `delete` emits the null-checked virtual destructor call.
 */

#include "je_common.h"

class CGammaListener {
public:
    virtual ~CGammaListener();
};

class CListenerList {
public:
    void Remove(CGammaListener* const& pListener);
};

struct CEngineSystem {
    uint8_t m_pad0[0xebb0];
    CListenerList m_listeners;
};

extern int g_bGammaOverrideActive;
extern CGammaListener* g_pGammaListener;
extern CEngineSystem* g_pEngineSystem;

extern "C" void SetGammaRamp(unsigned char* pRed, unsigned char* pGreen, unsigned char* pBlue, float fGamma);

void ResetGammaAndCleanup() {
    unsigned char aRamp[256];
    g_bGammaOverrideActive = 0;
    for (int i = 0; i < 256; i++) {
        aRamp[i] = (unsigned char)i;
    }
    SetGammaRamp(aRamp, aRamp, aRamp, 0.8f);
    if (g_pGammaListener != 0) {
        CGammaListener* pTemp = g_pGammaListener;
        g_pEngineSystem->m_listeners.Remove(pTemp);
        delete g_pGammaListener;
        g_pGammaListener = 0;
    }
}
