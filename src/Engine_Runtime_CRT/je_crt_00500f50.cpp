// Function: je_crt_00500f50
// Address:  0x00500f50 (151 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:51:31.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00500f50
/*
 * Notes:
 * Engine_Runtime_CRT.cpp __thiscall derived class constructor (VA 0x00500F50, 151 bytes, plain ret, returns `this` in EAX) constructing a 0x98-byte polymorphic animation/resource node derived from a 0x6C-byte base class (`je_anim_004fede0`, with virtual destructor). Struct layout: `+0x00` vtable pointer (overwritten with derived vtable after base construction), `+0x50` uint8_t type tag (set to `0x08`), `+0x6C` 16-byte `CResRef` member (`m_res1`), `+0x7C` 20-byte embedded sub-object (`SubRes` containing a 16-byte `CResRef` at `+0x00` and a 32-bit field at `+0x10`, i.e., `+0x8C`), `+0x90` 32-bit field (zeroed before resref assignments), and `+0x94` 32-bit field (zeroed at end). ABI & codegen rationale: under MSVC .NET 2003 `/EHsc`, `fs:0x0` SEH frame with 0x14-byte local frame holds saved `this` (`[esp+0x10]`, for unwinding `~AnimBase` once EH state transitions from `-1` to `0` after `je_anim_004fede0`) plus a reused 16-byte hidden sret buffer (`[esp+0x14]`) for `CResRef::operator=(const char*)` (`je_res_00655210`, returning `CResRef` by value). Inlining `SubRes::SubRes()` emits `mov DWORD PTR [edi+0x10], ebp`, increasing live-range weight of `esi+0x7c` so register allocation assigns `edi` to `+0x7c` and `ebx` to `+0x6c`. Edge cases: if `CResRef` default construction (`je_res_00654d20`) or assignment (`je_res_00655210`) throws, EH state 0 unwinds `AnimBase::~AnimBase`; `m_sub.m_val` (`+0x8C`) is zeroed both in `SubRes()` and explicitly after the opaque `operator=` calls.
 */

#include "je_common.h"

struct ResRef {
    char m_resRef[16];
    ResRef();
    ResRef operator=(const char* sz);
};

struct SubRes {
    ResRef m_res;
    uint32_t m_val;
    SubRes() : m_val(0) {}
};

struct AnimBase {
    uint8_t m_pad04[0x4c];
    uint8_t m_nType;
    uint8_t m_pad51[0x1b];
    AnimBase();
    virtual ~AnimBase();
};

struct sub_00500f50 : public AnimBase {
    ResRef m_res1;
    SubRes m_sub;
    uint32_t m_field90;
    uint32_t m_field94;
    sub_00500f50();
    virtual ~sub_00500f50();
};

sub_00500f50::sub_00500f50()
    : AnimBase()
    , m_res1()
    , m_sub()
    , m_field90(0)
{
    m_nType = 8;
    m_res1 = "";
    m_sub.m_res = "";
    m_sub.m_val = 0;
    m_field94 = 0;
}
