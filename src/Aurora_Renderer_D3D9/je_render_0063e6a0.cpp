// Function: je_render_0063e6a0
// Address:  0x0063e6a0 (368 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:59:05.981Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063e6a0
/*
 * Notes:
 * Role & Subsystem:
 * CAurVertexDecl::CAurVertexDecl is a Direct3D 9 vertex declaration descriptor constructor in the Aurora Engine D3D9 renderer (Aurora_Renderer_D3D9). When global vertex-element patching is enabled, it adapts a D3DVERTEXELEMENT9 array in place for hardware capabilities (blend indices / packed normal formats) and recalculates per-stream byte offsets before initializing the descriptor fields and copying its debug name.
 * 
 * Parameters & Key Struct Layout:
 * - this (CAurVertexDecl*, ecx): +0x00 m_pOwner, +0x04 m_pElements (SD3DVertexElement9*), +0x10 m_nRefCount, +0x14 m_nState (set to 3), +0x18..+0x1b boolean flags (m_bFlag18, m_bFlag19, m_bFlag1A = 0, m_bFlag1B), +0x1c char m_szName[64].
 * - pElements (SD3DVertexElement9*): Terminated by Type == 17 (D3DDECLTYPE_UNUSED); each 8-byte entry has Stream (+0x00), Offset (+0x02), Type (+0x04), Method (+0x05), Usage (+0x06), UsageIndex (+0x07).
 * - Globals: g_bPatchVertexElements (unsigned char) and g_pRendererCaps->m_nVertexCapsFlags (+0x568).
 * 
 * Algorithm & Side Effects:
 * 1. If g_bPatchVertexElements is non-zero, initializes stack arrays anStreamOffsets[4] = {0} and anTypeSizes[17] (byte sizes for D3DDECLTYPE 0..16), then iterates pElements[i] until Type == 17:
 *    - If (m_nVertexCapsFlags & 5) != 0 and Usage == 2 (BLENDINDICES), rewrites Type to 5 (UBYTE4).
 *    - If (m_nVertexCapsFlags & 10) != 0 and Usage is 1 or 6 (BLENDWEIGHT / TANGENT), rewrites Type to 10 (SHORT4N).
 *    - Sets Offset = anStreamOffsets[Stream] and advances anStreamOffsets[Stream] by anTypeSizes[Type].
 * 2. Initializes descriptor fields (m_pOwner, m_nRefCount = 0, m_pElements, flags, m_nState = 3), copies up to 64 bytes of szName via strncpy, and null-terminates m_szName[63].
 * 
 * Compiler Codegen Details:
 * Using indexed pElements[i] access keeps element base in eax and &Type in edi while /GS guards the 48-byte local stack frame (anStreamOffsets + anTypeSizes + _$ArrayPad), and the member assignment order m_pOwner, m_nRefCount, m_pElements, m_bFlag18, m_bFlag19 reproduces the exact instruction schedule across all 100 instructions.
 */

#include <string.h>

struct SD3DVertexElement9 {
    unsigned short Stream;
    unsigned short Offset;
    unsigned char Type;
    unsigned char Method;
    unsigned char Usage;
    unsigned char UsageIndex;
};

struct SRendererCaps {
    int m_nPad0[346];
    unsigned char m_nVertexCapsFlags;
};

extern unsigned char g_bPatchVertexElements;
extern SRendererCaps* g_pRendererCaps;

class CAurVertexDecl {
public:
    void* m_pOwner;
    SD3DVertexElement9* m_pElements;
    int m_nPad8[2];
    int m_nRefCount;
    int m_nState;
    unsigned char m_bFlag18;
    unsigned char m_bFlag19;
    unsigned char m_bFlag1A;
    unsigned char m_bFlag1B;
    char m_szName[64];

    CAurVertexDecl(void* pOwner, SD3DVertexElement9* pElements, const char* szName, unsigned char bFlag1, unsigned char bFlag2, unsigned char bFlag3);
};

CAurVertexDecl::CAurVertexDecl(void* pOwner, SD3DVertexElement9* pElements, const char* szName, unsigned char bFlag1, unsigned char bFlag2, unsigned char bFlag3) {
    if (g_bPatchVertexElements != 0) {
        unsigned short anStreamOffsets[4] = { 0, 0, 0, 0 };
        unsigned short anTypeSizes[17] = { 4, 8, 12, 16, 4, 4, 4, 8, 4, 4, 8, 4, 8, 4, 4, 4, 8 };
        for (int i = 0; pElements[i].Type != 17; ++i) {
            if ((g_pRendererCaps->m_nVertexCapsFlags & 5) != 0 && pElements[i].Usage == 2) {
                pElements[i].Type = 5;
            }
            if ((g_pRendererCaps->m_nVertexCapsFlags & 10) != 0 && (pElements[i].Usage == 1 || pElements[i].Usage == 6)) {
                pElements[i].Type = 10;
            }
            pElements[i].Offset = anStreamOffsets[pElements[i].Stream];
            anStreamOffsets[pElements[i].Stream] += anTypeSizes[pElements[i].Type];
        }
    }
    m_pOwner = pOwner;
    m_nRefCount = 0;
    m_pElements = pElements;
    m_bFlag18 = bFlag1;
    m_bFlag19 = bFlag2;
    m_nState = 3;
    m_bFlag1A = 0;
    m_bFlag1B = bFlag3;
    strncpy(m_szName, szName, 64);
    m_szName[63] = 0;
}
