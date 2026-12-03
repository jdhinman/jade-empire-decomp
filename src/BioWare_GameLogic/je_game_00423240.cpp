// Function: je_game_00423240
// Address:  0x00423240 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:49.597Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00423240
/*
 * Notes:
 * BioWare_GameLogic.cpp virtual destructor (VA 0x00423240, 171 bytes, 56 instructions, __thiscall with 0 stack arguments) for a polymorphic game-logic object derived from a render-layer base class. Object layout: +0x00 vtable pointer (overwritten with the derived vftable on entry and restored to the base vftable before base cleanup); +0x04..+0x27 base class fields; +0x28 pointer to a notification/event target (if non-null, invokes je_game_004e8c80 with code 0x1072); +0x2C..+0x37 derived fields; +0x38 embedded TrackedRef member holding a pointer to a RefListOwner whose array pointer is at +0x04 and signed element count is at +0x08. Under MSVC .NET 2003 /EHsc, the SEH unwind state starts at 1 (covering both RenderBase at state 0 and m_ref at state 1) and transitions directly to -1 before invoking RenderBase cleanup (je_render_005dea50), because the inlined ~TrackedRef performs no throwing calls. Edge case: RefListOwner::Remove passes the IndexOf result (-1 if missing) directly into DelIndex, which unconditionally decrements m_nCount before shifting trailing pointers; if a dangling TrackedRef is absent from a non-empty list, index -1 would shift element[0] into element[-1].
 */

#include "je_common.h"

struct NotifyTarget {
    void Notify(int32_t code);
};

struct TrackedRef;

struct RefListOwner {
    uint32_t m_nField00;
    TrackedRef **m_pElements;
    int32_t m_nCount;

    __forceinline int32_t IndexOf(TrackedRef *ref) {
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_pElements[i] == ref) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void DelIndex(int32_t idx) {
        m_nCount--;
        for (int32_t i = idx; i < m_nCount; ++i) {
            m_pElements[i] = m_pElements[i + 1];
        }
    }

    __forceinline void Remove(TrackedRef *ref) {
        DelIndex(IndexOf(ref));
    }
};

struct TrackedRef {
    RefListOwner *m_pOwner;

    __forceinline ~TrackedRef() {
        if (m_pOwner != 0) {
            m_pOwner->Remove(this);
        }
    }
};

struct RenderBase {
    uint32_t m_pad04[9];
    void CleanupBase();
    virtual ~RenderBase() {
        CleanupBase();
    }
};

struct sub_00423240 : public RenderBase {
    NotifyTarget *m_pNotify;
    uint32_t m_pad2C[3];
    TrackedRef m_ref;

    virtual ~sub_00423240();
};

sub_00423240::~sub_00423240() {
    if (m_pNotify != 0) {
        m_pNotify->Notify(0x1072);
    }
}
