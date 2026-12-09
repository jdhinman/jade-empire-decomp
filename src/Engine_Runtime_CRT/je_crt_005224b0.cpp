// Function: je_crt_005224b0
// Address:  0x005224b0 (204 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:27:29.494Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005224b0
/*
 * Notes:
 * CGuiControlContainer::SetDisabled (0x005224b0, 204 bytes) toggles the disabled state bitfield on a GUI container control and propagates the corresponding state bitfields to every child control in its child array.
 * 
 * Parameters & Key Offsets:
 * - Takes int bDisabled (0 = enable, 1 = disable).
 * - CGuiControlContainer embeds CExoArrayList<CGuiChildControl*> m_aChildren at +0x4f0 (m_nNum at +0x4f0, m_pElement at +0x4f8) and stores bit 16 (0x10000, byte +0x516 bit 0) of the 32-bit flag word at +0x514 as m_bDisabled.
 * - Each CGuiChildControl stores a 32-bit bitfield word at +0x38 containing m_bDirty (bit 2, 0x04), m_bLocked (bit 3, 0x08), m_bEnabled (bit 4, 0x10), and m_bDisabled (bit 5, 0x20).
 * - CExoArrayList::operator[] asserts via g_pExoBase->m_pDebug (+0x08)->WriteAssert(0x72b, "../commoninclude\\exobase.h", 0) (0x006531f0) on out-of-bounds indices.
 * 
 * Algorithm & Side Effects:
 * 1. Returns immediately if `bDisabled == (int)m_bDisabled`.
 * 2. Caches `nCount = m_aChildren.m_nNum` and loops `i = 0 .. nCount - 1`:
 *    - When disabling: clears m_bDirty and m_bEnabled (`and 0xffffffeb`), sets m_bLocked and m_bDisabled (`or 0x28`).
 *    - When enabling: clears m_bDirty and m_bDisabled (`and 0xffffffdb`), sets m_bEnabled (`or 0x10`).
 * 3. Writes `m_bDisabled = bDisabled` into bit 16 of the container's +0x514 flag word.
 * 
 * Codegen Notes:
 * Using 1-bit uint32_t bitfields reproduces the byte-aligned bit-16 read (`mov al, [edi+0x516]; and eax, 1`), the `shl/xor/and/xor` bitfield write, and the coalesced `and`/`or` masks in both loop branches under `/G7`.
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
};

struct CGuiChildControl {
    uint8_t m_pad00[0x38];
    uint32_t m_bPad0 : 1;
    uint32_t m_bPad1 : 1;
    uint32_t m_bDirty : 1;      // bit 2 (0x04)
    uint32_t m_bLocked : 1;     // bit 3 (0x08)
    uint32_t m_bEnabled : 1;    // bit 4 (0x10)
    uint32_t m_bDisabled : 1;   // bit 5 (0x20)
};

class CGuiControlContainer {
public:
    uint8_t m_pad00[0x4F0];
    CExoArrayList<CGuiChildControl*> m_aChildren; // +0x4F0
    uint8_t m_pad4FC[0x18];
    uint32_t m_nFlagsLow : 16;                    // +0x514 bits 0..15
    uint32_t m_bDisabled : 1;                     // +0x514 bit 16 (0x10000)

    void SetDisabled(int bDisabled);
};

void CGuiControlContainer::SetDisabled(int bDisabled) {
    if (bDisabled == (int)m_bDisabled) {
        return;
    }

    int nCount = m_aChildren.m_nNum;
    for (int i = 0; i < nCount; ++i) {
        if (bDisabled) {
            CGuiChildControl* pChild = m_aChildren[i];
            pChild->m_bDirty = 0;
            pChild->m_bLocked = 1;
            pChild->m_bEnabled = 0;
            pChild->m_bDisabled = 1;
        } else {
            CGuiChildControl* pChild = m_aChildren[i];
            pChild->m_bDirty = 0;
            pChild->m_bEnabled = 1;
            pChild->m_bDisabled = 0;
        }
    }

    m_bDisabled = bDisabled;
}
