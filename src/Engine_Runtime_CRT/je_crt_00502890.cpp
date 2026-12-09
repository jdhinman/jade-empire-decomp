// Function: je_crt_00502890
// Address:  0x00502890 (889 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T16:23:04.882Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00502890
/*
 * Notes:
 * CVisualEffect::GetAnimationDurationMs (0x00502890, 889 bytes) computes the maximum animation duration (in milliseconds) across all model slots attached to a Jade Empire visual effect instance.
 * 
 * Parameters & Data Layout:
 * - __thiscall on CVisualEffect (0 stack args, returns int milliseconds):
 *   - m_aSlots (+0x00): CExoArrayList<CEffectModelSlot*> (m_nCount at +0x00, m_nAlloc at +0x04, m_pElements at +0x08). Each CEffectModelSlot holds a CAuroraModel* at +0x00 whose vtable slot +0x24 is GetAnimTimeRange(const char* szAnimName, float* pfStart, float* pfEnd).
 *   - m_nMode (+0x14): int selecting which animation clip name to query (2 or 3 = "impact", 4 = "duration", 5 = custom m_sAnimName).
 *   - m_sAnimName (+0x44): Aurora string (CStr() at 0x653f10) naming the custom animation clip when m_nMode == 5.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes fMaxDuration = 0.0f.
 * 2. Iterates i = 0 .. m_aSlots.m_nCount - 1:
 *    - Initializes fEnd = 0.0f and fStart = 0.0f.
 *    - Switches on m_nMode (4-entry jump table at 0x5029f0 covering cases 2..5 via add ecx, -2; cmp ecx, 3):
 *      - Cases 2 and 3 query "impact" on m_aSlots[i]->m_pModel->GetAnimTimeRange.
 *      - Case 4 queries "duration".
 *      - Case 5 queries m_sAnimName.CStr().
 *      - Other modes leave fEnd at 0.0f.
 *    - Updates fMaxDuration = fEnd whenever fEnd > fMaxDuration.
 * 3. Scales fMaxDuration by 1000.0f and truncates to int milliseconds.
 * 
 * Compiler & ABI Details:
 * - Compiled with MSVC 7.1 /O2; local frame is 0x0c bytes (fEnd, fStart, fMaxDuration).
 * - Inline CExoArrayList::operator[] emits the bounds check and exobase.h line 0x72b assertion report (0x6531f0) in all three switch branches.
 * - Truncation to int emits the inline x87 fnstcw / or ah, 0x0c / fldcw / fistp / fldcw sequence directly in the epilogue.
 */

#include "je_common.h"

struct CAssertLog {
    void Report(int nLine, const char* szFile, const char* szMsg);
};

struct CLogSystem {
    uint8_t m_pad00[0x8];
    CAssertLog* m_pAssert;
};

extern CLogSystem* g_pLogSystem;

template <typename T>
struct CExoArrayList {
    int m_nCount;
    int m_nAlloc;
    T* m_pElements;

    inline T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pLogSystem->m_pAssert->Report(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pElements[nIndex];
    }
};

struct CAurString {
    const char* CStr();
};

class CAuroraModel {
public:
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0c() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1c() = 0;
    virtual void VFunc20() = 0;
    virtual void GetAnimTimeRange(const char* szAnimName, float* pfStart, float* pfEnd) = 0;
};

struct CEffectModelSlot {
    CAuroraModel* m_pModel;
};

class CVisualEffect {
public:
    CExoArrayList<CEffectModelSlot*> m_aSlots;
    uint8_t m_pad0c[0x8];
    int m_nMode;
    uint8_t m_pad18[0x2c];
    CAurString m_sAnimName;

    int GetAnimationDurationMs();
};

int CVisualEffect::GetAnimationDurationMs() {
    float fMaxDuration = 0.0f;
    for (int i = 0; i < m_aSlots.m_nCount; ++i) {
        float fEnd = 0.0f;
        float fStart = 0.0f;
        switch (m_nMode) {
        case 2:
        case 3:
            m_aSlots[i]->m_pModel->GetAnimTimeRange("impact", &fStart, &fEnd);
            break;
        case 4:
            m_aSlots[i]->m_pModel->GetAnimTimeRange("duration", &fStart, &fEnd);
            break;
        case 5:
            m_aSlots[i]->m_pModel->GetAnimTimeRange(m_sAnimName.CStr(), &fStart, &fEnd);
            break;
        }
        if (fEnd > fMaxDuration) {
            fMaxDuration = fEnd;
        }
    }
    return (int)(fMaxDuration * 1000.0f);
}
