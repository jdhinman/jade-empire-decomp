// Function: je_crt_00478d90
// Address:  0x00478d90 (229 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:43:44.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00478d90
/*
 * Notes:
 * Role / Subsystem:
 * `CScriptEvent::operator==` implements deep equality comparison between two NWScript event engine structures (`CScriptEvent`, engine structure type 1), invoked by the virtual machine's engine-structure equality dispatcher (`0x0047A910`).
 * 
 * Parameters & Key Struct Offsets:
 * - `this` (`ecx`): pointer to left-hand `CScriptEvent`.
 * - `rhs` (`[esp+0x4]`): const reference to right-hand `CScriptEvent` (`ret 0x4`).
 * - Four 12-byte `CSimpleArray` fields (`+0x0` `m_nNumElements`, `+0x4` `m_nArraySize`, `+0x8` `m_pElements`):
 *   - `+0x04`: `m_aInts` (`int32_t`, 4-byte elements)
 *   - `+0x10`: `m_aFloats` (`float`, 4-byte elements)
 *   - `+0x1C`: `m_aStrings` (`CScriptString`, 12-byte elements compared via `CScriptString::operator!=` at `0x00653960`)
 *   - `+0x28`: `m_aObjects` (`uint32_t`, 4-byte object IDs)
 * 
 * Algorithm & Edge Cases:
 * Compares array lengths and elements in the order `m_aInts`, `m_aFloats`, `m_aObjects`, and finally `m_aStrings`, returning `0` on the first count mismatch or element inequality and `1` only when all four arrays match element-for-element. Floats use x87 unordered comparison (`fucompp; fnstsw ax; test ah, 0x44; jp`) so NaN elements compare unequal. Empty arrays (`m_nNumElements <= 0`) skip their element loops safely.
 * 
 * Compiler Codegen:
 * MSVC 7.1 `/O2 /G7` shrink-wraps `push ebx` and `push esi` past the initial `m_aInts` length check, strength-reduces the three primitive loops using pointer differences (`sub esi, eax` / `sub ebx, ecx`) and `add reg, 1`, and caching `rhs.m_aStrings.m_pElements` before `m_aStrings.m_pElements` inside the string loop produces the exact `mov eax; mov ecx; add eax, esi; push eax; add ecx, esi; call` schedule for a 95/95 exact match.
 */

#include "je_common.h"

struct CScriptString {
    char* m_sString;
    uint32_t m_nBufferLength;
    uint32_t m_nFlags;

    int32_t operator!=(const CScriptString& rhs) const;
};

template <typename T>
struct CSimpleArray {
    int32_t m_nNumElements;
    int32_t m_nArraySize;
    T* m_pElements;
};

struct CScriptEvent {
    uint32_t m_nEventType;
    CSimpleArray<int32_t> m_aInts;
    CSimpleArray<float> m_aFloats;
    CSimpleArray<CScriptString> m_aStrings;
    CSimpleArray<uint32_t> m_aObjects;

    int32_t operator==(const CScriptEvent& rhs) const;
};

int32_t CScriptEvent::operator==(const CScriptEvent& rhs) const {
    if (m_aInts.m_nNumElements != rhs.m_aInts.m_nNumElements) {
        return 0;
    }
    for (int32_t i = 0; i < m_aInts.m_nNumElements; ++i) {
        if (m_aInts.m_pElements[i] != rhs.m_aInts.m_pElements[i]) {
            return 0;
        }
    }

    if (m_aFloats.m_nNumElements != rhs.m_aFloats.m_nNumElements) {
        return 0;
    }
    for (int32_t i = 0; i < m_aFloats.m_nNumElements; ++i) {
        if (m_aFloats.m_pElements[i] != rhs.m_aFloats.m_pElements[i]) {
            return 0;
        }
    }

    if (m_aObjects.m_nNumElements != rhs.m_aObjects.m_nNumElements) {
        return 0;
    }
    for (int32_t i = 0; i < m_aObjects.m_nNumElements; ++i) {
        if (m_aObjects.m_pElements[i] != rhs.m_aObjects.m_pElements[i]) {
            return 0;
        }
    }

    if (m_aStrings.m_nNumElements != rhs.m_aStrings.m_nNumElements) {
        return 0;
    }
    for (int32_t i = 0; i < m_aStrings.m_nNumElements; ++i) {
        CScriptString* pOtherStrings = rhs.m_aStrings.m_pElements;
        CScriptString* pSelfStrings = m_aStrings.m_pElements;
        if (pSelfStrings[i] != pOtherStrings[i]) {
            return 0;
        }
    }

    return 1;
}
