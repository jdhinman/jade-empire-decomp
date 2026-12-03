// Function: je_game_00453c60
// Address:  0x00453c60 (147 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:46:11.255Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00453c60
/*
 * Notes:
 * Purpose: Destructor for a polymorphic container/holder class in Jade Empire (BioWare_GameLogic.cpp). On entry it restores its own vftable pointer, invokes member teardown helper je_crt_00453ad0 (thiscall, 0 args), conditionally frees a tracked polymorphic object and its pointer buffer, and finally destroys an owned buffer member at +0x24.
 * 
 * Struct layout and offsets:
 * - +0x00 (4 B): vftable pointer, written at destructor entry.
 * - +0x10 (1 B): bool m_bOwnsObj; gates invoking the virtual scalar deleting destructor (vtable[0](1)) on *m_ppObj.
 * - +0x14 (4 B): IVirtualObj** m_ppObj; heap buffer freed via operator delete (je_crt_006b2306) and cleared to 0.
 * - +0x18 (4 B): uint32_t m_nCount; cleared to 0 after freeing m_ppObj.
 * - +0x24 (4 B): OwnedBuffer m_buf (char* data); member with non-trivial destructor calling operator delete if non-null.
 * - +0x28 (4 B): uint32_t m_nSkipFree; when non-zero, skips deleting *m_ppObj and m_ppObj while still running Cleanup() and destroying m_buf.
 * 
 * ABI and codegen rationale: Uses implicit MSVC __thiscall (this in ECX, 0 stack args, plain ret) under /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope. Because m_buf has a non-trivial destructor and both Cleanup() and the virtual destructor may throw, MSVC 2003 emits a standard fs:0x0 SEH unwind frame storing this at [esp+0x4], setting EH state 0 across the body, and interleaving the EH state reset (-1) between the inlined null test on [esi+0x24] and its conditional branch.
 * 
 * Edge cases: If m_nSkipFree == 0 and m_ppObj is null, operator delete(0) is still called (standard no-op) and m_ppObj/m_nCount are zeroed. Modders must ensure *m_ppObj implements a virtual destructor at vtable[0] whenever m_bOwnsObj is true.
 */

#include "je_common.h"

struct IVirtualObj {
    virtual ~IVirtualObj();
};

struct OwnedBuffer {
    char* data;
    ~OwnedBuffer() {
        if (data != 0) {
            delete data;
        }
    }
};

class sub_00453c60 {
public:
    virtual void Dummy();
    void Cleanup();
    ~sub_00453c60();

    uint32_t m_pad04[3];
    bool m_bOwnsObj;
    uint8_t m_pad11[3];
    IVirtualObj** m_ppObj;
    uint32_t m_nCount;
    uint32_t m_pad1C[2];
    OwnedBuffer m_buf;
    uint32_t m_nSkipFree;
};

sub_00453c60::~sub_00453c60() {
    Cleanup();
    if (m_nSkipFree == 0) {
        if (m_ppObj != 0 && *m_ppObj != 0 && m_bOwnsObj) {
            delete *m_ppObj;
        }
        delete m_ppObj;
        m_ppObj = 0;
        m_nCount = 0;
    }
}
