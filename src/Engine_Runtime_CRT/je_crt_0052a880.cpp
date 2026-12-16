// Function: je_crt_0052a880
// Address:  0x0052a880 (375 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:51:53.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052a880
/*
 * Notes:
 * CGuiEventScheduler::Update(CGuiPanel*, float) (VA 0x0052a880, 375 bytes, Engine_Runtime_CRT.cpp / Aurora GUI event scheduler subsystem) advances a panel's scheduled animation clock, applies all due move/extent and fade/alpha keyframes to the target CGuiPanel, and prunes expired events via CleanLists.
 * 
 * Calling Convention & Registers:
 * - MSVC __thiscall member function: `this` (CGuiEventScheduler*) enters in ECX and is cached in EDI; takes 2 stack arguments (`CGuiPanel* pPanel` cached in EBP, `float fDeltaTime`) cleaned with `ret 0x8`.
 * - Invoked every frame from CGuiPanel::Update (0x0051b920). Calls CExoDebug::Assert (0x006531f0, line 0x72b in `../commoninclude\exobase.h`) inside inlined CExoArrayList::operator[], virtual CGuiPanel::SetExtent (vtable +0x04), and CGuiEventScheduler::CleanLists(0xffff, fTime) (0x0052a000).
 * 
 * Struct Layout & Offsets:
 * - CGuiEventScheduler: +0x04 `float m_fElapsed`; +0x08 `CExoArrayList<SExtentKeyframe*> m_aExtentKeys` (move events, each holding `float m_fTime` at +0x00 and `CGuiExtent` 4-int rect at +0x04); +0x14 `m_aTrackB` (animate-image events); +0x20 `CExoArrayList<SAlphaKeyframe*> m_aAlphaKeys` (fade events, `float m_fTime` at +0x00, `float m_fAlpha` at +0x04); +0x38 `m_aTrackD` (sound events).
 * - CGuiPanel: +0x00 vtable (+0x04 `SetExtent(const CGuiExtent&)`), +0x50 `float m_fAlpha`.
 * 
 * Edge Cases & Invariants:
 * - Returns immediately if `pPanel == NULL`. If all four monitored event lists are empty, resets `m_fElapsed = 0.0f` and returns early without calling CleanLists. Both loops snapshot `m_nCount` into EBX and break as soon as a keyframe timestamp exceeds `fTime` (assuming chronologically sorted queues), clamping applied panel alpha to `[0.0f, 1.0f]`.
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * Writing the alpha clamp with nested preprocessor `MAX(MIN(fAlpha, 1.0f), 0.0f)` macros duplicates the inner `MIN(fAlpha, 1.0f)` ternary in the AST. Under `/O2 /Ob2 /Oy`, `c2.dll` folds the redundant branch while keeping the `fAlpha >= 1.0f` (`test ah, 0x5; jp`) replacement block `{fstp st(0); fld 1.0f; jmp}` as an out-of-line cold tail block placed immediately after `ret 0x8`, yielding an exact 128/128 instruction match.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    int m_nPad0[2];
    CExoErrorHandler* m_pErrorHandler;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nCount;
    int m_nAlloc;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1835, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct SExtentKeyframe {
    float m_fTime;
    int m_nX;
    int m_nY;
    int m_nW;
    int m_nH;
};

struct SAlphaKeyframe {
    float m_fTime;
    float m_fAlpha;
};

class CGuiPanel {
public:
    virtual void V00();
    virtual void SetExtent(int* pExtent);

    int m_nPad4[19];
    float m_fAlpha;
};

class CGuiEventScheduler {
public:
    int m_nPad0;
    float m_fElapsed;
    CExoArrayList<SExtentKeyframe*> m_aExtentKeys;
    CExoArrayList<void*> m_aTrackB;
    CExoArrayList<SAlphaKeyframe*> m_aAlphaKeys;
    int m_nPad2C[3];
    CExoArrayList<void*> m_aTrackD;

    void CleanLists(int nMask, float fTime);
    void Update(CGuiPanel* pPanel, float fDeltaTime);
};

#define JE_MIN(a, b) ((a) < (b) ? (a) : (b))
#define JE_MAX(a, b) ((a) > (b) ? (a) : (b))

void CGuiEventScheduler::Update(CGuiPanel* pPanel, float fDeltaTime) {
    if (pPanel == 0) {
        return;
    }
    if (m_aExtentKeys.m_nCount == 0 && m_aTrackB.m_nCount == 0 && m_aAlphaKeys.m_nCount == 0 && m_aTrackD.m_nCount == 0) {
        m_fElapsed = 0.0f;
        return;
    }
    m_fElapsed += fDeltaTime;
    float fTime = m_fElapsed;
    int nCount = m_aExtentKeys.m_nCount;
    for (int i = 0; i < nCount && m_aExtentKeys[i]->m_fTime <= fTime; ++i) {
        pPanel->SetExtent(&m_aExtentKeys[i]->m_nX);
    }
    nCount = m_aAlphaKeys.m_nCount;
    for (int j = 0; j < nCount && m_aAlphaKeys[j]->m_fTime <= fTime; ++j) {
        float fAlpha = m_aAlphaKeys[j]->m_fAlpha;
        pPanel->m_fAlpha = JE_MAX(JE_MIN(fAlpha, 1.0f), 0.0f);
    }
    CleanLists(0xffff, fTime);
}
