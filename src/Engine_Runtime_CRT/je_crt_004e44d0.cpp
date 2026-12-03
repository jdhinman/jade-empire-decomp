// Function: je_crt_004e44d0
// Address:  0x004e44d0 (132 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:59:11.795Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e44d0
/*
 * Notes:
 * Purpose: RuntimeTarget::sub_004e44d0 (Engine_Runtime_CRT.cpp, 132 bytes) performs a synchronous opcode 0x47 query against a global service singleton using the receiver's 32-bit handle at offset +0x08 and a temporary 12-byte string/key object constructed from a literal, executes the returned task object, and returns true iff the signed 32-bit output count is strictly positive (> 0). Struct offsets: RuntimeTarget::m_handle sits at +0x08; ServiceHolder::m_service sits at +0x00 (double indirection via global pointer g_pServiceHolder->m_service); local QueryKey occupies 12 bytes at -0x18 (esp+0x08 after push esi) and signed int32_t result occupies 4 bytes at -0x1c (esp+0x04), yielding the exact 0x10-byte local stack frame beneath the 0x0c-byte MSVC /EHsc frame (total add esp, 0x1c). ABI & codegen rationale: This is a __thiscall member function taking zero stack arguments and returning bool in AL via xor eax,eax / cmp / setg al. Scoping QueryKey inside an inner block ensures its destructor (je_render_005a1a50) executes with EH state reset to -1 before evaluating result > 0, avoiding a saved EBX temporary across the destructor call. Caching m_handle in a local before constructing QueryKey causes MSVC 13.10.3077 to hoist mov esi, [ecx+0x8] before the constructor call, and binding g_pServiceHolder->m_service into a local preserves the exact mov eax, ds:<addr>; mov ecx, [eax] schedule prior to argument setup. Edge cases: Because result is zero-initialized before the query and compared as a signed 32-bit integer (setg), negative or zero output values (including error codes or unmodified output) cleanly return false; if QueryKey construction throws, the EH state remains -1 so the destructor is skipped, whereas exceptions during CreateQuery or Execute unwind QueryKey under EH state 0.
 */

#include "je_common.h"

struct QueryKey {
    uint32_t m_a;
    uint32_t m_b;
    uint32_t m_c;
    QueryKey(const char* name);
    ~QueryKey();
};

struct QueryTask {
    void Execute();
};

struct QueryService {
    QueryTask* CreateQuery(int32_t op, uint32_t id, QueryKey* key, int32_t* outCount);
};

struct ServiceHolder {
    QueryService* m_service;
};

extern ServiceHolder* g_pServiceHolder;

struct RuntimeTarget {
    uint32_t m_pad0;
    uint32_t m_pad4;
    uint32_t m_handle;
    bool sub_004e44d0();
};

bool RuntimeTarget::sub_004e44d0() {
    uint32_t handle = m_handle;
    int32_t result = 0;
    {
        QueryKey key("query");
        QueryService* svc = g_pServiceHolder->m_service;
        svc->CreateQuery(0x47, handle, &key, &result)->Execute();
    }
    return result > 0;
}
