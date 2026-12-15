// Function: je_crt_00640f50
// Address:  0x00640f50 (335 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:35:14.828Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00640f50
/*
 * Notes:
 * Role and Subsystem:
 * CResHelperTexture::SetResRef (Engine_Runtime_CRT.cpp) is the BioWare Aurora `CResHelper<CRes, 3>::SetResRef` instantiation for resource type 3 (texture/image resource), managing reference-counted resource attachment, cleanup of any previous resource, and optional automatic demand-loading via `g_pExoResMan`.
 * 
 * Parameters and Key Struct Offsets:
 * - `this` (`CResHelperTexture*`) in ECX; `const CResRefObj& cResRef` and `int32_t bAutoRequest` on stack (`ret 0x8`).
 * - `+0x04`: `int32_t m_bAutoRequest` (non-zero when `Demand()` was called on `m_pRes`).
 * - `+0x08`: `CRes* m_pRes` (size `0x4c` bytes, virtual destructor at vtable slot 0).
 * - `+0x0c`: `CResRefObj m_cResRef` (16-byte resource reference name).
 * - Global `g_pExoResMan` (`CExoResMan*`) provides `Free(CRes*)`, `GetResObject(const CResRefObj&, uint16_t)`, and `SetResObject(const CResRefObj&, uint16_t, CRes*)`.
 * 
 * Algorithm and Side Effects:
 * 1. Returns immediately if `cResRef == m_cResRef`.
 * 2. If `m_pRes != 0` and `m_cResRef != ""`, cancels any active auto-request (`m_pRes->CancelRequest()`), releases via `g_pExoResMan->Free(m_pRes)`, deletes `m_pRes` if `Free` returned 0, and clears `m_pRes = 0`.
 * 3. If `cResRef == ""`, clears `m_pRes = 0` and `m_cResRef = ""`, then returns.
 * 4. Looks up `pRes = g_pExoResMan->GetResObject(cResRef, 3)`; if not cached, allocates `new CRes()` (76 bytes), registers it via `SetResObject(cResRef, 3, pRes)`, and returns early if allocation failed.
 * 5. Stores `m_pRes = pRes`, sets `m_bAutoRequest = 1` and calls `pRes->Demand()` when `bAutoRequest != 0`, and assigns `m_cResRef = cResRef`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /EHsc` emits a 1-state SEH frame (`sub esp, 0x24`) protecting `new CRes()` and allocates two 16-byte return-value slots for `CResRefObj::operator=` returning by value, matching all 108/108 instructions cleanly.
 */

#include "je_common.h"

class CResRefObj {
public:
    char m_resRef[16];

    int32_t operator==(const CResRefObj& rhs) const;
    int32_t operator!=(const char* pStr) const;
    int32_t operator==(const char* pStr) const;
    CResRefObj operator=(const char* pStr);
    CResRefObj operator=(const CResRefObj& rhs);
};

class CRes {
public:
    virtual ~CRes();
    unsigned char m_pad04[0x48];

    CRes();
    void CancelRequest();
    void Demand();
};

class CExoResMan {
public:
    int32_t Free(CRes* pRes);
    CRes* GetResObject(const CResRefObj& cResRef, uint16_t nType);
    void SetResObject(const CResRefObj& cResRef, uint16_t nType, CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperTexture {
public:
    void* m_pVtable;
    int32_t m_bAutoRequest;
    CRes* m_pRes;
    CResRefObj m_cResRef;

    void SetResRef(const CResRefObj& cResRef, int32_t bAutoRequest);
};

void CResHelperTexture::SetResRef(const CResRefObj& cResRef, int32_t bAutoRequest) {
    if (cResRef == m_cResRef) {
        return;
    }

    if (m_pRes && m_cResRef != "") {
        if (m_bAutoRequest) {
            m_pRes->CancelRequest();
        }
        if (!g_pExoResMan->Free(m_pRes)) {
            delete m_pRes;
        }
        m_pRes = 0;
    }

    if (cResRef == "") {
        m_pRes = 0;
        m_cResRef = "";
        return;
    }

    CRes* pRes = g_pExoResMan->GetResObject(cResRef, 3);
    if (!pRes) {
        pRes = new CRes();
        g_pExoResMan->SetResObject(cResRef, 3, pRes);
        if (!pRes) {
            return;
        }
    }

    m_pRes = pRes;
    if (bAutoRequest) {
        m_bAutoRequest = 1;
        pRes->Demand();
    }
    m_cResRef = cResRef;
}
