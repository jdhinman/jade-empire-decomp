// Function: je_game_004ace40
// Address:  0x004ace40 (77 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:59:51.182Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004ace40
/*
 * Notes:
 * CArea::GetSoundEnvironment (VA 0x004ace40, 77 bytes, BioWare_GameLogic.cpp / original header c:\backup\bioware\jadepc\warriors\carea.h) retrieves a pointer to an area's static sound environment entry by signed index. Called from je_game_004b5a40.
 * 
 * Parameters (__thiscall, this in ECX, ret 0x4):
 * - nIndex (stack +0x4): signed zero-based index into the area's static sound environment table.
 * 
 * Key Object Layout:
 * - CArea+0x1C m_pStaticResObject (CResAreaStatic*): pointer to the area's static resource data object.
 * - CResAreaStatic+0x140 m_pSoundEnvironments (CSoundEnvironment*): contiguous array of 40-byte (0x28) sound environment descriptors.
 * - CResAreaStatic+0x144 m_nNumSoundEnvironments (int): count of entries in m_pSoundEnvironments.
 * - Global 0x0076C588 g_pExoBase (CExoBase*): exposes m_pExoDebug (+0x08) and CExoDebug::Assert (VA 0x006531F0).
 * 
 * Algorithm & Side Effects:
 * 1. If m_pStaticResObject is NULL, fires an assertion via g_pExoBase->m_pExoDebug->Assert(322, "c:\\backup\\bioware\\jadepc\\warriors\\carea.h", "CArea::GetSoundEnvironment() Static CResObject NULL").
 * 2. Delegates to m_pStaticResObject->GetSoundEnvironment(nIndex), which validates 0 <= nIndex < m_nNumSoundEnvironments and returns &m_pSoundEnvironments[nIndex] (base + nIndex * 40), or NULL if out of bounds.
 * 
 * Compiler Codegen Notes:
 * Inlining CResAreaStatic::GetSoundEnvironment(nIndex) causes MSVC 7.1 (/O2 /Oy) to load m_pStaticResObject into ECX and pop ESI before the signed nIndex < 0 branch, eliminating a second pop esi on the NULL return path and lowering the 40-byte stride into lea edx, [eax+eax*4]; lea eax, [eax+edx*8], matching all 23 instructions with zero stack delta.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CSoundEnvironment {
    unsigned char m_data[40];
};

struct CResAreaStatic {
    unsigned char m_pad00[0x140];
    CSoundEnvironment* m_pSoundEnvironments;
    int m_nNumSoundEnvironments;

    CSoundEnvironment* GetSoundEnvironment(int nIndex) {
        if (nIndex >= 0 && nIndex < m_nNumSoundEnvironments) {
            return &m_pSoundEnvironments[nIndex];
        }
        return 0;
    }
};

class CArea {
public:
    unsigned char m_pad00[0x1C];
    CResAreaStatic* m_pStaticResObject;

    CSoundEnvironment* GetSoundEnvironment(int nIndex);
};

CSoundEnvironment* CArea::GetSoundEnvironment(int nIndex) {
    if (m_pStaticResObject == 0) {
        g_pExoBase->m_pExoDebug->Assert(
            322,
            "c:\\backup\\bioware\\jadepc\\warriors\\carea.h",
            "CArea::GetSoundEnvironment() Static CResObject NULL");
    }

    return m_pStaticResObject->GetSoundEnvironment(nIndex);
}
