// Function: je_crt_00643dc0
// Address:  0x00643dc0 (50 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:10:43.883Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00643dc0
/*
 * Notes:
 * Function Role & Subsystem:
 * CRenderLogicError::~CRenderLogicError is the destructor of a `std::logic_error`-layout C++ standard exception subclass (inheriting from `std::exception` / `CBaseException` and holding a Dinkumware MSVC 7.1 small-string-optimized `std::string` message member at offset `+0x0C`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (ECX, `__thiscall`, 0 stack args): Pointer to the `CRenderLogicError` exception object.
 * - `this + 0x00`: Virtual table pointer (`vptr`), reset to `CRenderLogicError`'s vtable (`0x73be64`) at destructor entry.
 * - `this + 0x04..+0x0B`: Base `CBaseException` (`std::exception`) fields (`m_pMessage`, `m_bDoFree`).
 * - `this + 0x0C..+0x27`: Embedded 28-byte Dinkumware SSO string (`CSmallString`):
 *   - `+0x10`: 16-byte inline buffer `m_szInline[16]` / heap pointer `m_pHeap` union.
 *   - `+0x20`: `m_nLength` (`size_t`).
 *   - `+0x24`: `m_nCapacity` (`size_t`, SSO threshold `0x10` = 16).
 * 
 * Algorithm & Side Effects:
 * 1. Restores the object's vtable pointer to `CRenderLogicError`.
 * 2. Destroys the embedded SSO string: if `m_nCapacity >= 0x10`, frees `m_storage.m_pHeap` via `::operator delete`; then resets `m_nCapacity = 0xF`, `m_nLength = 0`, and `m_storage.m_szInline[0] = '\0'`.
 * 3. Tail-calls the base class destructor `CBaseException::~CBaseException()` (`std::exception::~exception`).
 * 
 * Edge Cases & Invariants:
 * Strings with capacity `< 16` reside in the inline 16-byte buffer and bypass `operator delete`, preventing invalid frees on short exception messages. Marked `throw()` so destructor unwinding does not throw.
 * 
 * Compiler Codegen Details:
 * Compiled with MSVC .NET 2003 `/O2 /Oy /EHsc` (`__thiscall`). Declaring the destructors `throw()` suppresses SEH frame setup (`fs:[0]`), allows `~CSmallString()` to inline completely, and enables MSVC to tail-call `~CBaseException()` via `mov ecx, esi; pop esi; jmp ~CBaseException`.
 */

#include "je_common.h"

class CBaseException {
public:
    virtual ~CBaseException() throw();
    uint32_t m_pMessage;
    uint32_t m_bDoFree;
};

struct CSmallString {
    uint32_t m_nAllocator;
    union {
        char m_szInline[16];
        char* m_pHeap;
    } m_storage;
    uint32_t m_nLength;
    uint32_t m_nCapacity;

    ~CSmallString() throw() {
        if (m_nCapacity >= 0x10) {
            ::operator delete(m_storage.m_pHeap);
        }
        m_nCapacity = 0xF;
        m_nLength = 0;
        m_storage.m_szInline[0] = '\0';
    }
};

class CRenderLogicError : public CBaseException {
public:
    virtual ~CRenderLogicError() throw();
    CSmallString m_sMessage;
};

CRenderLogicError::~CRenderLogicError() throw() {
}
