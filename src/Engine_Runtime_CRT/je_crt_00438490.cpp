// Function: je_crt_00438490
// Address:  0x00438490 (120 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T16:56:40.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00438490
/*
 * Notes:
 * Subsystem: Aurora Dynamic Array Container (`CExoArrayList<SAnimKey24>::Add`, Engine_Runtime_CRT.cpp / `exobase.h`).
 * Role: Appends a 24-byte element by const reference to a `CExoArrayList`-style dynamic array, validating the `m_nNum <= m_nAlloc` invariant, growing capacity geometrically (starting at 16, then doubling) when full, copying the 6-dword payload into slot `m_nNum`, and incrementing `m_nNum`.
 * 
 * Parameters & Key Struct Offsets (`CAnimKeyArray*` in `ecx`):
 * - `+0x00`: `int m_nNum` (current active element count).
 * - `+0x04`: `int m_nAlloc` (allocated element capacity).
 * - `+0x08`: `SAnimKey24* m_pElements` (heap array of 24-byte entries; indexed via `lea edx, [eax+eax*2]; lea ecx, [base+edx*8]`).
 * - `item` (`const SAnimKey24&`, `[esp+0x4]`): 24-byte source element to append (`ret 0x4`).
 * 
 * Algorithm & Codegen Details:
 * Checks `m_nNum > m_nAlloc` and triggers the `exobase.h` line `0x77c` (`1916`) assertion via `g_pApp->m_pAssert->AssertFail` (`0x6531f0`) if violated. When `m_nNum == m_nAlloc`, calls `Allocate(m_nAlloc ? m_nAlloc * 2 : 16)` (`0x4383b0`). Copies all 6 dwords of `item` into `m_pElements[m_nNum]` as unrolled 32-bit `mov` instructions and increments `m_nNum` (`add DWORD PTR [esi], 1`). Modders inspecting or resizing 24-byte array lists can rely on the standard `(m_nNum, m_nAlloc, m_pElements)` header and initial capacity of 16.
 */

struct CAssertHandler {
    void AssertFail(int nLine, const char* sFile, int nFlag);
};

struct CExoApp {
    unsigned char m_pad00[0x8];
    CAssertHandler* m_pAssert;
};

extern CExoApp* g_pApp;

struct SAnimKey24 {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0c;
    int m_nField10;
    int m_nField14;
};

class CAnimKeyArray {
public:
    int m_nNum;                       // +0x00
    int m_nAlloc;                     // +0x04
    SAnimKey24* m_pElements;          // +0x08

    void Allocate(int nNewAlloc);
    void Add(const SAnimKey24& item);
};

void CAnimKeyArray::Add(const SAnimKey24& item) {
    if (m_nNum > m_nAlloc) {
        g_pApp->m_pAssert->AssertFail(0x77c, "c:\\backup\\bioware\\jadepc\\commoninclude\\exobase.h", 0);
    }
    if (m_nNum == m_nAlloc) {
        Allocate(m_nAlloc != 0 ? m_nAlloc * 2 : 16);
    }
    m_pElements[m_nNum] = item;
    m_nNum++;
}
