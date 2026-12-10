// Function: je_crt_0051cd00
// Address:  0x0051cd00 (316 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:30:22.699Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051cd00
/*
 * Notes:
 * CGuiManager::HitTestControl (0x0051cd00, 316 bytes) performs a top-down UI hit test at screen coordinates (nX, nY), prioritizing the topmost visible modal panel before scanning regular UI panels in reverse z-order.
 * 
 * Parameters:
 * - this (ecx): CGuiManager* containing CExoArrayList<CGuiPanel*> m_aPanels (+0x30: length +0x30, elements +0x38) and CExoArrayList<CGuiPanel*> m_aModals (+0x3C: length +0x3C, elements +0x44).
 * - nX, nY (int32_t): screen-space pointer coordinates passed to CGuiPanel::FindControlAt (vtable +0x24).
 * - ppOutControl (CGuiControl**): optional output pointer receiving the resolved event target control (or null if no hit).
 * 
 * Algorithm and side effects:
 * 1. Initializes pTarget = 0. If m_aModals is non-empty, computes nTop = m_aModals.m_nLength - 1 and checks m_aModals[nTop]->IsVisible() (vtable +0x40). When visible, the modal panel exclusively captures hit testing: calls FindControlAt(nX, nY) and resolves the hit control's GetEventTarget() (vtable +0x0C), skipping all non-modal panels even on a miss.
 * 2. Otherwise, walks m_aPanels backwards from m_aPanels.m_nLength - 1 down to 0, checking IsVisible() and FindControlAt(nX, nY) -> GetEventTarget(), breaking on the first non-null event target.
 * 3. If ppOutControl is non-null, writes *ppOutControl = pTarget. Returns non-zero (1) if a target control was found, or 0 otherwise.
 * 
 * Codegen notes: Caching nTop in a local lets MSVC 7.1 keep it in esi across both exobase.h (0x72B) bounds checks, while tracking bHandled eliminates the flag variable entirely via branch threading into the shared epilogue and places the panel-miss xor ebx, ebx block out-of-line after ret 0xc.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

class CExoDebugLogger {
public:
    void AssertFailure(int32_t nLine, const char* szFile, const char* szMsg);
};

struct CExoDebugSystem {
    uint8_t m_pad00[0x08];
    CExoDebugLogger* m_pLogger;
};

extern CExoDebugSystem* g_pDebugSystem;

template <typename T>
struct CExoArrayList {
    int32_t m_nLength;
    int32_t m_nAllocated;
    T* m_pElements;

    T& operator[](int32_t nIndex) {
        if (nIndex < 0 || nIndex >= m_nLength) {
            g_pDebugSystem->m_pLogger->AssertFailure(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiControl {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual CGuiControl* GetEventTarget();
};

class CGuiPanel {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual CGuiControl* FindControlAt(int32_t nX, int32_t nY);
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual int32_t IsVisible();
};

class CGuiManager {
public:
    uint8_t m_pad00[0x30];
    CExoArrayList<CGuiPanel*> m_aPanels;
    CExoArrayList<CGuiPanel*> m_aModals;

    int32_t HitTestControl(int32_t nX, int32_t nY, CGuiControl** ppOutControl);
};

int32_t CGuiManager::HitTestControl(int32_t nX, int32_t nY, CGuiControl** ppOutControl) {
    CGuiControl* pTarget = 0;

    int32_t bHandled = 0;
    if (m_aModals.m_nLength != 0) {
        int32_t nTop = m_aModals.m_nLength - 1;
        if (m_aModals[nTop]->IsVisible()) {
            CGuiControl* pHit = m_aModals[nTop]->FindControlAt(nX, nY);
            pTarget = pHit ? pHit->GetEventTarget() : 0;
            bHandled = 1;
        }
    }

    if (!bHandled) {
        for (int32_t i = m_aPanels.m_nLength - 1; i >= 0; --i) {
            if (m_aPanels[i]->IsVisible()) {
                CGuiControl* pHit = m_aPanels[i]->FindControlAt(nX, nY);
                pTarget = pHit ? pHit->GetEventTarget() : 0;
                if (pTarget) {
                    break;
                }
            }
        }
    }

    if (ppOutControl) {
        *ppOutControl = pTarget;
    }

    return pTarget != 0;
}
