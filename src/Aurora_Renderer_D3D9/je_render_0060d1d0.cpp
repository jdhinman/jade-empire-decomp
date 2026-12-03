// Function: je_render_0060d1d0
// Address:  0x0060d1d0 (280 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T12:52:59.329Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0060d1d0
/*
 * Notes:
 * ### Overview
 * `sub_0060d1d0` (`CRenderer::ReleaseTarget`) safely tears down a renderer target object (`CTarget*`) while guarding against re-entrant destruction of `this` during a virtual notification callback.
 * 
 * ### Execution Flow
 * 1. **Weak-Reference Guard (`CGuard`):** Registers `&guard` into `this->m_guards` (`CExoArrayList<CGuard*>` at offset `+0x04`, doubling capacity from initial `8` via `sub_0041fe86`). If `this` is destroyed during the callback below, its destructor clears `guard.m_pObj` to `NULL`.
 * 2. **Callback Notification:** If `pTarget->m_p0C` is non-null, formats the string at `pTarget->m_p0C + 0x08` into a 64-byte `/GS`-protected stack buffer (`sub_005d5030`) and dispatches virtual slot `+0x22C` (`VFunc22C(szBuf, 0)`).
 * 3. **Conditional Subobject Cleanup:** If `guard.m_pObj` is still non-null (confirming `this` survived the callback) and `bFlag != 0`, checks `this->m_p274`: if `m_p274->m_p0C == pTarget`, nulls `m_p274->m_p0C`, deletes `m_p274` via its virtual destructor, and nulls `this->m_p274`.
 * 4. **Final Release:** Calls `__cdecl` `sub_0060c6c0(pTarget)` and unregisters `guard` from `m_pObj->m_guards` (`sub_0042157e`).
 * 
 * ### Modding Notes
 * - The 64-byte stack buffer caps formatted target names at 63 characters; longer names are truncated by `sub_005d5030`.
 */

#include "je_common.h"

struct CTargetName {
    uint8_t m_pad00[0x08];
    char m_szName[1];
};

struct CTarget {
    uint8_t m_pad00[0x0c];
    CTargetName* m_p0C;
};

class CSub274 {
public:
    uint8_t m_pad04[0x08];
    CTarget* m_p0C;
    virtual ~CSub274();
};

class CRenderer;

struct CGuard {
    CRenderer* m_pObj;
    CGuard(CRenderer* pObj);
    ~CGuard();
};

struct CGuardList {
    CGuard** m_pData;
    int32_t m_nNum;
    int32_t m_nAlloc;

    void Allocate(int32_t nCap);
    void Add(CGuard* pItem) {
        if (m_nNum == m_nAlloc) {
            Allocate(m_nAlloc ? m_nAlloc * 2 : 8);
        }
        m_pData[m_nNum++] = pItem;
    }
    void Remove(CGuard* const& pItem) throw();
};

extern "C" void FormatBuf(char* dst, int32_t nMax, const char* fmt, const char* src);
extern "C" void FreeTarget(CTarget* pTarget);

#define V8(p) virtual void V_##p##_0(); virtual void V_##p##_1(); virtual void V_##p##_2(); virtual void V_##p##_3(); virtual void V_##p##_4(); virtual void V_##p##_5(); virtual void V_##p##_6(); virtual void V_##p##_7();

class CRenderer {
public:
    CGuardList m_guards;
    uint8_t m_pad10[0x264];
    CSub274* m_p274;

    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6) V8(7)
    V8(8) V8(9) V8(10) V8(11) V8(12) V8(13) V8(14) V8(15)
    V8(16)
    virtual void V_136();
    virtual void V_137();
    virtual void V_138();
    virtual void VFunc22C(const char* szMsg, int32_t nArg);

    void ReleaseTarget(CTarget* pTarget, uint8_t bFlag);
};

inline CGuard::CGuard(CRenderer* pObj) : m_pObj(pObj) {
    if (m_pObj) {
        m_pObj->m_guards.Add(this);
    }
}

inline CGuard::~CGuard() {
    if (m_pObj) {
        m_pObj->m_guards.Remove(this);
    }
}

void CRenderer::ReleaseTarget(CTarget* pTarget, uint8_t bFlag) {
    CGuard guard(this);
    if (pTarget->m_p0C) {
        char szBuf[0x40];
        FormatBuf(szBuf, 0x40, "%s", pTarget->m_p0C->m_szName);
        VFunc22C(szBuf, 0);
    }
    if (guard.m_pObj && bFlag) {
        if (m_p274 && m_p274->m_p0C == pTarget) {
            m_p274->m_p0C = 0;
            if (m_p274) {
                delete m_p274;
            }
            m_p274 = 0;
        }
    }
    FreeTarget(pTarget);
}
