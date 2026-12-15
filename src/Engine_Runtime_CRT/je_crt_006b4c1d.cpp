// Function: je_crt_006b4c1d
// Address:  0x006b4c1d (21 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T00:41:30.073Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_006b4c1d
/*
 * Notes:
 * CRuntimeTypeInfo::~CRuntimeTypeInfo (Engine_Runtime_CRT.cpp, VA 0x006B4C1D) is the CRT virtual destructor (__thiscall, 0 stack args, void return) corresponding to MSVC's statically linked runtime `type_info::~type_info()` implementation in LIBCMT.
 * 
 * Layout and behavior:
 * - `this` (ECX): pointer to the polymorphic runtime type_info object.
 * - `+0x00`: vtable pointer, restored to `type_info::`vftable (VA 0x007375C8) at destructor entry per standard C++ virtual destructor semantics.
 * - `+0x04` (m_pData): cached demangled type-name string pointer allocated lazily on demand.
 * 
 * Algorithm and side effects: restores the class vtable pointer at `[this+0x00]`, loads `m_pData` from `[this+0x04]`, and if non-null, calls the CRT heap deallocator (VA 0x006B450D, `free`) to release the cached string buffer. Invoked by the compiler-generated scalar deleting destructor at VA 0x006B4C32.
 * 
 * Edge cases and invariants: null `m_pData` short-circuits directly to `ret` without invoking `free`, making destruction safe when the demangled name was never queried.
 * 
 * Compiler codegen notes (MSVC 7.1 /O2): `ecx` is reused directly to hold `m_pData` after the vtable store, and the single 4-byte `__cdecl` argument cleanup after `call` compiles to `pop ecx` (1 byte) rather than `add esp, 4`, yielding the exact 21-byte, 8-instruction sequence.
 */

#include "je_common.h"

extern "C" void free(void* pBlock);

class CRuntimeTypeInfo {
public:
    void* m_pData;

    virtual ~CRuntimeTypeInfo();
};

CRuntimeTypeInfo::~CRuntimeTypeInfo() {
    if (m_pData != 0) {
        free(m_pData);
    }
}
