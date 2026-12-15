// Function: je_res_0064ff80
// Address:  0x0064ff80 (96 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T03:18:47.601Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064ff80
/*
 * Notes:
 * CResHelper::'scalar deleting destructor' (VA 0x0064ff80, 96 bytes, Resource_Scripting.cpp) is the MSVC compiler-generated virtual scalar deleting destructor (vtable 0x0070f72c, slot 0) for CResHelper, the BioWare Aurora Engine resource handle wrapper managing a CRes* lifetime against the global CExoResMan singleton.
 * 
 * Object layout and parameters:
 * - this (ECX): CResHelper* instance:
 *   - +0x00: vtable pointer (reset to 0x0070f72c on destructor entry)
 *   - +0x04: int m_bAutoRequest (non-zero when an outstanding resource demand/request must be cancelled on teardown)
 *   - +0x08: CRes* m_pRes (managed resource pointer)
 * - __flags ([esp+0x4] on entry, callee-cleaned via ret 0x4): MSVC deleting-destructor flag bitmask; bit 0 (0x1) indicates operator delete(this) should be invoked after destruction.
 * - g_pExoResMan (at 0x0076ad7c): global CExoResMan* singleton.
 * 
 * Algorithm and side effects:
 * 1. Restores the CResHelper vtable pointer at [this+0x00] and checks m_pRes (+0x08) != NULL.
 * 2. If m_pRes is non-null and m_bAutoRequest (+0x04) is non-zero, calls CRes::CancelRequest (VA 0x00657890) on m_pRes and clears m_bAutoRequest to 0.
 * 3. Calls g_pExoResMan->Free(m_pRes) (VA 0x00657dd0). If Free returns 0 (indicating the resource is not owned/cached by CExoResMan and must be destroyed directly), deletes m_pRes through its virtual deleting destructor (vtable slot 0 with flag 1) and zeroes m_pRes.
 * 4. Tests (__flags & 1); if set, calls operator delete(this) (VA 0x006b2306). Returns this in EAX.
 * 
 * Compiler codegen notes (MSVC .NET 2003 /O2):
 * - Defining CResHelper::~CResHelper() out-of-line in the same TU causes MSVC to inline the full destructor body directly into the generated scalar deleting destructor thunk, scheduling the initial load of m_pRes into ecx ahead of the vtable store [esi] = vftable.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
};

class CExoResMan {
public:
    int Free(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelper {
public:
    int m_bAutoRequest;
    CRes* m_pRes;

    CResHelper();
    virtual ~CResHelper();
};

CResHelper::CResHelper() : m_bAutoRequest(0), m_pRes(0) {}

CResHelper::~CResHelper()
{
    if (m_pRes != 0) {
        if (m_bAutoRequest != 0) {
            m_pRes->CancelRequest();
            m_bAutoRequest = 0;
        }
        if (!g_pExoResMan->Free(m_pRes)) {
            if (m_pRes != 0) {
                delete m_pRes;
            }
            m_pRes = 0;
        }
    }
}
