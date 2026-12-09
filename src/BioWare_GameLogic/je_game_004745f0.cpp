// Function: je_game_004745f0
// Address:  0x004745f0 (181 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:35:47.457Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004745f0
/*
 * Notes:
 * CFafInterpManager::AddInterpolator (0x004745f0, 181 B, BioWare_GameLogic.cpp / fafinterp.cpp) registers a new FAF (facial/parameter) interpolator into the manager's CExoArrayList, first removing and deleting any existing interpolator targeting the same object and channel.
 * 
 * Parameters and layout:
 * - this (ecx): CFafInterpManager* whose embedded CExoArrayList<CFafBase*> m_aInterps starts at +0x00 (m_nNum +0x00, m_nArraySize +0x04, m_pElement +0x08).
 * - pInterp (arg0): CFafInterpolator* (derived from CFafBase) exposing virtual ~CFafBase (slot 0), GetTarget() (vtable +0x08, slot 2), and GetChannel() (vtable +0x0C, slot 3).
 * - Callees: CExoDebug::WriteAssert (0x006531f0, .\fafinterp.cpp line 0x89 / 137 and ../commoninclude\exobase.h line 0x72b / 1835), CExoArrayList::DelIndex (0x0057ebe0), and CExoArrayList::Add (0x004064a0).
 * 
 * Algorithm and edge cases:
 * - Queries pTarget = pInterp->GetTarget() and nChannel = pInterp->GetChannel().
 * - If pTarget == NULL, triggers an assertion failure at fafinterp.cpp:137 and skips deduplication; otherwise scans m_aInterps backwards from m_nNum - 1 down to 0, removing via DelIndex(i) and destroying via virtual delete any entry matching both pTarget and nChannel.
 * - Always appends pInterp via m_aInterps.Add(pInterp).
 * 
 * Compiler codegen:
 * - Implicit upcast from CFafInterpolator* to const CFafBase*& prevents pInterp from being address-taken, allowing MSVC 7.1 (/O2) to keep pInterp in esi across the prologue, merge both branches onto a single Add call, and materialize the temporary pointer into the parameter slot (ret 0x4).
 */

#include "je_common.h"

struct CExoDebug {
    void WriteAssert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CFafBase {
    virtual ~CFafBase();
    virtual void V1();
    virtual void* GetTarget();  // +0x08
    virtual int GetChannel();   // +0x0C
};

struct CFafInterpolator : CFafBase {};

template <typename T>
struct CExoArrayList {
    int m_nNum;       // +0x00
    int m_nArraySize; // +0x04
    T* m_pElement;    // +0x08

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pExoBase->m_pDebug->WriteAssert(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElement[nIndex];
    }

    void DelIndex(int nIndex);
    void Add(const T& elem);
};

struct CFafInterpManager {
    CExoArrayList<CFafBase*> m_aInterps;

    void AddInterpolator(CFafInterpolator* pInterp);
};

void CFafInterpManager::AddInterpolator(CFafInterpolator* pInterp) {
    void* pTarget = pInterp->GetTarget();
    int nChannel = pInterp->GetChannel();

    if (pTarget == 0) {
        g_pExoBase->m_pDebug->WriteAssert(0x89, ".\\fafinterp.cpp", 0);
    } else {
        for (int i = m_aInterps.m_nNum - 1; i >= 0; --i) {
            CFafBase* pCur = m_aInterps[i];
            if (pCur->GetTarget() == pTarget && pCur->GetChannel() == nChannel) {
                m_aInterps.DelIndex(i);
                delete pCur;
            }
        }
    }

    m_aInterps.Add(pInterp);
}
