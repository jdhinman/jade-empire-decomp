// Function: je_res_0064e060
// Address:  0x0064e060 (33 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:37:16.832Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064e060
/*
 * Notes:
 * GetCachedFeatureState (Resource_Scripting.cpp, VA 0x0064e060, 33 bytes) lazily initializes and returns a cached boolean integer flag (0 or 1) derived from a configuration field at offset +0x548 of the global engine configuration singleton.
 * 
 * Role & Subsystem:
 * Belongs to the Aurora resource/scripting subsystem (`Resource_Scripting.cpp`). Avoids repeated pointer chasing into the engine configuration object (`g_pEngineConfig` at 0x0076ea40) by caching the normalized 0/1 feature flag in a static/global sentinel variable (`g_nCachedFeatureState` at 0x00769d54, initialized to `-1` / `0xffffffff`).
 * 
 * Parameters & Key Globals:
 * - No parameters (cdecl function returning `int` in EAX: `0` or `1`).
 * - `g_nCachedFeatureState` (0x00769d54): cached `int` initialized to `-1` (`0xffffffff`); holds `0` or `1` after first evaluation.
 * - `g_pEngineConfig` (0x0076ea40): global pointer to `CEngineConfig`.
 * - `CEngineConfig::m_uFeatureFlag` (+0x548): 32-bit unsigned integer flag tested for non-zero.
 * 
 * Algorithm & Side Effects:
 * 1. Loads `g_nCachedFeatureState` into EAX and checks whether it equals `-1` (`0xffffffff`).
 * 2. If already cached (`!= -1`), returns EAX immediately.
 * 3. Otherwise loads `g_pEngineConfig`, evaluates `(g_pEngineConfig->m_uFeatureFlag >= 1) ? 1 : 0`, stores the result into `g_nCachedFeatureState`, and returns it in EAX.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame. Emits the branchless unsigned non-zero idiom `cmp DWORD PTR [eax+0x548], 1; sbb eax, eax; add eax, 1`, which sets EAX to `0` when the field is `0` (carry set -> `-1 + 1`) and `1` when the field is `>= 1` (carry clear -> `0 + 1`).
 */

struct CEngineConfig {
    unsigned char m_pad000[0x548];
    unsigned int m_uFeatureFlag;
};

extern int g_nCachedFeatureState;
extern CEngineConfig* g_pEngineConfig;

int GetCachedFeatureState() {
    if (g_nCachedFeatureState == -1) {
        g_nCachedFeatureState = (g_pEngineConfig->m_uFeatureFlag >= 1) ? 1 : 0;
    }
    return g_nCachedFeatureState;
}
