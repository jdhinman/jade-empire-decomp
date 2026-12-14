// Function: je_render_00625790
// Address:  0x00625790 (38 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T21:12:26.492Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_00625790
/*
 * Notes:
 * BioWare Aurora D3D9 renderer string destructor (Aurora_Renderer_D3D9.cpp, VA 0x00625790, 38 bytes): `CAuroraSmallString::~CAuroraSmallString()`, the standard MSVC 7.1 `std::basic_string<char>` small-string-optimization (SSO) teardown (`_Tidy(true)`).
 * 
 * Parameters & Layout:
 * - `this` (`ecx`): pointer to `CAuroraSmallString` (28 bytes total, matching Dinkumware VC7.1 `std::string`).
 * - `m_nAllocator` (`this+0x00`, 4 bytes): allocator base storage.
 * - `m_uStorage` (`this+0x04`, 16 bytes): union of inline buffer `char m_szInline[16]` and heap pointer `char* m_pHeapPtr`.
 * - `m_nLength` (`this+0x14`, 4 bytes): current string length (`_Mysize`).
 * - `m_nCapacity` (`this+0x18`, 4 bytes): allocated capacity (`_Myres`); values `< 0x10` indicate inline SSO storage, while values `>= 0x10` indicate a heap allocation in `m_pHeapPtr`.
 * 
 * Algorithm & Side Effects:
 * - Checks `m_nCapacity >= 16` via an unsigned comparison (`jb`); if heap-backed, frees `m_uStorage.m_pHeapPtr` via `operator delete` (VA 0x006b2306).
 * - Resets the string to an empty inline SSO state: `m_nCapacity = 15`, `m_nLength = 0`, and `m_uStorage.m_szInline[0] = '\0'`.
 * 
 * Compiler Codegen Notes (MSVC .NET 2003 /O2):
 * - Preserves `esi` for `this`, emits `cmp DWORD PTR [esi+0x18], 0x10; jb` around `operator delete`, then uses a single `xor eax, eax` to zero both `m_nLength` (`[esi+0x14]`) and the NUL terminator byte (`[esi+0x4]`) while setting `m_nCapacity = 0xf`.
 */

class CAuroraSmallString {
public:
    unsigned int m_nAllocator;
    union {
        char m_szInline[16];
        char* m_pHeapPtr;
    } m_uStorage;
    unsigned int m_nLength;
    unsigned int m_nCapacity;

    ~CAuroraSmallString();
};

CAuroraSmallString::~CAuroraSmallString() {
    if (m_nCapacity >= 0x10) {
        operator delete(m_uStorage.m_pHeapPtr);
    }
    m_nCapacity = 0x0f;
    m_nLength = 0;
    m_uStorage.m_szInline[0] = '\0';
}
