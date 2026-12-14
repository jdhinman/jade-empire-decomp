// Function: je_crt_004eeee0
// Address:  0x004eeee0 (27 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T19:30:27.326Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004eeee0
/*
 * Notes:
 * CGameObjectManager::RemoveActiveId (VA 0x004eeee0, 27 bytes) is a `__thiscall` forwarding wrapper in `Engine_Runtime_CRT.cpp` that forwards a 32-bit identifier to an embedded container member at offset +0x11FC (`CExoIntList::Remove` at 0x004bf680).
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the manager object. Offset +0x11FC holds an embedded container (`CExoIntList m_activeIds`) whose `Remove(const int&)` method takes a pointer/reference to the key.
 * - `nEntryId` (`[esp+0x4]`, `int`): 32-bit identifier to pass by const reference to `m_activeIds.Remove`.
 * - `nFlags` (`[esp+0x8]`, `int`): Second 32-bit stack parameter (unused in this implementation, preserved for signature compatibility; cleaned via `ret 0x8`).
 * 
 * Algorithm and Side Effects:
 * 1. Copies `nEntryId` into a local key slot (reusing the `[esp+0x4]` stack slot after `push edx`), computes its address into `edx`, and pushes that pointer as the argument to `0x004bf680`.
 * 2. Adjusts `ecx` by `+0x11FC` to address the embedded `m_activeIds` subobject and invokes `CExoIntList::Remove(const int&)`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, copying `nEntryId` into a local whose address is passed to `Remove` allows the compiler to reuse `[esp+0x4]` without subtracting `esp`, producing 7 instructions ending in `ret 0x8`.
 */

class CExoIntList {
public:
    void Remove(const int& nValue);
};

class CGameObjectManager {
public:
    unsigned char m_pad00[0x11fc];
    CExoIntList m_activeIds;          // +0x11fc

    void RemoveActiveId(int nEntryId, int nFlags);
};

void CGameObjectManager::RemoveActiveId(int nEntryId, int nFlags) {
    int nKey = nEntryId;
    m_activeIds.Remove(nKey);
}
