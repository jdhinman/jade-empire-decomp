// Function: je_crt_00511d60
// Address:  0x00511d60 (30 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:01:30.391Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511d60
/*
 * Notes:
 * CGameEntityRef::ResolveEntity (VA 0x00511d60, 30 bytes) is a zero-argument `__thiscall` resolver in `Engine_Runtime_CRT.cpp` that reads the object's 32-bit identifier at offset +0x3C into a local stack slot and passes it by const reference to the global application singleton's lookup table (`g_pEngineApp->m_pLookupTable->FindByKey` at 0x00461950).
 * 
 * Parameters and Struct Layout:
 * - `this` (ECX, `__thiscall`): Pointer to the entity reference/wrapper object, storing `int m_nEntityId` at offset +0x3C.
 * - `g_pEngineApp` (`0x0076c924`, `CEngineApp*`): Global Aurora application/client singleton whose offset +0xA0 holds `CEngineLookupTable* m_pLookupTable`.
 * 
 * Algorithm and Side Effects:
 * 1. Allocates a 4-byte local slot (`push ecx`) and copies `m_nEntityId` from `this+0x3C` into `[esp]`.
 * 2. Dereferences `g_pEngineApp` (`0x0076c924`) and loads `m_pLookupTable` from offset +0xA0 into `ecx`.
 * 3. Pushes `&nKey` (`lea edx, [esp]; push edx`), invokes `FindByKey(const int&)` (0x00461950), pops the 4-byte local (`pop ecx`), and returns `eax`.
 * 
 * Compiler Codegen:
 * Under MSVC 7.1 `/O2 /Oy`, reserving the 4-byte address-taken local `nKey` compiles to `push ecx` / `pop ecx`, producing 10 compact instructions.
 */

class CEngineLookupTable {
public:
    void* FindByKey(const int& nKey);
};

struct CEngineApp {
    unsigned char m_pad00[0xa0];
    CEngineLookupTable* m_pLookupTable; // +0xa0

    inline CEngineLookupTable* GetLookupTable() { return m_pLookupTable; }
};

extern CEngineApp* g_pEngineApp;

class CGameEntityRef {
public:
    unsigned char m_pad00[0x3c];
    int m_nEntityId; // +0x3c

    void* ResolveEntity();
};

void* CGameEntityRef::ResolveEntity() {
    int nKey = m_nEntityId;
    return g_pEngineApp->GetLookupTable()->FindByKey(nKey);
}
