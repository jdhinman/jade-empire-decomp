// Function: je_game_0046f1a0
// Address:  0x0046f1a0 (131 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:18:04.039Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0046f1a0
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall reset/rebind method (VA 0x0046F1A0, 131 bytes, ret 0x4) on a 44-byte game resource node object. When the active data field at offset +0x10 is non-zero, it queries the passed owner object vtable slot +0x84 for an allocator interface, logs an assertion at source line 0x135 (309) through the global assertion logger (`[g_pAssertSystem+0x8]`) if the returned allocator pointer is null, and then invokes the allocator release helper with tag/size 0x1F50. Unconditionally reinitializes the node header (+0x00) and state (+0x18) from global defaults, zeroes the 16-bit flag word (+0x04) and seven 32-bit fields (+0x08..+0x24), and binds the new owner pointer at +0x28.
 */

#include "je_common.h"

struct AssertLogger {
    void Report(int32_t line, const char *file, const char *expr);
};

struct AssertSystem {
    uint32_t pad00;
    uint32_t pad04;
    AssertLogger *logger;
};

struct BlockAllocator {
    void FreeBlock(int32_t tag);
};

struct OwnerVtable {
    virtual void vfn_00();
    virtual void vfn_04();
    virtual void vfn_08();
    virtual void vfn_0c();
    virtual void vfn_10();
    virtual void vfn_14();
    virtual void vfn_18();
    virtual void vfn_1c();
    virtual void vfn_20();
    virtual void vfn_24();
    virtual void vfn_28();
    virtual void vfn_2c();
    virtual void vfn_30();
    virtual void vfn_34();
    virtual void vfn_38();
    virtual void vfn_3c();
    virtual void vfn_40();
    virtual void vfn_44();
    virtual void vfn_48();
    virtual void vfn_4c();
    virtual void vfn_50();
    virtual void vfn_54();
    virtual void vfn_58();
    virtual void vfn_5c();
    virtual void vfn_60();
    virtual void vfn_64();
    virtual void vfn_68();
    virtual void vfn_6c();
    virtual void vfn_70();
    virtual void vfn_74();
    virtual void vfn_78();
    virtual void vfn_7c();
    virtual void vfn_80();
    virtual BlockAllocator *GetAllocator();
};

extern AssertSystem *g_pAssertSystem;
extern const char g_szAssertFile[];
extern const char g_szAssertExpr[];
extern uint32_t g_nDefaultHeader;
extern uint32_t g_nDefaultState;

struct GameResourceNode {
    uint32_t m_nHeader;
    uint16_t m_wFlags;
    uint16_t m_wPad06;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    uint32_t m_nActiveData;
    uint32_t m_nField14;
    uint32_t m_nState;
    uint32_t m_nField1C;
    uint32_t m_nField20;
    uint32_t m_nField24;
    OwnerVtable *m_pOwner;

    void sub_0046f1a0(OwnerVtable *owner);
};

void GameResourceNode::sub_0046f1a0(OwnerVtable *owner) {
    if (m_nActiveData != 0) {
        if (owner->GetAllocator() == 0) {
            g_pAssertSystem->logger->Report(0x135, g_szAssertFile, g_szAssertExpr);
        }
        owner->GetAllocator()->FreeBlock(0x1f50);
    }
    m_nHeader = g_nDefaultHeader;
    m_nState = g_nDefaultState;
    m_wFlags = 0;
    m_nField0C = 0;
    m_nActiveData = 0;
    m_nField14 = 0;
    m_nField1C = 0;
    m_nField20 = 0;
    m_nField24 = 0;
    m_nField08 = 0;
    m_pOwner = owner;
}
