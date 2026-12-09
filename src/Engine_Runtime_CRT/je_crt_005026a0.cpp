// Function: je_crt_005026a0
// Address:  0x005026a0 (187 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T18:25:48.332Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005026a0
/*
 * Notes:
 * Triggers the configured visual-effect animation (`"impact"`, `"duration"`, or a custom `CExoString` animation name) on every model entry owned by a visual effect controller.
 * 
 * Subsystem & Role:
 * Part of the Aurora visual effects (VFX) playback subsystem (`CVisualEffectController::TriggerEffectAnimations`). Iterates over all attached model instances and dispatches the appropriate virtual animation call (`PlayAnimation`, vtable `+0x18`) based on the effect's animation mode enum.
 * 
 * Parameters & Struct Offsets:
 * - `this`: `CVisualEffectController*` containing:
 *   - `+0x00`: `CExoArrayList<SVisualEffectModelEntry*>` (`+0x00` count, `+0x04` capacity, `+0x08` data pointer; each entry has `IVisualEffectModel* m_pModel` at `+0x00`)
 *   - `+0x14`: `int m_nAnimMode` (`2` = impact, `4` = duration, `5` = custom)
 *   - `+0x44`: `CExoString m_sCustomAnimName` (with `CStr()` at `0x653f10`)
 * 
 * Algorithm & Side Effects:
 * 1. Loops `i` from `0` to `m_aModelEntries.m_nCount - 1`.
 * 2. Retrieves `pEntry = m_aModelEntries[i]` (performing bounds check with BioWare debug assertion at `exobase.h:0x72b`).
 * 3. Switches on `m_nAnimMode`:
 *    - `2`: calls `PlayAnimation("impact", 1.0f, 0x41, 0, -1.0f, 0)`.
 *    - `4`: calls `PlayAnimation("duration", 1.0f, 0x40, 0, -1.0f, 0)`.
 *    - `5`: calls `PlayAnimation(m_sCustomAnimName.CStr(), 1.0f, 0x41, 0, -1.0f, 0)`.
 *    - Other values perform no animation call.
 * 
 * Edge Cases & Invariants:
 * - Empty model arrays (`m_nCount <= 0`) exit immediately without touching callee-saved `ebp`/`esi`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 lowers the 3-case `switch` into chained `sub eax, 2; je; sub eax, 2; je; sub eax, 1; jne` checks and caches `m_nCount` across the loop boundary while reloading it before each increment check.
 */

struct CExoDebugAssert {
    void FailAssert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoBaseGlobals {
    unsigned char m_pad00[0x8];
    CExoDebugAssert* m_pDebug;
};

extern CExoBaseGlobals* g_pExoBase;

struct CExoStringStub {
    char* m_sString;
    unsigned int m_nBufferLength;

    const char* CStr();
};

struct IVisualEffectModel {
    virtual void V00() = 0; virtual void V04() = 0; virtual void V08() = 0; virtual void V0C() = 0;
    virtual void V10() = 0; virtual void V14() = 0;
    virtual void PlayAnimation(const char* szAnim, float fSpeed, int nFlags, int nArg4, float fBlend, int nArg6) = 0;
};

struct SVisualEffectModelEntry {
    IVisualEffectModel* m_pModel;
};

template <typename T>
struct CExoCheckedArray {
    int m_nCount;
    int m_nCapacity;
    T* m_pData;

    T& operator[](int nIndex) {
        if (nIndex < 0 || nIndex >= m_nCount) {
            g_pExoBase->m_pDebug->FailAssert(0x72b, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
        }
        return m_pData[nIndex];
    }
};

class CVisualEffectController {
public:
    CExoCheckedArray<SVisualEffectModelEntry*> m_aModelEntries;
    unsigned char m_pad0C[0x8];
    int m_nAnimMode;
    unsigned char m_pad18[0x2c];
    CExoStringStub m_sCustomAnimName;

    void TriggerEffectAnimations();
};

void CVisualEffectController::TriggerEffectAnimations() {
    for (int i = 0; i < m_aModelEntries.m_nCount; ++i) {
        SVisualEffectModelEntry* pEntry = m_aModelEntries[i];
        switch (m_nAnimMode) {
        case 2:
            pEntry->m_pModel->PlayAnimation("impact", 1.0f, 0x41, 0, -1.0f, 0);
            break;
        case 4:
            pEntry->m_pModel->PlayAnimation("duration", 1.0f, 0x40, 0, -1.0f, 0);
            break;
        case 5:
            pEntry->m_pModel->PlayAnimation(m_sCustomAnimName.CStr(), 1.0f, 0x41, 0, -1.0f, 0);
            break;
        }
    }
}
