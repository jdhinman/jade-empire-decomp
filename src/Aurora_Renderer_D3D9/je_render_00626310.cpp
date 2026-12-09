// Function: je_render_00626310
// Address:  0x00626310 (225 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:13:26.458Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00626310
/*
 * Notes:
 * Substring assignment method (`CBasicString::Assign`, corresponding to MSVC 7.1 Dinkumware `std::basic_string<char>::assign(const std::string& right, size_type offset, size_type count)`) using 16-byte small-string optimization (SSO).
 * 
 * Subsystem & Layout:
 * - Instantiated in `Aurora_Renderer_D3D9.cpp` (`0x00626310`), called by `0x00626400`, `0x006264f0`, and `0x00626650`.
 * - `__thiscall CBasicString& Assign(const CBasicString& right, uint32_t nOffset, uint32_t nCount)` (`ret 0xc`, returning `this` in `eax`).
 * - Object layout: `+0x00` allocator base (4 bytes), `+0x04` 16-byte union (`char m_aBuf[16]` / `char* m_pPtr`), `+0x14` `uint32_t m_nSize`, `+0x18` `uint32_t m_nCapacity` (`>= 16` selects heap pointer `m_pPtr`, `< 16` selects inline `m_aBuf`).
 * - Calls `_String_base::_Xran` (`0x006c15d7`), `_String_base::_Xlen` (`0x006c1617`), `erase` (`0x006226b0`), and `_Copy` (`0x00622760`).
 * 
 * Algorithm & Edge Cases:
 * 1. Validates `nOffset <= right.m_nSize` (throwing out-of-range otherwise) and clamps `nNum = min(nCount, right.m_nSize - nOffset)`.
 * 2. Handles self-assignment (`this == &right`) in place via `Erase(nOffset + nNum, npos)` followed by `Erase(0, nOffset)`.
 * 3. Otherwise checks `nNum <= 0xfffffffe` (throwing length error on overflow), grows storage via `CopyStorage(nNum, m_nSize)` if `m_nCapacity < nNum` or resets length to 0 if `nNum == 0`, then copies `nNum` bytes via intrinsic `memcpy` and writes the trailing NUL terminator.
 * 
 * Compiler Codegen Notes:
 * - Expanding `_Grow` inline with an early `return *this` on `nNum == 0` and direct `if (0 < nNum)` reproduces MSVC 7.1's exact SSO branch structure and `rep movsd`/`rep movsb` copy (99/99 exact).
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

    static void ThrowOutOfRange();
    void ThrowLengthError();
    CBasicString& Erase(uint32_t nOff, uint32_t nCount);
    void CopyStorage(uint32_t nNewSize, uint32_t nOldSize);

    char* GetBufferPtr() {
        return (m_nCapacity >= 16) ? m_storage.m_pPtr : m_storage.m_aBuf;
    }

    const char* GetBufferPtr() const {
        return (m_nCapacity >= 16) ? m_storage.m_pPtr : m_storage.m_aBuf;
    }

    void SetLength(uint32_t nNewSize) {
        m_nSize = nNewSize;
        GetBufferPtr()[nNewSize] = '\0';
    }

    CBasicString& Assign(const CBasicString& right, uint32_t nOffset, uint32_t nCount);
};

CBasicString& CBasicString::Assign(const CBasicString& right, uint32_t nOffset, uint32_t nCount) {
    if (right.m_nSize < nOffset) {
        ThrowOutOfRange();
    }
    uint32_t nNum = right.m_nSize - nOffset;
    if (nCount < nNum) {
        nNum = nCount;
    }

    if (this == &right) {
        Erase(nOffset + nNum, 0xffffffffU);
        Erase(0, nOffset);
    } else {
        if (nNum > 0xfffffffeU) {
            ThrowLengthError();
        }
        if (m_nCapacity < nNum) {
            CopyStorage(nNum, m_nSize);
        } else if (nNum == 0) {
            SetLength(0);
            return *this;
        }
        if (0 < nNum) {
            memcpy(GetBufferPtr(), right.GetBufferPtr() + nOffset, nNum);
            SetLength(nNum);
        }
    }
    return *this;
}
