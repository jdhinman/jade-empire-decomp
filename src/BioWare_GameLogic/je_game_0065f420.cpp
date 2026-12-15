// Function: je_game_0065f420
// Address:  0x0065f420 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:38:11.204Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0065f420
/*
 * Notes:
 * Role and Subsystem:
 * CResHelperResource::SetResRef (BioWare_GameLogic.cpp) is the BioWare Aurora `CResHelper<CResResource, 0xbbc>::SetResRef` instantiation for resource type `0xbbc` (3004), managing reference-counted resource attachment, release of any previously bound resource, and optional automatic demand-loading through `g_pExoResMan`.
 * 
 * Parameters and Key Struct Offsets:
 * - `this` (`CResHelperResource*`) in ECX; `const CResRefObj& cResRef` and `int32_t bAutoRequest` on stack (`ret 0x8`).
 * - `+0x04`: `int32_t m_bAutoRequest` (non-zero when `Demand()` has been called on `m_pRes`).
 * - `+0x08`: `CResResource* m_pRes` (size `0x34` / 52 bytes, virtual destructor at vtable slot 0).
 * - `+0x0c`: `CResRefObj m_cResRef` (16-byte resource reference name).
 * - Global `g_pExoResMan` (`CExoResMan*`) exposes `Free(CResResource*)`, `GetResObject(const CResRefObj&, uint16_t)`, and `SetResObject(const CResRefObj&, uint16_t, CResResource*)`.
 * 
 * Algorithm and Side Effects:
 * 1. Returns early if `cResRef == m_cResRef`.
 * 2. If `m_pRes != 0` and `m_cResRef != ""`, cancels any active auto-request (`m_pRes->CancelRequest()`), calls `g_pExoResMan->Free(m_pRes)`, deletes `m_pRes` if `Free` returned 0, and clears `m_pRes = 0`.
 * 3. If `cResRef == ""`, clears `m_pRes = 0` and assigns `m_cResRef = ""`, then returns.
 * 4. Queries `pRes = g_pExoResMan->GetResObject(cResRef, 0xbbc)`; if absent, allocates `new CResResource()` (52 bytes), registers it via `SetResObject(cResRef, 0xbbc, pRes)`, and returns early if allocation failed.
 * 5. Assigns `m_pRes = pRes`, sets `m_bAutoRequest = 1` and invokes `pRes->Demand()` when `bAutoRequest != 0`, and updates `m_cResRef = cResRef`.
 * 
 * Compiler Codegen Notes:
 * MSVC 7.1 `/O2 /EHsc /G7` emits a 1-state SEH frame (`sub esp, 0x24`) protecting `new CResResource()` and two 16-byte value-return slots for `CResRefObj::operator=`, matching all 105/105 instructions cleanly.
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

class CResResource {
public:
    virtual ~CResResource();
    unsigned char m_pad04[0x30];

    CResResource();
    void CancelRequest();
    void Demand();
};

class CExoResMan {
public:
    int32_t Free(CResResource* pRes);
    CResResource* GetResObject(const CResRefObj& cResRef, uint16_t nType);
    void SetResObject(const CResRefObj& cResRef, uint16_t nType, CResResource* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperResource {
public:
    void* m_pVtable;
    int32_t m_bAutoRequest;
    CResResource* m_pRes;
    CResRefObj m_cResRef;

    void SetResRef(const CResRefObj& cResRef, int32_t bAutoRequest);
};

void CResHelperResource::SetResRef(const CResRefObj& cResRef, int32_t bAutoRequest) {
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

    CResResource* pRes = g_pExoResMan->GetResObject(cResRef, 0xbbc);
    if (!pRes) {
        pRes = new CResResource();
        g_pExoResMan->SetResObject(cResRef, 0xbbc, pRes);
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
