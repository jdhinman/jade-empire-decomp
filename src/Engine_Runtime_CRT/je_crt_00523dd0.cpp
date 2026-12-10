// Function: je_crt_00523dd0
// Address:  0x00523dd0 (356 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:07:35.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00523dd0
/*
 * Notes:
 * CGuiListBox::AddControls resets a list-box control container and appends an array of child CGuiControl items, optionally pruning duplicates while configuring per-item orientation flags and layout state.
 * 
 * Parameters & Key Offsets:
 * - `this` (`CGuiListBox*`, in `ecx`/`ebp`): holds `CExoArrayList<CGuiControl*> m_aControls` at `+0x4f0`, `CGuiNodeList m_NodeList` at `+0x4fc`, and a 32-bit bitfield word at `+0x514` (bit 0 = `m_bBit0`, bit 1 = `m_bBit1`, bit 2 = dirty layout flag, bit 7 = `m_bBit7`, bit 16 = vertical/horizontal layout mode tested at `+0x516 & 1`).
 * - `CGuiControl` (`esi`): stores embedded `SGuiControlNode m_Node` at `+0x04`, `m_pParent` at `+0x28`, flag bitfield at `+0x38` (bits 2..5), and sequential `m_nListIndex` at `+0x44`.
 * - `ppControls`, `nCount`, `bFlag0`, `bFlag1`, `bFlag5`, `bCheckDuplicates`: input array, length, bitfield flags, and duplicate-detection toggle.
 * 
 * Algorithm & Side Effects:
 * Clears existing controls via `ClearControls()`, updates bits 0 and 1 at `+0x514`, then loops `i = 0 .. nCount - 1`. When `bCheckDuplicates` is set and `m_aControls.IndexOf(pCtrl) != -1`, logs `"CGuiListBox::AddControls - duplicate entry, pruning"` at `cguicontrol.cpp:4382` and skips the duplicate. Otherwise assigns parent and sequential `nItemIndex`, configures control bits 2..5 according to layout bit 16, appends `pCtrl` to `m_aControls` (with bounds assert at `exobase.h:1916` and growth via `Allocate`), inserts `&pCtrl->m_Node` into `m_NodeList`, updates bit 7 and sets bit 2, and calls `RecalculateLayout()`.
 * 
 * Codegen Notes:
 * Modeling the flag words as single-bit unsigned bitfields and inlining `CExoArrayList::IndexOf`/`Add` reproduces all 111 instructions at 100% on the first attempt.
 */

class CExoErrorHandler {
public:
    void AssertFailed(int nLine, const char* szFile, int nFlag);
    void LogWarning(int nLine, const char* szFile, const char* szMsg);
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
    int m_nNum;
    int m_nAllocated;
    T* m_pElements;

    void Allocate(int nSize);

    int IndexOf(const T& item) {
        for (int i = 0; i < m_nNum; ++i) {
            if (m_pElements[i] == item) {
                return i;
            }
        }
        return -1;
    }

    void Add(const T& item) {
        if (m_nNum > m_nAllocated) {
            g_pExoBase->m_pErrorHandler->AssertFailed(1916, "../commoninclude\\exobase.h", 0);
        }
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 16);
        }
        m_pElements[m_nNum] = item;
        m_nNum++;
    }
};

struct SGuiControlNode {
    int m_nDummy;
};

class CGuiListBox;

class CGuiControl {
public:
    int m_nPad0;
    SGuiControlNode m_Node;
    int m_nPad8[8];
    CGuiListBox* m_pParent;
    int m_nPad2C[3];
    unsigned int m_bBit0 : 1;
    unsigned int m_bBit1 : 1;
    unsigned int m_bBit2 : 1;
    unsigned int m_bBit3 : 1;
    unsigned int m_bBit4 : 1;
    unsigned int m_bBit5 : 1;
    unsigned int m_nPadBits : 26;
    int m_nPad3C[2];
    int m_nListIndex;
};

class CGuiNodeList {
public:
    void AddNode(SGuiControlNode* pNode);
};

class CGuiListBox {
public:
    int m_nPad0[316];
    CExoArrayList<CGuiControl*> m_aControls;
    CGuiNodeList m_NodeList;
    int m_nPad500[5];
    unsigned int m_bBit0 : 1;
    unsigned int m_bBit1 : 1;
    unsigned int m_bBit2 : 1;
    unsigned int m_nPadBits3 : 4;
    unsigned int m_bBit7 : 1;
    unsigned int m_nPadBits8 : 8;
    unsigned int m_bBit16 : 1;
    unsigned int m_nPadBits17 : 15;

    void ClearControls();
    void RecalculateLayout();
    void AddControls(CGuiControl** ppControls, int nCount, int bFlag0, int bFlag1, int bFlag5, int bCheckDuplicates);
};

void CGuiListBox::AddControls(CGuiControl** ppControls, int nCount, int bFlag0, int bFlag1, int bFlag5, int bCheckDuplicates) {
    int nItemIndex = 0;
    ClearControls();

    m_bBit0 = bFlag0;
    m_bBit1 = bFlag1;

    for (int i = 0; i < nCount; ++i) {
        CGuiControl* pCtrl = ppControls[i];
        if (bCheckDuplicates && m_aControls.IndexOf(pCtrl) != -1) {
            g_pExoBase->m_pErrorHandler->LogWarning(4382, ".\\cguicontrol.cpp", "CGuiListBox::AddControls - duplicate entry, pruning");
            continue;
        }
        pCtrl->m_pParent = this;
        pCtrl->m_nListIndex = nItemIndex;
        if (m_bBit16) {
            pCtrl->m_bBit2 = 0;
            pCtrl->m_bBit3 = 1;
            pCtrl->m_bBit4 = 0;
            pCtrl->m_bBit5 = 1;
        } else {
            pCtrl->m_bBit2 = 0;
            pCtrl->m_bBit4 = 1;
            pCtrl->m_bBit5 = 0;
        }
        nItemIndex++;
        m_aControls.Add(pCtrl);
        m_NodeList.AddNode(&pCtrl->m_Node);
    }

    m_bBit7 = bFlag5;
    m_bBit2 = 1;
    RecalculateLayout();
}
