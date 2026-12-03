// Function: je_game_006871b0
// Address:  0x006871b0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-03T15:28:33.714Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006871b0
/*
 * Notes:
 * BioWare GameLogic object initializer at 0x6871B0 (152 bytes). Calls base initializer 0x686240 with this in ECX, then zeroes gameplay state: D4/D8/DC/E0/EC/F0 plus byte flag E4, installs vtable pointer at offset 0, zeroes extended state F8/FC/100/104/108/10C twice (compiler-kept redundant zeroing, likely from inlined double memset or overlapping struct init), then F4/110/114, returns this in EAX. Uses push esi/mov esi,ecx caching, xor eax,eax zero idiom, plain ret (no stack args). Object size at least 0x118. No EBP frame, no stack cookie, no imports. Part of creature/item lifecycle reset path in BioWare GameLogic TU; callers expect zeroed state and valid vtable before use. Edge cases: assumes this pointer valid and 4-byte aligned; double-zero region is idempotent.
 */

#include "je_common.h"
extern int g_ptr_target;
struct Owner {
    void* m_p0;
    char _pad4[0xd0];
    int m_d4;
    int m_d8;
    int m_dc;
    int m_e0;
    unsigned char m_e4;
    char _padE5[3];
    int m_e8;
    int m_ec;
    int m_f0;
    int m_f4;
    int m_arr1[6];
    int m_110;
    int m_114;
    void Helper();
    Owner* Init();
};
Owner* Owner::Init() {
    Helper();
    m_d4 = 0;
    m_d8 = 0;
    m_dc = 0;
    m_e0 = 0;
    m_ec = 0;
    m_f0 = 0;
    m_e4 = 0;
    m_p0 = &g_ptr_target;
    int* p1 = &m_arr1[0];
    int* p2 = &m_arr1[0];
    for (int i = 0; i < 6; i++) p1[i] = 0;
    for (int i = 0; i < 6; i++) p2[i] = 0;
    m_f4 = 0;
    m_110 = 0;
    m_114 = 0;
    return this;
}
