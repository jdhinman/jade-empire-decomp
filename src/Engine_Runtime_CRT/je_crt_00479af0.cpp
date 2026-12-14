// Function: je_crt_00479af0
// Address:  0x00479af0 (26 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:21:42.038Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00479af0
/*
 * Notes:
 * Subsystem & Role:
 * Area sound emitter registration helper CAreaSoundEmitter::RegisterSound. Registers the emitter's embedded sound state block at offset +0x118 with the global CSoundSystem singleton (0x0076C92C) under the specified sound ID via RegisterEmitter (0x00677F80).
 * 
 * Parameters & Key Offsets:
 * - this (ECX): CAreaSoundEmitter* with embedded sound state at +0x118.
 * - nSoundId ([esp+0x04]): int sound identifier forwarded as the first argument.
 * - g_pSoundSystem (0x0076C92C): global CSoundSystem* singleton.
 * 
 * Algorithm & Side Effects:
 * 1. Advances ECX by 0x118 to compute &m_nSoundState and pushes it as the second argument.
 * 2. Loads g_pSoundSystem into ECX, pushes nSoundId as the first argument, calls RegisterEmitter, and returns via ret 0x4.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 /O2 emits add ecx, 0x118 in-place before loading g_pSoundSystem into ECX, matching all 7 instructions cleanly.
 */

class CSoundSystem {
public:
    void RegisterEmitter(int nSoundId, void* pEmitterState);
};

extern CSoundSystem* g_pSoundSystem;

class CAreaSoundEmitter {
public:
    unsigned char m_pad00[0x118];
    int m_nSoundState;

    void RegisterSound(int nSoundId);
};

void CAreaSoundEmitter::RegisterSound(int nSoundId) {
    g_pSoundSystem->RegisterEmitter(nSoundId, &m_nSoundState);
}
