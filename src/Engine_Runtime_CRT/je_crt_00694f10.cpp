// Function: je_crt_00694f10
// Address:  0x00694f10 (76 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:58:31.268Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00694f10
/*
 * Notes:
 * CResHelperBase::~CResHelperBase() is the virtual destructor for an Aurora Engine CResHelper template instantiation that manages the lifetime and asynchronous request state of a CRes resource object through the global resource manager g_pExoResMan.
 * 
 * Parameters and object layout (this in ECX, __thiscall, no stack arguments):
 * - [this + 0x00]: vtable pointer, restored to the class vtable on destructor entry.
 * - [this + 0x04]: m_bAutoRequest (int/BOOL), non-zero when this helper currently holds an active asynchronous request on m_pRes.
 * - [this + 0x08]: m_pRes (CRes*), pointer to the managed resource object (may be NULL).
 * - Global g_pExoResMan: singleton CExoResMan* used to track and release shared CRes instances.
 * 
 * Algorithm and side effects:
 * 1. Restores the object's vtable pointer and checks whether m_pRes is non-null; if NULL, returns immediately.
 * 2. If m_bAutoRequest is non-zero, calls m_pRes->CancelRequest() (which notifies g_pExoResMan to drop the pending request) and clears m_bAutoRequest to 0.
 * 3. Calls g_pExoResMan->ReleaseResObjectIfNotUsed(m_pRes). If the resource manager reports that the resource is no longer referenced (returns 0), deletes m_pRes via its virtual scalar deleting destructor (vtable slot 0 with flag 1) and sets m_pRes to NULL.
 * 
 * Edge cases and codegen notes:
 * - Safe when m_pRes is NULL or when m_bAutoRequest is 0. If the resource is still referenced elsewhere, ReleaseResObjectIfNotUsed returns non-zero and m_pRes is left owned by the resource manager rather than deleted.
 * - Under MSVC 7.1 (/O2 /Oy), ESI preserves this across the calls; the compiler loads m_pRes into ECX before storing the vtable pointer so ECX is already prepared for the conditional CancelRequest() call, and emits the standard null-guarded scalar deleting destructor sequence for delete m_pRes.
 */

#include "je_common.h"

class CRes {
public:
    virtual ~CRes();
    void CancelRequest();
};

class CExoResMan {
public:
    int ReleaseResObjectIfNotUsed(CRes* pRes);
};

extern CExoResMan* g_pExoResMan;

class CResHelperBase {
public:
    virtual ~CResHelperBase();

    int m_bAutoRequest;
    CRes* m_pRes;
};

CResHelperBase::~CResHelperBase() {
    if (m_pRes) {
        if (m_bAutoRequest) {
            m_pRes->CancelRequest();
            m_bAutoRequest = 0;
        }
        if (!g_pExoResMan->ReleaseResObjectIfNotUsed(m_pRes)) {
            delete m_pRes;
            m_pRes = 0;
        }
    }
}
