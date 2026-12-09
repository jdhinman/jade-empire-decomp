// Function: je_crt_0053d060
// Address:  0x0053d060 (173 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T17:22:21.496Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0053d060
/*
 * Notes:
 * CGuiCharGenScreen::InitAttributeMeters calibrates the Body, Mind, and Spirit stat bars on the character creation screen based on the highest attribute total across all character presets.
 * 
 * Parameters & Key Offsets:
 * - `this` (`ECX`) points to `CGuiCharGenScreen`, which embeds three `0x22c`-byte `CGuiStatBar` controls at `+0x1b88` (`m_BodyMeter`), `+0x1db4` (`m_MindMeter`), and `+0x1fe0` (`m_SpiritMeter`), and a `CExoArrayList<SCharGenPreset*>` (`m_aPresets`) at `+0x40e4`.
 * - Each `SCharGenPreset` stores integer attributes `m_nBody` (`+0x38`), `m_nMind` (`+0x3c`), and `m_nSpirit` (`+0x40`).
 * - Each `CGuiStatBar` stores two flag bitfields at `+0x118` (`m_nLowerArrowFlags`) and `+0x1dc` (`m_nUpperArrowFlags`).
 * 
 * Algorithm & Side Effects:
 * - Loops over `m_aPresets[0..m_nNumElements-1]` using checked `CExoArrayList::operator[]` (asserting at `../commoninclude\exobase.h` line `0x72b`), tracking `nMaxTotal = max(nMaxTotal, Spirit + Mind + Body)`.
 * - Subtracts 4 from `nMaxTotal` in place and configures all three bars via `CGuiStatBar::SetMaxValue(nMaxTotal)`.
 * - Clears bit `0x20` (`&= ~0x20u`, hiding/disabling the adjustment caps) on both flag fields of all three meters.
 * 
 * Compiler Codegen:
 * - Modifying `nMaxTotal -= 4` in place yields `sub ebx, 0x4` and pushes `ebx` directly instead of introducing a separate `lea edi, [ebx-0x4]` temporary; MSVC hoists `0xffffffdf` into `eax` once before the six `and` stores.
 */

#include "je_common.h"

class CExoDebug {
public:
    void AssertFail(int nLine, const char* sFile, const char* sMessage);
};

class CExoBase {
public:
    unsigned char m_pad[8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nArraySize;
    T* m_pElements;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nNumElements) {
            g_pExoBase->m_pDebug->AssertFail(0x72b, "../commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct SCharGenPreset {
    unsigned char m_pad[0x38];
    int m_nBody;
    int m_nMind;
    int m_nSpirit;
};

class CGuiStatBar {
public:
    void SetMaxValue(int nMax);

    unsigned char m_padA[0x118];
    unsigned int m_nLowerArrowFlags;
    unsigned char m_padB[0xc0];
    unsigned int m_nUpperArrowFlags;
    unsigned char m_padC[0x4c];
};

class CGuiCharGenScreen {
public:
    void InitAttributeMeters();

    unsigned char m_padA[0x1b88];
    CGuiStatBar m_BodyMeter;
    CGuiStatBar m_MindMeter;
    CGuiStatBar m_SpiritMeter;
    unsigned char m_padB[0x1ed8];
    CExoArrayList<SCharGenPreset*> m_aPresets;
};

void CGuiCharGenScreen::InitAttributeMeters() {
    int nMaxTotal = 0;
    int nCount = m_aPresets.m_nNumElements;
    for (int i = 0; i < nCount; ++i) {
        SCharGenPreset* pPreset = m_aPresets[i];
        int nTotal = pPreset->m_nSpirit + pPreset->m_nMind + pPreset->m_nBody;
        if (nMaxTotal < nTotal) {
            nMaxTotal = nTotal;
        }
    }

    nMaxTotal -= 4;
    m_BodyMeter.SetMaxValue(nMaxTotal);
    m_MindMeter.SetMaxValue(nMaxTotal);
    m_SpiritMeter.SetMaxValue(nMaxTotal);

    m_BodyMeter.m_nLowerArrowFlags &= ~0x20u;
    m_BodyMeter.m_nUpperArrowFlags &= ~0x20u;
    m_MindMeter.m_nLowerArrowFlags &= ~0x20u;
    m_MindMeter.m_nUpperArrowFlags &= ~0x20u;
    m_SpiritMeter.m_nLowerArrowFlags &= ~0x20u;
    m_SpiritMeter.m_nUpperArrowFlags &= ~0x20u;
}
