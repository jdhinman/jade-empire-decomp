// Function: je_crt_005717b0
// Address:  0x005717b0 (524 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:15:54.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005717b0
/*
 * Notes:
 * CGuiOptionsPanel::UpdateScrollingHints() (from .\cpaneloptions.cpp) cycles three rotating visual hint slots stored in CGuiOptionsPanel::m_aHintSlots at offset +0x1C64 (a bounds-checked CExoArrayList of 0x1F0-byte CHintSlot elements with count at +0x1C64 and data pointer at +0x1C6C), tracking the current table row in m_nCurrentHintIndex at +0x2054.
 * 
 * For each slot i in [0, 3), it checks m_aHintSlots[i].m_anim.IsAnimating() (offset +0x54 within CHintSlot). When a slot finishes animating, it retrieves 2DA table 0x93 from g_pRules->m_p2daManager->Get2da(0x93) (asserting at .\cpaneloptions.cpp line 0xB8A if null) and constructs a stack-local EH-guarded CGuiString. It then queues two fade animations on the slot's animation widget via StartFade(): a fade-in from 0.0f to 1.0f (delay 0.05f, duration 1.0f, hold 1.0f, non-looping) followed by a fade-out from 1.0f to 0.0f (delay 0.05f, duration 1.0f, hold 14.0f, flag 1).
 * 
 * Next, it reads column 1 at row m_nCurrentHintIndex from the 2DA table (CTwoDimTable at +0x1C, vtable +0x0C), constructs a 16-byte CGuiResRef from that string, and applies the texture to the slot's image widget at +0xF0 via SetTextureSimple() (forwarding to SetTexture(&resRef, 0)). Finally, it increments m_nCurrentHintIndex and wraps it modulo CTwoDimTable::GetNumRows() (vtable +0x08).
 * 
 * Codegen note: Compiled with /G7 and /EHsc (sub esp, 0x20: 4 B loop index, 12 B CGuiString, 16 B CGuiResRef without char-array /GS padding). Using an inline SetTextureSimple(const CGuiResRef&) forwarding wrapper reproduces the exact edx/eax register assignment when loading m_pData and &resRef.
 */

#include "je_common.h"

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug; // +0x08
};

extern CExoBase* g_pExoBase;

struct CGuiString {
    char* m_pData;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    CGuiString();
    ~CGuiString();
};

struct CGuiResRef {
    uint32_t m_aData[4];

    CGuiResRef(const CGuiString& sName);
};

struct CTwoDimTable {
    virtual void Unused00();
    virtual void Unused04();
    virtual int GetNumRows(); // +0x08
    virtual void GetStringEntry(int nRow, int nCol, CGuiString* pOut); // +0x0C
};

struct CTwoDimArray {
    uint8_t m_pad00[0x1C];
    CTwoDimTable m_table; // +0x1C
};

struct C2DAManager {
    CTwoDimArray* Get2da(int nId);
};

struct CGameRules {
    C2DAManager* m_p2daManager; // +0x00
};

extern CGameRules* g_pRules;

struct CGuiAnimWidget {
    int IsAnimating();
    void StartFade(float fStartAlpha, float fEndAlpha, float fDelay, float fDuration, float fWait, int bLoop);
};

struct CGuiImageLabel {
    void SetTexture(const CGuiResRef* pResRef, int bFlag);
    __forceinline void SetTextureSimple(const CGuiResRef& r) { SetTexture(&r, 0); }
};

struct CHintSlot {
    uint8_t m_pad00[0x54];
    CGuiAnimWidget m_anim;  // +0x54
    uint8_t m_pad55[0x9B];
    CGuiImageLabel m_image; // +0xF0
    uint8_t m_padF1[0xFF];  // total 0x1F0
};

template <typename T>
struct CHintArray {
    int m_nNum;
    int m_nAllocated;
    T* m_pData;

    __forceinline T& operator[](int i) {
        if (i < 0 || i >= m_nNum) {
            g_pExoBase->m_pDebug->Assert(0x72B, "../commoninclude\\exobase.h", 0);
        }
        return m_pData[i];
    }
};

struct CGuiOptionsPanel {
    uint8_t m_pad00[0x1C64];
    CHintArray<CHintSlot> m_aHintSlots; // +0x1C64
    uint8_t m_pad1C70[0x3E4];
    int m_nCurrentHintIndex;            // +0x2054

    void UpdateScrollingHints();
};

void CGuiOptionsPanel::UpdateScrollingHints() {
    for (int i = 0; i < 3; ++i) {
        if (!m_aHintSlots[i].m_anim.IsAnimating()) {
            CTwoDimArray* p2da = g_pRules->m_p2daManager->Get2da(0x93);
            if (!p2da) {
                g_pExoBase->m_pDebug->Assert(0xB8A, ".\\cpaneloptions.cpp", 0);
            }

            CGuiString sEntry;
            m_aHintSlots[i].m_anim.StartFade(0.0f, 1.0f, 0.05f, 1.0f, 1.0f, 0);
            m_aHintSlots[i].m_anim.StartFade(1.0f, 0.0f, 0.05f, 1.0f, 14.0f, 1);

            p2da->m_table.GetStringEntry(m_nCurrentHintIndex, 1, &sEntry);
            CGuiResRef resRef(sEntry);
            m_aHintSlots[i].m_image.SetTextureSimple(resRef);

            ++m_nCurrentHintIndex;
            m_nCurrentHintIndex %= p2da->m_table.GetNumRows();
        }
    }
}
