// Function: je_ai_00476730
// Address:  0x00476730 (156 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T03:01:31.630Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00476730
/*
 * Notes:
 * sub_00476730 (VA 0x00476730, 156 B, AI_Pathing_WalkMesh.cpp) is a __thiscall member initializer that returns its object in EAX, so it is an explicit Init()/Create() method, not a constructor: a real ctor would not reload ESI into EAX before returning. It lays out an object of at least 0x4c bytes. Fields +0x00, +0x04 and +0x08 receive three 8-byte nodes produced by je_crt_006b27aa, which is a __cdecl operator-new wrapper: it pushes the size plus a flag of 1 and calls the CRT heap routine, so the caller cleans one dword. Each node is null-checked, then both of its dwords are zeroed. +0x20 copies a dword from a global (a shared id or default value). Four -1 sentinels sit at +0x0c, +0x10, +0x30 and +0x34, a byte flag at +0x24 is cleared, dwords at +0x14/+0x18/+0x1c/+0x28/+0x3c/+0x40/+0x48 are zeroed, +0x2c is set to 1, and the two floats are 0.5f at +0x38 and 0.025f at +0x44. Semantics for a reimplementation: this is the reset routine of a pathing record, where the three small nodes act as list heads or cached ranges, the -1 values mark invalid identifiers, +0x2c is an active mode, and the floats are default cost or weight factors. Emitting this exact code needs the guards written as value-producing conditionals; a helper function, a plain if, or an early return all produce a different block layout. Callers je_crt_004c5e20 and je_game_004d6840 rely on the returned pointer.
 */

struct JE_Node8 { int m_a; int m_b; };

extern int g_jeCounter;
extern "C" void* je_alloc_pair(unsigned int cb);

struct JE_Big {
    JE_Node8* m_p0;
    JE_Node8* m_p4;
    JE_Node8* m_p8;
    int m_nC;
    int m_n10;
    int m_n14;
    int m_n18;
    int m_n1C;
    int m_n20;
    unsigned char m_b24;
    int m_n28;
    int m_n2C;
    int m_n30;
    int m_n34;
    float m_f38;
    int m_n3C;
    int m_n40;
    float m_f44;
    int m_n48;
    JE_Big* Init();
};

JE_Big* JE_Big::Init()
{
    JE_Node8* p;
    m_n14 = 0;
    m_n18 = 0;
    m_n1C = 0;
    m_n20 = g_jeCounter;
    p = (JE_Node8*)je_alloc_pair(8);
    m_p0 = (p != 0) ? (p->m_a = 0, p->m_b = 0, p) : 0;
    p = (JE_Node8*)je_alloc_pair(8);
    m_p4 = (p != 0) ? (p->m_a = 0, p->m_b = 0, p) : 0;
    p = (JE_Node8*)je_alloc_pair(8);
    m_p8 = (p != 0) ? (p->m_a = 0, p->m_b = 0, p) : 0;
    m_nC = -1;
    m_n10 = -1;
    m_n30 = -1;
    m_n34 = -1;
    m_b24 = 0;
    m_n28 = 0;
    m_n3C = 0;
    m_n40 = 0;
    m_n48 = 0;
    m_n2C = 1;
    m_f38 = 0.5f;
    m_f44 = 0.025f;
    return this;
}
