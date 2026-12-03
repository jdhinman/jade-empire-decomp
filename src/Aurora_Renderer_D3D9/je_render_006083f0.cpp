// Function: je_render_006083f0
// Address:  0x006083f0 (138 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:59:38.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006083f0
/*
 * Notes:
 * Aurora_Renderer_D3D9.cpp __thiscall factory/registration method (VA 0x006083F0, 138 bytes, 5 stack arguments, ret 0x14) on the D3D9 renderer object. Allocates a 0x30-byte (48-byte) RenderEntry structure via operator new (je_crt_006b27aa) and, if allocation succeeds, runs its inlined constructor: caches the name pointer (defaulting to an empty string literal when null), writes arg1 to +0x20, copies up to 31 bytes (0x1f) into the 32-byte fixed name buffer at +0x00 via strncpy (je_crt_006b2db0), stores arg3 at +0x24, arg4 at +0x28, byte flag arg5 at +0x2C, and clears status byte +0x2D to 0. Because strncpy is extern "C", MSVC 2003 (/EHsc) omits an exception-handling unwind frame around operator new. Next, it appends the resulting pointer (including NULL if operator new failed) to the 12-byte dynamic array at renderer offset +0x214 (m_pElements at +0x214, m_nCount at +0x218, m_nCapacity at +0x21C): when count equals capacity, it calls Allocate (je_render_0059a2d0) with initial capacity 8 when empty or double capacity otherwise, stores the pointer at m_pElements[m_nCount], increments m_nCount, and returns the entry pointer in eax. Note that strncpy does not explicitly write a trailing NUL byte at +0x1F when the input exceeds 31 characters, and a failed allocation still appends NULL to the entry array.
 */

#include "je_common.h"

extern "C" char *strncpy(char *dst, const char *src, uint32_t count);

struct RenderEntry {
    char m_szName[32];
    uint32_t m_nField20;
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint8_t m_bField2C;
    uint8_t m_bField2D;

    RenderEntry(uint32_t a1, const char *name, uint32_t a3, uint32_t a4, uint8_t a5) {
        const char *src = name;
        m_nField20 = a1;
        if (!src) {
            src = "";
        }
        strncpy(m_szName, src, 0x1f);
        m_nField24 = a3;
        m_nField28 = a4;
        m_bField2C = a5;
        m_bField2D = 0;
    }
};

struct RenderEntryArray {
    RenderEntry **m_pElements;
    int32_t m_nCount;
    int32_t m_nCapacity;

    void Allocate(int32_t newCapacity);
    void Add(RenderEntry *entry) {
        if (m_nCount == m_nCapacity) {
            Allocate(m_nCapacity ? (m_nCapacity * 2) : 8);
        }
        m_pElements[m_nCount++] = entry;
    }
};

struct AuroraRendererD3D9 {
    uint8_t m_pad00[0x214];
    RenderEntryArray m_aEntries;

    RenderEntry *sub_006083f0(uint32_t a1, const char *name, uint32_t a3, uint32_t a4, uint8_t a5);
};

RenderEntry *AuroraRendererD3D9::sub_006083f0(uint32_t a1, const char *name, uint32_t a3, uint32_t a4, uint8_t a5) {
    RenderEntry *entry = new RenderEntry(a1, name, a3, a4, a5);
    m_aEntries.Add(entry);
    return entry;
}
