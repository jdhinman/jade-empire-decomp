// Function: je_crt_004fbe70
// Address:  0x004fbe70 (41 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:37:10.505Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004fbe70
/*
 * Notes:
 * Subsystem & Role:
 * Bounds-checked dynamic array accessor for 32-bit object/handle IDs in Engine_Runtime_CRT.cpp (used by animation and runtime container code to safely retrieve a `CObjectId` handle by index, returning the global invalid handle sentinel when out of range).
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): Pointer to the `CObjectIdArray` container.
 *   - Offset +0x00 (`int m_nCount`): Current number of valid elements in the array.
 *   - Offset +0x04 (`int m_nAllocated`): Allocated capacity (unused here).
 *   - Offset +0x08 (`CObjectId* m_pElements`): Backing array of 4-byte `CObjectId` handles.
 * - Hidden return pointer (`[esp+0x4]`): Caller-allocated `CObjectId*` destination required by MSVC 7.1 ABI because `CObjectId` defines a non-trivial copy constructor.
 * - `nIndex` (`[esp+0x8]`, `int`): Zero-based element index.
 * - Global `g_nInvalidObjectId` (0xffffffff): Default sentinel handle value.
 * 
 * Algorithm & Side Effects:
 * 1. Initializes a local `CObjectId` result to `g_nInvalidObjectId`.
 * 2. Checks `nIndex >= 0 && nIndex < m_nCount`; if in bounds, loads `m_pElements[nIndex].m_nId`.
 * 3. Returns `result` by value, invoking `CObjectId`'s copy constructor which guards against self-copy (`if (this != &other)`) before writing the 32-bit handle into the hidden return slot and returning that pointer in `eax`.
 * 
 * Edge Cases & Codegen Details:
 * - Because `nIndex` is dead before the copy-constructor return, MSVC 7.1 (/O2) aliases the address of the local `result` with `[esp+0x8]`, producing the `lea ecx, [esp+0x8]; cmp eax, ecx; je` self-assignment guard directly against the parameter slot.
 * - Returns cleanly with `ret 0x8` (hidden return pointer + `nIndex`).
 */

extern unsigned int g_nInvalidObjectId;

struct CObjectId {
    unsigned int m_nId;

    CObjectId() : m_nId(g_nInvalidObjectId) {}
    CObjectId(const CObjectId& other) {
        if (this != &other) {
            m_nId = other.m_nId;
        }
    }
};

class CObjectIdArray {
public:
    int m_nCount;
    int m_nAllocated;
    CObjectId* m_pElements;

    CObjectId GetElement(int nIndex);
};

CObjectId CObjectIdArray::GetElement(int nIndex) {
    CObjectId result;
    if (nIndex >= 0 && nIndex < m_nCount) {
        result.m_nId = m_pElements[nIndex].m_nId;
    }
    return result;
}
