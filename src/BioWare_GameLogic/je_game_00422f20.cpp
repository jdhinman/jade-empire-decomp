// Function: je_game_00422f20
// Address:  0x00422f20 (171 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:04:20.173Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00422f20
/*
 * Notes:
 * BioWare_GameLogic.cpp virtual destructor sub_00422f20::~sub_00422f20() (VA 0x00422F20, 171 bytes, 56 instructions, __thiscall with `this` in ECX and 0 stack arguments). Class hierarchy & vtables: inherits from an intermediate base class `MidBase` (with an inlined empty virtual destructor) which derives from `RootBase` (out-of-line virtual destructor at `je_render_005dea50`). On entry, the destructor sets up standard MSVC .NET 2003 `/EHsc` SEH unwinding (`fs:0x0`), stores `this` in the local EH spill slot (`[esp+0x8]`), writes the derived vftable pointer at `+0x00`, and sets EH state to `1` to guard both `MidBase` (state 0) and `m_member38` (state 1). Struct layout & behavior: if the pointer at `+0x28` (`m_pObj28`) is non-null, it invokes `je_game_004e8c80(0x1071)` (`__thiscall`) to release/unregister the handle. Next, the inlined destructor of the embedded registration node at `+0x38` (`MemberAt38`) checks its owner list pointer (`[this+0x38]`); when non-null, it removes `&this->m_member38` from `OwnerList` (`+0x04`: `MemberAt38** m_pData`, `+0x08`: `int32_t m_nCount`) via a linear `IndexOf` scan returning `-1` on miss, decrements `m_nCount`, and shifts trailing elements down by one slot. Finally, because `~MemberAt38()` contains no throwing calls, MSVC eliminates the intermediate EH state `0` store, sets EH state directly to `-1`, restores the `MidBase` vftable at `[this+0x00]`, and calls `RootBase::~RootBase()` (`je_render_005dea50`) before tearing down the SEH frame. Edge cases: safely skips both the `0x1071` release when `+0x28` is null and list removal when `+0x38` is null; note that `OwnerList::Remove` assumes the registered node exists in `m_pData` and decrements `m_nCount` unconditionally after `IndexOf`.
 */

#include "je_common.h"

struct Obj28 {
    void Release(uint32_t tag);
};

struct MemberAt38;

struct OwnerList {
    uint32_t m_nField00;
    MemberAt38** m_pData;
    int32_t m_nCount;

    __forceinline int32_t IndexOf(MemberAt38* elem) {
        for (int32_t i = 0; i < m_nCount; ++i) {
            if (m_pData[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void Remove(MemberAt38* elem) {
        int32_t idx = IndexOf(elem);
        m_nCount--;
        for (int32_t i = idx; i < m_nCount; ++i) {
            m_pData[i] = m_pData[i + 1];
        }
    }
};

struct MemberAt38 {
    OwnerList* m_pList;

    __forceinline ~MemberAt38() {
        if (m_pList != 0) {
            m_pList->Remove(this);
        }
    }
};

struct RootBase {
    virtual ~RootBase();
};

struct MidBase : public RootBase {
    virtual ~MidBase() {}
};

struct sub_00422f20 : public MidBase {
    uint32_t m_pad04[9];
    Obj28* m_pObj28;
    uint32_t m_pad2C[3];
    MemberAt38 m_member38;

    virtual ~sub_00422f20();
};

sub_00422f20::~sub_00422f20() {
    if (m_pObj28 != 0) {
        m_pObj28->Release(0x1071);
    }
}
