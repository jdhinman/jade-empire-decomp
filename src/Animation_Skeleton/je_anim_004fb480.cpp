// Function: je_anim_004fb480
// Address:  0x004fb480 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T18:41:15.987Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fb480
/*
 * Notes:
 * Purpose: refreshes a trigger's render/physics parameters after the script side changed them. It is called from two places in the animation TU (functions at 0x4fb800 and 0x4fb960) right after a trigger is created or re-armed.
 * 
 * Control flow and invariants:
 * - Virtual slot 0x94 (GetIsAreaTransition) is a gate, not a validity test: a zero result skips the whole update, so an area-transition trigger keeps its previous state until the transition completes.
 * - The data object at this+0x1c is dereferenced three times under null guards. The guards are real in shipping builds: JE keeps its ExoAssert chain live in release, and each guard funnels into ExoAssert(line, file, expression) at g_pExoApp(+0x8) via a __thiscall on the debug object.
 * - Field roles inferred from the assertion texts: +0xa8 is the trap flag (GetIsTrap), +0xa4 the detectable flag (GetIsDetectable), +0xac an extra flag mask forwarded to the consumer.
 * - The two flags are read before their guards, which is why the target loads [eax+0xa8] / [eax+0xa4] ahead of the branch; reproducing that read-before-check order is required for the register assignment (ebx/edi) to line up.
 * - The final call is on the sub-object at this+0x198 and receives this+0x194 plus flags, detectable and trap. 0x194 is the handle/id that pairs with the sub-object state.
 * 
 * Codegen quirks worth remembering: a void function gives the compiler freedom to reuse the body epilogue for the early exit; an int-returning twin always costs three extra instructions here.
 */

#include "je_common.h"

struct CExoDebug { void Assert(int nLine, const char* pszFile, const char* pszExpr); };
struct CExoApp { int m_nUnused0; int m_nUnused4; CExoDebug* m_pDebug; };
extern CExoApp* g_pExoApp;
struct CTriggerData { char m_unused0[0xa4]; int m_nDetectable; int m_nTrap; int m_nFlags; };
struct CSubObject { int m_pData; int Attach(int nValue, int nFlags, int nDetect, int nTrap); };

struct CTrigger
{
    virtual int V00(); virtual int V01(); virtual int V02(); virtual int V03();
    virtual int V04(); virtual int V05(); virtual int V06(); virtual int V07();
    virtual int V08(); virtual int V09(); virtual int V10(); virtual int V11();
    virtual int V12(); virtual int V13(); virtual int V14(); virtual int V15();
    virtual int V16(); virtual int V17(); virtual int V18(); virtual int V19();
    virtual int V20(); virtual int V21(); virtual int V22(); virtual int V23();
    virtual int V24(); virtual int V25(); virtual int V26(); virtual int V27();
    virtual int V28(); virtual int V29(); virtual int V30(); virtual int V31();
    virtual int V32(); virtual int V33(); virtual int V34(); virtual int V35();
    virtual int V36();
    virtual int GetIsAreaTransition();

    char m_unused1[0x1c - 4];
    CTriggerData* m_pData;
    char m_unused2[0x194 - 0x20];
    int m_nValue;
    CSubObject m_sub;

    void Update();
};
void CTrigger::Update()
{
    if (GetIsAreaTransition())
    {
        if (!m_pData) g_pExoApp->m_pDebug->Assert(352,"c:\\backup\\bioware\\jadepc\\warriors\\","CTrigger::GetIsAreaTransition() Static CResObject");
        int nTrap = m_pData->m_nTrap;
        if (!m_pData) g_pExoApp->m_pDebug->Assert(350,"c:\\backup\\bioware\\jadepc\\warriors\\","CTrigger::GetIsTrap() Static CResObject");
        int nDetect = m_pData->m_nDetectable;
        if (!m_pData) g_pExoApp->m_pDebug->Assert(354,"c:\\backup\\bioware\\jadepc\\warriors\\","CTrigger::GetIsDetectable() Static CResObject");

        m_sub.Attach(m_nValue, m_pData->m_nFlags, nDetect, nTrap);
    }
}
