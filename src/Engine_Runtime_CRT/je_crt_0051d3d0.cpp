// Function: je_crt_0051d3d0
// Address:  0x0051d3d0 (134 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:27:36.734Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051d3d0
/*
 * Notes:
 * CGuiPanel::RegisterControl initializes a GUI control from the panel's loaded GFF resource, assigns its tag string, and optionally registers it in the panel's ID-indexed control table.
 * 
 * Parameters and key offsets:
 * - this (CGuiPanel*): owns CExoArrayList<void*> m_aControls at +0x30 (m_nNumElements +0x30, m_nArraySize +0x34, m_pElements +0x38), CResGFF* m_pGff at +0x3c, and CResStruct m_gffStruct at +0x40.
 * - pControl (CGuiControl*): target control with CExoString m_sTag at +0x1c and signed int m_nControlId at +0x44.
 * - sTag (const CExoString&): GFF TAG key used to load the control and copied into pControl->m_sTag.
 * - bAddToList (int): when non-zero, registers pControl at slot m_nControlId.
 * 
 * Algorithm and invariants:
 * Calls pControl->LoadFromGff(this, m_pGff, &m_gffStruct, sTag) and assigns pControl->m_sTag = sTag. If bAddToList is zero or m_nControlId < 0, returns immediately. Otherwise, if nId < m_nNumElements, writes m_aControls[nId] = pControl in place; if nId >= m_nNumElements, pads missing slots with NULL via CExoArrayList::Add until m_nNumElements reaches nId, then appends pControl.
 * 
 * Codegen notes:
 * Scoping void* pNull = 0 inside the (nId > m_nNumElements) branch reuses the dead sTag parameter slot [esp+0x14] for both pNull and the implicit void* temporary passed to Add(const void*&), while reusing the condition flags from (nId < m_nNumElements) for the jge/jle branch pair.
 */

#include "je_common.h"

struct CResGFF;
struct CResStruct {
    unsigned char m_data[8];
};

struct CExoStringEx {
    char* m_sString;
    uint32_t m_nBufferLength;
    CExoStringEx& operator=(const CExoStringEx& other);
};

struct CGuiBase;
struct CGuiPanel;

struct CGuiControl {
    unsigned char m_pad00[0x1c];
    CExoStringEx m_sTag;
    unsigned char m_pad24[0x20];
    int m_nControlId;

    void LoadFromGff(CGuiPanel* pPanel, CResGFF* pGff, CResStruct* pStruct, const CExoStringEx& sTag);
};

template <typename T>
struct CExoArrayList {
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex);
    void Add(const T& elem);
};

struct CGuiPanel {
    unsigned char m_pad00[0x30];
    CExoArrayList<void*> m_aControls;
    CResGFF* m_pGff;
    CResStruct m_gffStruct;

    void RegisterControl(CGuiControl* pControl, const CExoStringEx& sTag, int bAddToList);
};

void CGuiPanel::RegisterControl(CGuiControl* pControl, const CExoStringEx& sTag, int bAddToList) {
    pControl->LoadFromGff(this, m_pGff, &m_gffStruct, sTag);
    pControl->m_sTag = sTag;

    if (bAddToList) {
        int nId = pControl->m_nControlId;
        if (nId >= 0) {
            if (nId < m_aControls.m_nNumElements) {
                m_aControls[nId] = pControl;
            } else {
                if (nId > m_aControls.m_nNumElements) {
                    void* pNull = 0;
                    do {
                        m_aControls.Add(pNull);
                    } while (nId > m_aControls.m_nNumElements);
                }
                m_aControls.Add(pControl);
            }
        }
    }
}
