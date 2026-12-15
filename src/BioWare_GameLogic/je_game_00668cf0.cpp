// Function: je_game_00668cf0
// Address:  0x00668cf0 (73 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:20:23.352Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00668cf0
/*
 * Notes:
 * CArea::GetSoundEnvironmentTriggers returns a bounds-checked pointer to a sound environment trigger entry stored in an area's static resource object in BioWare_GameLogic.cpp (originally defined in warriors/carea.h around line 324 / 0x144).
 * 
 * Calling convention and layout: __thiscall member function taking `this` (CArea*) in ECX and `unsigned int nIndex` on the stack at [esp+0x4] (cleaned with `ret 0x4`), returning `CSoundEnvironmentTrigger*` (or NULL) in EAX. CArea holds `CResArea* m_pStaticResObject` at offset +0x1C. Inside CResArea, `m_pSoundEnvTriggers` (`CSoundEnvironmentTrigger*`, element size 0x24 / 36 bytes) resides at offset +0x148, and `unsigned int m_nSoundEnvTriggerCount` resides at offset +0x14C.
 * 
 * Algorithm and invariants: Verifies `m_pStaticResObject` is non-NULL; if NULL, triggers `g_pExoBase->m_pDebug->Assert(0x144, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetSoundEnvironmentTriggers() Static CResObject NULL")` via `g_pExoBase` (0x76C588, `m_pDebug` at +0x08, Assert at 0x6531F0) without an early return. Next compares `nIndex >= m_pStaticResObject->m_nSoundEnvTriggerCount` (unsigned comparison); if out of range, returns NULL. Otherwise returns `&m_pStaticResObject->m_pSoundEnvTriggers[nIndex]`.
 * 
 * Codegen details: Under MSVC 7.1 /O2, `this` is preserved in ESI across the conditional Assert call, then popped immediately after `cmp ecx, [eax+0x14c]` and before `jb` so both return paths avoid duplicating `pop esi`. Element stride 0x24 (36 bytes) is strength-reduced to `lea ecx, [ecx+ecx*8]; lea eax, [edx+ecx*4]`.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CSoundEnvironmentTrigger {
    unsigned char m_data[0x24];
};

struct CResArea {
    unsigned char m_pad000[0x148];
    CSoundEnvironmentTrigger* m_pSoundEnvTriggers;
    unsigned int m_nSoundEnvTriggerCount;
};

class CArea {
public:
    unsigned char m_pad00[0x1c];
    CResArea* m_pStaticResObject;

    CSoundEnvironmentTrigger* GetSoundEnvironmentTriggers(unsigned int nIndex);
};

CSoundEnvironmentTrigger* CArea::GetSoundEnvironmentTriggers(unsigned int nIndex) {
    if (m_pStaticResObject == 0) {
        g_pExoBase->m_pDebug->Assert(
            0x144,
            "c:\\backup\\bioware\\jadepc\\warriors\\carea.h",
            "CArea::GetSoundEnvironmentTriggers() Static CResObject NULL"
        );
    }
    if (nIndex >= m_pStaticResObject->m_nSoundEnvTriggerCount) {
        return 0;
    }
    return &m_pStaticResObject->m_pSoundEnvTriggers[nIndex];
}
