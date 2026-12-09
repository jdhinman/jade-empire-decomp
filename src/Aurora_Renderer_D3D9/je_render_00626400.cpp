// Function: je_render_00626400
// Address:  0x00626400 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T23:05:06.697Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00626400
/*
 * Notes:
 * Role / Subsystem:
 * `CBasicString::Assign` is the MSVC .NET 2003 Dinkumware `std::basic_string<char>::assign(const char* szPtr, size_type nCount)` instantiation linked into `Aurora_Renderer_D3D9.cpp`, called by string assignment wrappers at `0x00626570`, `0x006265B0`, and `0x00643E40..0x006443E0`.
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to `CBasicString` (MSVC 7.1 28-byte SSO string layout):
 *   - `+0x00`: 4-byte allocator base padding (`m_nAllocPad`)
 *   - `+0x04..+0x13`: 16-byte SSO union (`char m_aBuf[16]` when `m_nCapacity < 16`, `char* m_pPtr` when `m_nCapacity >= 16`)
 *   - `+0x14`: `uint32_t m_nSize`
 *   - `+0x18`: `uint32_t m_nCapacity`
 * - Stack arguments (`ret 0x8`): `szPtr` (`+0x04`), `nCount` (`+0x08`).
 * - Callees: substring overload `Assign(const CBasicString&, uint32_t, uint32_t)` (`0x00626310`), `ThrowLengthError()` (`0x006C1617`), and `CopyStorage(uint32_t, uint32_t)` (`0x00622760`).
 * 
 * Algorithm & Edge Cases:
 * First tests whether `szPtr` aliases inside this string's active buffer (`szPtr >= GetBufferPtr() && GetBufferPtr() + m_nSize > szPtr`); if so, delegates safely to `Assign(*this, (uint32_t)(szPtr - GetBufferPtr()), nCount)`. Otherwise enforces `nCount <= 0xFFFFFFFE` (throwing `length_error` on overflow), grows storage via `CopyStorage` when `m_nCapacity < nCount`, handles the `nCount == 0` fast-path by setting length `0` and null-terminating, or copies `nCount` bytes via inline `memcpy` and null-terminates at `GetBufferPtr()[nCount]`.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2` inlines `GetBufferPtr()`, `IsInside()`, `SetLength()`, and `memcpy` (`rep movsd`/`rep movsb`), matching all 105 instructions with zero stack delta.
 */

#include "je_common.h"
#include <string.h>

struct CBasicString {
    uint32_t m_nAllocPad;
    union {
        char m_aBuf[16];
        char* m_pPtr;
    } m_storage;
    uint32_t m_nSize;
    uint32_t m_nCapacity;

    void ThrowLengthError();
    void CopyStorage(uint32_t nNewSize, uint32_t nOldSize);
    CBasicString& Assign(const CBasicString& right, uint32_t nOffset, uint32_t nCount);

    char* GetBufferPtr() {
        return (m_nCapacity >= 16) ? m_storage.m_pPtr : m_storage.m_aBuf;
    }

    const char* GetBufferPtr() const {
        return (m_nCapacity >= 16) ? m_storage.m_pPtr : m_storage.m_aBuf;
    }

    bool IsInside(const char* szPtr) const {
        return szPtr >= GetBufferPtr() && GetBufferPtr() + m_nSize > szPtr;
    }

    void SetLength(uint32_t nNewSize) {
        m_nSize = nNewSize;
        GetBufferPtr()[nNewSize] = '\0';
    }

    CBasicString& Assign(const char* szPtr, uint32_t nCount);
};

CBasicString& CBasicString::Assign(const char* szPtr, uint32_t nCount) {
    if (IsInside(szPtr)) {
        return Assign(*this, (uint32_t)(szPtr - GetBufferPtr()), nCount);
    }

    if (nCount > 0xfffffffeU) {
        ThrowLengthError();
    }
    if (m_nCapacity < nCount) {
        CopyStorage(nCount, m_nSize);
    } else if (nCount == 0) {
        SetLength(0);
        return *this;
    }
    if (0 < nCount) {
        memcpy(GetBufferPtr(), szPtr, nCount);
        SetLength(nCount);
    }
    return *this;
}
