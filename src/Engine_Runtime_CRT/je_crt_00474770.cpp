// Function: je_crt_00474770
// Address:  0x00474770 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T23:26:52.676Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00474770
/*
 * Notes:
 * CAnimDataTable::~CAnimDataTable (Engine_Runtime_CRT.cpp) is the destructor for a 0x3c-byte five-channel resource/animation data buffer container embedded at offset +0xa0 inside a CRes-derived animation resource class. It releases all five dynamically allocated channel buffers before the enclosing resource tears down its CRes base class.
 * 
 * Parameters & Layout:
 * - `this` (ECX, __thiscall): pointer to the CAnimDataTable instance (0x3c bytes total; initialized by the immediately preceding constructor which zeroes +0x00..+0x20 and +0x38, and sets five metadata indices at +0x24..+0x34 to -1).
 * - `m_pChannelBuffer0` (+0x0c, void*): first heap-allocated channel buffer.
 * - `m_pChannelBuffer1` (+0x10, void*): second heap-allocated channel buffer.
 * - `m_pChannelBuffer2` (+0x14, void*): third heap-allocated channel buffer.
 * - `m_pChannelBuffer3` (+0x18, void*): fourth heap-allocated channel buffer.
 * - `m_pChannelBuffer4` (+0x1c, void*): fifth heap-allocated channel buffer.
 * 
 * Algorithm & Edge Cases:
 * - Calls global `operator delete` sequentially on each of the five buffer pointers in ascending offset order (+0x0c through +0x1c).
 * - Relies on `operator delete(NULL)` being a safe no-op for any unallocated channels (no explicit null checks or pointer zeroing are performed).
 * 
 * Compiler Codegen:
 * - MSVC 7.1 (/O2 /Oy) saves `this` in `esi`, cycles scratch registers (`eax`, `ecx`, `edx`, `eax`, `ecx`) across the five cdecl `operator delete` calls, and defers stack cleanup into a single coalesced `add esp, 0x14` before `pop esi; ret`.
 */

#include "je_common.h"

class CAnimDataTable {
public:
    unsigned char m_pad000[0xc];
    void* m_pChannelBuffer0;
    void* m_pChannelBuffer1;
    void* m_pChannelBuffer2;
    void* m_pChannelBuffer3;
    void* m_pChannelBuffer4;

    ~CAnimDataTable();
};

CAnimDataTable::~CAnimDataTable() {
    operator delete(m_pChannelBuffer0);
    operator delete(m_pChannelBuffer1);
    operator delete(m_pChannelBuffer2);
    operator delete(m_pChannelBuffer3);
    operator delete(m_pChannelBuffer4);
}
