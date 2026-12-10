// Function: je_crt_0055fd60
// Address:  0x0055fd60 (329 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T06:54:07.909Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055fd60
/*
 * Notes:
 * CGuiScreenPanel::ClearPanelElements (0x0055fd60, 329 B, Engine_Runtime_CRT.cpp) tears down dedicated owned HUD/screen elements on a GUI screen panel and purges dynamically attached child elements from its CExoArray<CGuiElement*> child list unless they are preserved system controls.
 * 
 * Class layout & fields:
 * - CGuiScreenPanel: virtual destructor at vtable +0x00, virtual OnRemoveChild(CGuiElement*) at vtable +0x04; CExoArray<CGuiElement*> m_aChildren at +0x30 (m_nNum at +0x30, m_nSize at +0x34, m_pElements at +0x38); ten owned CGuiElement* member pointers at +0x54, +0x60, +0x64, +0x6C, +0x70, +0x74, +0x78, +0x7C, +0x80, and +0x84.
 * - CGuiManager accessed via g_pAppManager->m_pGuiManager (+0xB4) stores the registered control table CGuiElement** m_apRegisteredControls at +0x8C (indices 1..108, loop bound 0x6D).
 * 
 * Algorithm & side effects:
 * 1. Deletes and nulls each of the ten owned element pointers in order (+0x54, +0x64, +0x60, +0x6C, +0x70, +0x74, +0x78, +0x7C, +0x80, +0x84) using the virtual deleting destructor.
 * 2. Iterates over m_aChildren using an explicit index nIdx initialized to 0. Each access uses bounds-checked CExoArray::operator[], reporting an assertion via g_pAppGlobals->m_pLogger->ReportAssertion(0x72B, "../commoninclude\\exobase.h", 0) on out-of-range indices.
 * 3. Looks up pChild in CGuiManager::m_apRegisteredControls[1..0x6C]. If the registered control ID is non-zero and neither 0x41 nor 0x10, detaches pChild via DetachChild(pChild), notifies OnRemoveChild(pChild), and deletes pChild without advancing nIdx (since DetachChild compacts the array); otherwise increments nIdx.
 * 
 * Compiler codegen details:
 * - Declaring int nIdx = 0 at the top of ClearPanelElements yields early xor ebx, ebx / xor ebp, ebp coloring with ebx = 0 and ebp = nIdx.
 * - Caching CGuiManager* pMgr = g_pAppManager->m_pGuiManager before FindControlId and testing nId != 0x6D reproduces exact instruction scheduling, jne loop branch, and eax/edx vtable register phase.
 */

class CErrorLogger {
public:
    void ReportAssertion(int nLine, const char* szFile, int nFlag);
};

class CAppGlobals {
public:
    uint32_t m_pad00[2];
    CErrorLogger* m_pLogger; // +0x08
};

extern CAppGlobals* g_pAppGlobals;

class CGuiElement {
public:
    virtual ~CGuiElement();
};

class CGuiManager {
public:
    uint32_t m_pad00[0x8C / 4];
    CGuiElement** m_apRegisteredControls; // +0x8C

    int FindControlId(CGuiElement* pElement) const
    {
        if (pElement != 0) {
            for (int nId = 1; nId != 0x6D; ++nId) {
                if (m_apRegisteredControls[nId] == pElement) {
                    return nId;
                }
            }
        }
        return 0;
    }
};

class CAppManager {
public:
    uint32_t m_pad00[0xB4 / 4];
    CGuiManager* m_pGuiManager; // +0xB4
};

extern CAppManager* g_pAppManager;

template <typename T>
class CExoArray {
public:
    int m_nNum;      // +0x00
    int m_nSize;     // +0x04
    T* m_pElements;  // +0x08

    T& operator[](int nIndex)
    {
        if (nIndex < 0 || nIndex >= m_nNum) {
            g_pAppGlobals->m_pLogger->ReportAssertion(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

class CGuiScreenPanel {
public:
    virtual ~CGuiScreenPanel();
    virtual void OnRemoveChild(CGuiElement* pElement); // +0x04

    uint32_t m_pad04[0x2C / 4];
    CExoArray<CGuiElement*> m_aChildren; // +0x30
    uint32_t m_pad3C[0x18 / 4];
    CGuiElement* m_pHeaderElement;       // +0x54
    uint32_t m_pad58[2];
    CGuiElement* m_pStatusBar;           // +0x60
    CGuiElement* m_pBackground;          // +0x64
    uint32_t m_pad68;
    CGuiElement* m_pSlotA;               // +0x6C
    CGuiElement* m_pSlotB;               // +0x70
    CGuiElement* m_pSlotC;               // +0x74
    CGuiElement* m_pSlotD;               // +0x78
    CGuiElement* m_pSlotE;               // +0x7C
    CGuiElement* m_pSlotF;               // +0x80
    CGuiElement* m_pSlotG;               // +0x84

    void DetachChild(CGuiElement* pElement);
    void ClearPanelElements();
};

void CGuiScreenPanel::ClearPanelElements()
{
    int nIdx = 0;
    if (m_pHeaderElement != 0) {
        delete m_pHeaderElement;
        m_pHeaderElement = 0;
    }
    if (m_pBackground != 0) {
        delete m_pBackground;
        m_pBackground = 0;
    }
    if (m_pStatusBar != 0) {
        delete m_pStatusBar;
        m_pStatusBar = 0;
    }
    if (m_pSlotA != 0) {
        delete m_pSlotA;
        m_pSlotA = 0;
    }
    if (m_pSlotB != 0) {
        delete m_pSlotB;
        m_pSlotB = 0;
    }
    if (m_pSlotC != 0) {
        delete m_pSlotC;
        m_pSlotC = 0;
    }
    if (m_pSlotD != 0) {
        delete m_pSlotD;
        m_pSlotD = 0;
    }
    if (m_pSlotE != 0) {
        delete m_pSlotE;
        m_pSlotE = 0;
    }
    if (m_pSlotF != 0) {
        delete m_pSlotF;
        m_pSlotF = 0;
    }
    if (m_pSlotG != 0) {
        delete m_pSlotG;
        m_pSlotG = 0;
    }

    while (nIdx < m_aChildren.m_nNum) {
        CGuiElement* pChild = m_aChildren[nIdx];
        CGuiManager* pMgr = g_pAppManager->m_pGuiManager;
        int nId = pMgr->FindControlId(pChild);
        if (nId != 0x41 && nId != 0x10 && nId != 0) {
            DetachChild(pChild);
            OnRemoveChild(pChild);
            delete pChild;
        } else {
            ++nIdx;
        }
    }
}
