// Function: je_game_00422ae0
// Address:  0x00422ae0 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:35.024Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00422ae0
/*
 * Notes:
 * Purpose: Complete virtual destructor for a derived BioWare_GameLogic.cpp class (VA 0x00422AE0, 171 bytes, 56 instructions) that unregisters an event/tag ID (0x106E) from a subsystem pointer at +0x28, detaches an embedded intrusive-list link member at +0x38 from its owning pointer array via linear search and left-shift removal, and then tears down its polymorphic base class hierarchy.
 * 
 * Struct Layout & Offsets:
 * - +0x00: vtable pointer (set to sub_00422ae0 vftable on entry, then switched to Base vftable before invoking GrandBase::~GrandBase at je_render_005dea50).
 * - +0x28: Helper28* m_p28 — optional non-owning manager/notifier pointer; if non-null, invokes __thiscall je_game_004e8c80(0x106E).
 * - +0x38: Member38 m_member38 — embedded link subobject whose first field (+0x00, i.e., object+0x38) is MemberList* m_pOwner. MemberList layout has Member38** m_pData at +0x04 and int32_t m_nCount at +0x08.
 * 
 * ABI & Codegen Rationale: Implicit __thiscall (this in ECX, 0 stack args, plain ret). Under MSVC .NET 2003 /O2 /Ob2 /EHsc, two direct destructible subobjects (Base at EH state 0, m_member38 at EH state 1) produce an fs:0x0 SEH frame saving this at [esp+0x8] and initializing EH state [esp+0x14] to 1 across the potentially-throwing call to je_game_004e8c80. Because the inlined ~Member38() performs no potentially-throwing calls, MSVC omits the intermediate state-0 store and transitions [esp+0x14] directly to -1 before switching the vptr to Base and calling GrandBase::~GrandBase(). Splitting removal into Find(this) returning -1 on miss followed by RemoveAt(idx) (--m_nCount and shift loop) reproduces the exact edi count hoisting, loop reloads of [eax+0x4]/[eax+0x8], and ebx/esi/edi register allocation.
 * 
 * Edge Cases: Null m_p28 skips je_game_004e8c80; null m_pOwner skips list removal. If m_member38 is not found in a non-empty list, Find returns -1 and RemoveAt unconditionally decrements m_nCount and shifts starting from index -1 (an unchecked release-build invariant assuming registered links always exist in m_pOwner).
 */

#include "je_common.h"

struct Helper28 {
    void Notify(int32_t id);
};

struct Member38;

struct MemberList {
    uint32_t m_unk00;
    Member38** m_pData;
    int32_t m_nCount;

    __forceinline int32_t Find(Member38* item) {
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_pData[i] == item) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void RemoveAt(int32_t idx) {
        --m_nCount;
        for (int32_t i = idx; i < m_nCount; ++i) {
            m_pData[i] = m_pData[i + 1];
        }
    }

    __forceinline void Remove(Member38* item) {
        RemoveAt(Find(item));
    }
};

struct Member38 {
    MemberList* m_pOwner;
    __forceinline ~Member38() {
        if (m_pOwner != 0) {
            m_pOwner->Remove(this);
        }
    }
};

struct GrandBase {
    uint8_t m_pad04[0x24];
    Helper28* m_p28;
    uint8_t m_pad2c[0x0c];
    virtual ~GrandBase();
};

struct Base : public GrandBase {
    virtual ~Base() {}
};

struct sub_00422ae0 : public Base {
    Member38 m_member38;
    virtual ~sub_00422ae0();
};

sub_00422ae0::~sub_00422ae0() {
    if (m_p28 != 0) {
        m_p28->Notify(0x106e);
    }
}
