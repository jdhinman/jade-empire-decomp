// Function: je_crt_004e4940
// Address:  0x004e4940 (193 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T19:24:55.454Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e4940
/*
 * Notes:
 * Function: CGem::ApplyEffectsToCreature(CGameCreature* pCreature, int nUnusedFlag)
 * Subsystem: Gameplay / Amulet Gems & Passive Effect Application (cgem.cpp)
 * 
 * Role: Iterates through a CGem's m_EffectList array of 16-byte CGemEffectDescriptor records, instantiating each gem effect via CClientExoApp::CreateEffectFromTag, asserting on invalid tags, setting the creature as the effect's creator, copying the effect's duration, and applying it to pCreature.
 * 
 * Parameters & Struct Layout:
 * - this (ecx): CGem:
 *   - +0x44: CExoArrayList<CGemEffectDescriptor> m_EffectList (m_nCount at +0x44, m_nAllocated at +0x48, m_pElements at +0x4c).
 * - CGemEffectDescriptor (0x10 bytes, confirmed from adjacent GFF serialization in cgem.cpp):
 *   - +0x00: int m_nEffectTag (GemsEffectTag).
 *   - +0x04: int m_nMagnitude (GemsEffectValue).
 *   - +0x08: int m_nCurValue (GemsEffectCurValue).
 *   - +0x0c: float m_fDuration (GemsEffectDuration).
 * - pCreature (CGameCreature*): m_oidSelf at +0x08, ApplyEffect(CGameEffect*, int, int) at 0x004c4eb0.
 * - CGameEffect: SetCreator(const CObjectID&) at 0x0050fe80, float m_fDuration at +0xf0.
 * - Global g_pGameApp (0x0076c924) -> +0xa0 (CClientExoApp*, CreateEffectFromTag at 0x00424c30).
 * 
 * Algorithm & Side Effects:
 * 1. Loops i = 0 .. m_EffectList.m_nCount - 1 using bounds-checked operator[] (exobase.h line 0x72b).
 * 2. Copies m_EffectList[i] into local CGemEffectDescriptor desc and calls CreateEffectFromTag(desc.m_nEffectTag, desc.m_nMagnitude).
 * 3. If NULL, asserts cgem.cpp line 0x1d0 ("Bad effect tag in CGem's m_EffectList.").
 * 4. Calls pEffect->SetCreator(pCreature->m_oidSelf), copies desc.m_fDuration into pEffect->m_fDuration (+0xf0), and calls pCreature->ApplyEffect(pEffect, 0, 0).
 * 
 * Compiler Notes:
 * Giving CGemEffectDescriptor an explicit copy constructor plus float m_fDuration at +0x0c eliminates the dead +0x08 copy, keeps sub esp, 0x10 with ebp = i and edi = i * 16, spills only m_fDuration to [esp+0x1c], and emits add eax, edi before g_pGameApp->GetClientApp().
 */

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBase {
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

struct CObjectID {
    unsigned int m_nId;
};

template <class T>
struct CExoArrayList {
    int m_nCount;
    int m_nAllocated;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pExoDebug->Assert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CGemEffectDescriptor {
    int m_nEffectTag;
    int m_nMagnitude;
    int m_nCurValue;
    float m_fDuration;

    CGemEffectDescriptor(const CGemEffectDescriptor& o)
        : m_nEffectTag(o.m_nEffectTag),
          m_nMagnitude(o.m_nMagnitude),
          m_nCurValue(o.m_nCurValue),
          m_fDuration(o.m_fDuration) {}
};

struct CGameEffect {
    unsigned char m_pad00[0xf0];
    float m_fDuration;

    void SetCreator(const CObjectID& oidCreator);
};

struct CGameCreature {
    unsigned char m_pad00[0x8];
    CObjectID m_oidSelf;

    void ApplyEffect(CGameEffect* pEffect, int bParamA, int bParamB);
};

struct CClientExoApp {
    CGameEffect* CreateEffectFromTag(int nEffectTag, int nMagnitude);
};

struct CGameApp {
    unsigned char m_pad00[0xa0];
    CClientExoApp* m_pClientApp;
    CClientExoApp* GetClientApp() { return m_pClientApp; }
};

extern CGameApp* g_pGameApp;

class CGem {
public:
    unsigned char m_pad00[0x44];
    CExoArrayList<CGemEffectDescriptor> m_EffectList;

    void ApplyEffectsToCreature(CGameCreature* pCreature, int nUnusedFlag);
};

void CGem::ApplyEffectsToCreature(CGameCreature* pCreature, int nUnusedFlag) {
    for (int i = 0; i < m_EffectList.m_nCount; i++) {
        CGemEffectDescriptor desc = m_EffectList[i];
        CGameEffect* pEffect = g_pGameApp->GetClientApp()->CreateEffectFromTag(desc.m_nEffectTag, desc.m_nMagnitude);
        if (!pEffect) {
            g_pExoBase->m_pExoDebug->Assert(0x1d0, ".\\cgem.cpp", "Bad effect tag in CGem's m_EffectList.");
        }
        pEffect->SetCreator(pCreature->m_oidSelf);
        pEffect->m_fDuration = desc.m_fDuration;
        pCreature->ApplyEffect(pEffect, 0, 0);
    }
}
