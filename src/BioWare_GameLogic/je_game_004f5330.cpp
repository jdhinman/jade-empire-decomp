// Function: je_game_004f5330
// Address:  0x004f5330 (183 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:18:11.480Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004f5330
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004F5330, 183 bytes, 2 stack args, ret 0x8) that replaces and optionally initializes an owned polymorphic animation/resource controller stored at offset +0x300 on the parent game logic object. If the existing pointer at [this+0x300] is non-null, it invokes the scalar deleting destructor at vtable offset +0x04 (slot 1, passing flag 1) to free the previous instance. It then allocates a new 0x58-byte derived object via operator new (je_crt_006b27aa) under an MSVC /EHsc SEH unwind frame (fs:0x0, state 0 during construction so allocation is freed if the base constructor throws). When allocation succeeds, the inlined derived constructor invokes the external base constructor (je_anim_004fede0), installs the derived vftable pointer at +0x00, and sets the 8-bit type/mode tag at offset +0x50 to 5; if allocation returns null, null is stored at [this+0x300]. After leaving the EH scope (state -1), it queries the 16-byte resource reference argument via je_res_00654ed0 (IsValid). If valid, it reloads [this+0x300] and calls virtual method slot 6 (vtable+0x18), copying the 16-byte resource reference by value onto the stack as four 32-bit dwords alongside the second 32-bit argument. Note that if operator new fails while resRef is valid, reloading [this+0x300] would dereference null.
 */

#include "je_common.h"

struct ResRef16 {
    char m_szName[16];
    int32_t IsValid() const;
};

struct AnimBase {
    uint8_t m_pad04[0x4c];

    AnimBase();
    virtual void vfn_00();
    virtual ~AnimBase();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void LoadResource(ResRef16 resRef, uint32_t param);
};

struct AnimDerived : public AnimBase {
    uint8_t m_nType;
    uint8_t m_pad51[7];

    AnimDerived() {
        m_nType = 5;
    }
};

struct GameLogicObj {
    uint8_t m_pad000[0x300];
    AnimBase *m_pAnim;

    void sub_004f5330(const ResRef16 &resRef, uint32_t param);
};

void GameLogicObj::sub_004f5330(const ResRef16 &resRef, uint32_t param) {
    if (m_pAnim != 0) {
        delete m_pAnim;
    }
    m_pAnim = new AnimDerived();
    if (resRef.IsValid()) {
        m_pAnim->LoadResource(resRef, param);
    }
}
