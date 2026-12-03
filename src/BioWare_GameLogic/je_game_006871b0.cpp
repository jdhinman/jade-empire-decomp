// Function: je_game_006871b0
// Address:  0x006871b0 (152 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-12-03T15:28:33.714Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_006871b0
/*
 * Notes:
 * je_game_006871b0 (BioWare_GameLogic.cpp, 152B, __thiscall 0 args, returns this) is a straight-line object reset/initializer with no branches and no EBP frame. It calls a no-arg Init helper (je_game_00686240), zeroes D4/D8/DC/E0/EC/F0 plus E4 byte flag, installs a global/static address at [this] (vtable-like pointer or singleton link matching <addr> relocation), zeroes F8/FC/100/104/108/10C twice (duplicate dead stores the original compiler emitted verbatim — MSVC 2003 /O2 kept both), then zeroes F4/110/114 and returns this in EAX. The E8 dword is intentionally untouched (hole). Repro required: reserved int at E8, all assigned fields volatile to preserve program order and defeat dead-store elimination, void* volatile for the pointer itself (volatile void* pins the pointee, not the pointer, and lets the store sink to the epilogue), and This* return for mov eax,esi. 0x80-byte frame functions in this TU use large stack buffers; this one uses none, only regs ESI/EBX/EDI with callee-saved discipline.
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
