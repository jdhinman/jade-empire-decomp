// Function: je_crt_0055bc70
// Address:  0x0055bc70 (136 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:53:49.428Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055bc70
/*
 * Notes:
 * sub_0055bc70 (VA 0x0055bc70, 136 bytes) is a derived UI panel/screen C++ constructor (__thiscall, 1 stack argument `parent`, ret 0x4, returning `this` in EAX). It constructs its 0xd4-byte base class (je_crt_0051d150, containing a 4-byte vftable pointer at +0x00 and 0xd0 bytes of base state at +0x04..+0xd3), installs the derived class vftable pointer at [this+0x00], and clears 7 consecutive 4-byte control/slot pointers spanning +0xd4..+0xec (28 bytes) via intrinsic memset. Next, it initializes a 16-byte stack-allocated resource reference (CResRef-sized POD without a destructor) via je_res_00656c00, passes its address to the UI layout loader je_ui_0051b970, and finalizes widget binding via je_crt_0051d390. Under MSVC .NET 2003 (/O2 /Oi /EHsc /GS), the base class virtual destructor establishes an EH state-0 unwind frame (saving `this` at [esp+0x4] in the 0x14-byte local frame) so any exception thrown during resource setup or layout loading cleanly destroys the base subobject; representing the 16-byte stack ResRef without a raw char[] array matches the original binary's omission of a /GS security cookie. Edge cases: passing a null or invalid layout resource name relies on je_res_00656c00 and je_ui_0051b970 for validation, and exceptions after base construction unwind BasePanel without leaking partially initialized derived state.
 */

#include "je_common.h"
#include <string.h>

struct ResRefLocal {
    uint32_t m_words[4];
    void Set(const char* name);
};

struct BasePanel {
    uint8_t m_baseData[0xd0];
    BasePanel(void* parent);
    virtual ~BasePanel();
    void LoadLayout(const ResRefLocal& resRef);
    void InitControls();
};

struct sub_0055bc70 : public BasePanel {
    void* m_slots[7];
    sub_0055bc70(void* parent);
    virtual ~sub_0055bc70();
};

sub_0055bc70::sub_0055bc70(void* parent)
    : BasePanel(parent)
{
    memset(m_slots, 0, sizeof(m_slots));
    ResRefLocal resRef;
    resRef.Set("panel");
    LoadLayout(resRef);
    InitControls();
}
