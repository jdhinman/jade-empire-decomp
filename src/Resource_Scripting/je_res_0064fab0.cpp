// Function: je_res_0064fab0
// Address:  0x0064fab0 (32 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:31:56.195Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_0064fab0
/*
 * Notes:
 * Subsystem & Role:
 * Virtual resource cleanup callback (`CResTXB::OnResourceFreed`, vtable entry `0x0070f668`, from `restxb.cpp` in `Resource_Scripting.cpp`) that clears the 8 parsed binary texture header/data fields (`+0x28..+0x44`) and returns `1`.
 * 
 * Parameters & Struct Offsets:
 * Uses standard MSVC `__thiscall` convention (`this` in `ECX`, no stack arguments, plain `ret`), returning `1` in `EAX`:
 * - `this + 0x28..+0x44`: eight contiguous 32-bit `CResTXB` texture metadata and buffer pointer fields cleared to `0`.
 * 
 * Algorithm & Side Effects:
 * 1. Clears `EAX` (`xor eax, eax`) and zeroes all eight 32-bit fields from `[ecx+0x28]` through `[ecx+0x44]`.
 * 2. Loads `1` into `EAX` and returns.
 * 
 * Compiler Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, zeroing eight contiguous 32-bit members and returning `1` emits this exact 11-instruction, 32-byte frameless function with zero stack delta.
 */

class CResTXB {
public:
    unsigned char m_pad00[0x28];
    int m_nWidth;
    int m_nHeight;
    int m_nFormat;
    int m_nMipCount;
    void* m_pPixelData;
    int m_nDataSize;
    int m_nHeaderFlags;
    void* m_pPaletteData;

    int OnResourceFreed();
};

int CResTXB::OnResourceFreed() {
    m_nWidth = 0;
    m_nHeight = 0;
    m_nFormat = 0;
    m_nMipCount = 0;
    m_pPixelData = 0;
    m_nDataSize = 0;
    m_nHeaderFlags = 0;
    m_pPaletteData = 0;
    return 1;
}
