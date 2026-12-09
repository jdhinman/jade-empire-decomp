// Function: je_game_004b6d60
// Address:  0x004b6d60 (738 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:36:02.003Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6d60
/*
 * Notes:
 * UpdateWildFlowerTalkVfx (0x004b6d60) is an animation event callback that toggles the Chai Ka (VFX 0xFA / 250) and Ya Zhen (VFX 0xFB / 251) talking visual effects on the Wild Flower companion (`"wflower"`) in response to animation event names.
 * 
 * Parameters & Key Offsets:
 * - `nUnused` (int32_t, `[esp+0x04]`): unused callback slot parameter.
 * - `szAnimEvent` (const char*, `[esp+0x08]`): null-terminated animation event or completion tag string.
 * - `pCreature` (CCreature*, `[esp+0x0c]`): creature receiving the animation event; reads `m_oidSelf` (`CGameObjectId`, +0x08) and `m_sTag` (12-byte `CExoString`, +0x20).
 * 
 * Algorithm & Side Effects:
 * 1. Guards on `if (!pCreature || pCreature->m_sTag.Find("wflower") == -1) return;` using implicit conversion from `const char*` to a conditional 12-byte `CExoString` temporary (0x006534b0 / 0x005a1a50) and substring lookup `CExoString::Find` (0x00653f20).
 * 2. If `szAnimEvent` begins with `"Talk_ChaiKaON"` (13 chars via `_strnicmp` 0x006b2c80) and `IsVisualEffectActive(pCreature->m_oidSelf, 0xFA, 1)` (0x00502e30) returns 0, plays VFX 0xFA via `PlayVisualEffectOnObject(0xFA, m_oidSelf, 0, -2, 1, 0, 1)` (0x00504c20) and returns.
 * 3. If `szAnimEvent` starts with `"Talk_ChaiKaOFF"` (14), or starts with `"done"` (4) and ends with `"E_Talk_ChaiKa"` (13) or `"faceslutty"` (10), calls `StopVisualEffectOnObject(pCreature->m_oidSelf, 0xFA, 0)` (0x005039c0) and returns.
 * 4. Analogously handles `"Talk_YaZehnON"` -> starts VFX 0xFB if inactive, and `"Talk_YaZehnOFF"` / `"done"` ending with `"E_Talk_YaZhen"` (13) or `"faceangry"` (9) -> stops VFX 0xFB.
 * 
 * Compiler / Codegen Notes:
 * - Passing `"wflower"` via implicit `CExoString` conversion on the RHS of `||` emits the exact MSVC 7.1 conditional-temporary SEH guard bitmask (`[esp+0x10]`, `bl & 1`) plus `lea eax, [esp+0x14]` before `Find`.
 * - `CGameObjectId`'s self-checked copy constructor (`if (this != &other) m_nId = other.m_nId;`) reproduces all 6 by-value object ID argument passes and reuses dead parameter slot `[esp+0x38]` for the temp pointer spill.
 * - `/Oi` inlines all 4 `strlen` suffix calculations, and MSVC tail-merges the final `StopVisualEffectOnObject` call at 0x004b7027 across both Chai Ka and Ya Zhen stop branches.
 */

typedef unsigned char uint8_t;
typedef int int32_t;
typedef unsigned int uint32_t;

extern "C" uint32_t __cdecl strlen(const char* szStr);
extern "C" int32_t __cdecl _strnicmp(const char* szA, const char* szB, uint32_t nCount);

struct CGameObjectId {
    uint32_t m_nId;

    CGameObjectId() {}
    CGameObjectId(const CGameObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nAllocTag;

    CExoString(const char* szText);
    ~CExoString();
    int32_t Find(const CExoString& sSubStr) const;
};

class CCreature {
public:
    uint8_t m_pad00[0x08];
    CGameObjectId m_oidSelf;
    uint8_t m_pad0C[0x20 - 0x0C];
    CExoString m_sTag;
};

extern "C" int32_t __cdecl IsVisualEffectActive(CGameObjectId oidTarget, int32_t nEffectId, int32_t bArg2);
extern "C" void __cdecl PlayVisualEffectOnObject(int32_t nEffectId, CGameObjectId oidTarget, int32_t bArg2, int32_t nDuration, int32_t bArg4, int32_t bArg5, int32_t bArg6);
extern "C" void __cdecl StopVisualEffectOnObject(CGameObjectId oidTarget, int32_t nEffectId, int32_t bArg2);

void __cdecl UpdateWildFlowerTalkVfx(int32_t nUnused, const char* szAnimEvent, CCreature* pCreature) {
    if (!pCreature || pCreature->m_sTag.Find("wflower") == -1) {
        return;
    }

    if (!_strnicmp(szAnimEvent, "Talk_ChaiKaON", 13) &&
        !IsVisualEffectActive(pCreature->m_oidSelf, 0xFA, 1)) {
        PlayVisualEffectOnObject(0xFA, pCreature->m_oidSelf, 0, -2, 1, 0, 1);
        return;
    }

    if (!_strnicmp(szAnimEvent, "Talk_ChaiKaOFF", 14) ||
        (!_strnicmp(szAnimEvent, "done", 4) && !_strnicmp(szAnimEvent + strlen(szAnimEvent) - 13, "E_Talk_ChaiKa", 13)) ||
        (!_strnicmp(szAnimEvent, "done", 4) && !_strnicmp(szAnimEvent + strlen(szAnimEvent) - 10, "faceslutty", 10))) {
        StopVisualEffectOnObject(pCreature->m_oidSelf, 0xFA, 0);
        return;
    }

    if (!_strnicmp(szAnimEvent, "Talk_YaZehnON", 13) &&
        !IsVisualEffectActive(pCreature->m_oidSelf, 0xFB, 1)) {
        PlayVisualEffectOnObject(0xFB, pCreature->m_oidSelf, 0, -2, 1, 0, 1);
        return;
    }

    if (!_strnicmp(szAnimEvent, "Talk_YaZehnOFF", 14) ||
        (!_strnicmp(szAnimEvent, "done", 4) && !_strnicmp(szAnimEvent + strlen(szAnimEvent) - 13, "E_Talk_YaZhen", 13)) ||
        (!_strnicmp(szAnimEvent, "done", 4) && !_strnicmp(szAnimEvent + strlen(szAnimEvent) - 9, "faceangry", 9))) {
        StopVisualEffectOnObject(pCreature->m_oidSelf, 0xFB, 0);
    }
}
