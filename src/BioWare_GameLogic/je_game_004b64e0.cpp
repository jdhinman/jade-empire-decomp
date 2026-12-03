// Function: je_game_004b64e0
// Address:  0x004b64e0 (591 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:09:35.917Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b64e0
/*
 * Notes:
 * Purpose: CGameCreature::sub_004b64e0 (BioWare_GameLogic.cpp, VA 0x004b64e0, 591 bytes) is a __thiscall initialization/reset routine invoked on a creature/actor instance (e.g., from je_anim_004e61f0). It first delegates to the base initialization method (je_game_004d80d0), zeros two embedded 3D vectors at +0x3e4 and +0x3f0, and invokes the render helper je_render_005e4e30(&g_renderTarget, 6, 6, 3.0f). It then resets gameplay, animation, physics, and AI scalar fields across the object: clearing bit 1 (mask 0x2) and later bit 4 (mask 0x10) of the 32-bit CObjectFlags bitfield wrapper at +0x04; setting sentinel -1 indices at +0x38, +0x4cc, +0x4d0, and +0x584; float defaults 0.5f (+0x380), 1.0f (+0x480, +0x570), and 1000000.0f (+0x538); flags/counts 0x7f (+0x4e8) and 1 (+0x540, +0x61c, +0x7ac); 16-bit counters at +0x384 and +0x4f6; and copying the external default state/object ID global into +0x77c.
 * 
 * Heap allocations and subobjects: The function allocates three heap-owned helper objects via global operator new (je_crt_006b27aa): (1) a 0x178-byte UI/panel object at +0x620 constructed via je_ui_0043d7b0, (2) a 0x60-byte combat/behavior helper at +0x574 constructed with `this` via je_game_004b60e0, and (3) a 0x30-byte target tracker at +0x578 whose inlined constructor stores `this` at +0x00, assigns g_invalidHandle to +0x04 (including a self-assignment check `this != &rhs`), sets +0x10 to -1, and zeros remaining fields (+0x08..+0x2c, skipping +0x1c). It also initializes an embedded subobject at +0x58c by calling je_game_0046f1a0(this).
 * 
 * ABI, SEH, and codegen notes: Compiled with MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope). The SEH frame (fs:0x0, frame size 0x10) arises strictly from `/EHsc` unwind protection around the external throwing constructor `new CCreatureUiPanel()` (+0x620), which saves the raw allocation pointer at `[esp+0xc]` and toggles EH state between 0 and -1; the subsequent `new CCreatureCombatHelper(this)` and inlined `new CCreatureTargetTracker(this)` are non-throwing (`throw()`), so no further EH state transitions occur. Assigning a default-constructed `Vec3Type()` temporary to +0x3f0 reproduces the 12-byte stack temporary zeroed at `[esp+0x20..0x28]` alongside the 4-byte EH save slot (`sub esp, 0x10`). Wrapping the flags word at +0x04 in `CObjectFlags` with an inline `Clear()` method preserves the exact instruction schedule of `and [esi+4], ~2` and `push 0x178` after the +0x4c8..+0x4d0 stores, and declaring `g_defaultStateId` as `extern` prevents MSVC from hoisting its load above `[esi+0x7ac] = 1`. Edge cases: each `operator new` result is null-checked before construction and yields nullptr on allocation failure without dereferencing null.
 */

#include "je_common.h"

class CGameCreature;

extern "C" void __cdecl je_render_005e4e30(void* pTarget, int32_t nA, int32_t nB, float fVal);

struct CObjectHandle {
    uint32_t m_nId;
    CObjectHandle& operator=(const CObjectHandle& rhs) {
        if (this != &rhs) {
            m_nId = rhs.m_nId;
        }
        return *this;
    }
};

extern uint32_t g_renderTarget;
extern CObjectHandle g_invalidHandle;
extern uint32_t g_defaultStateId;

class CCreatureUiPanel {
public:
    uint8_t m_data[0x178];
    CCreatureUiPanel();
};

class CCreatureCombatHelper {
public:
    uint8_t m_data[0x60];
    CCreatureCombatHelper(CGameCreature* pOwner) throw();
};

class CCreatureTargetTracker {
public:
    CGameCreature* m_pOwner;
    CObjectHandle m_hTarget;
    uint32_t m_nField08;
    uint32_t m_nField0c;
    int32_t  m_nField10;
    uint32_t m_nField14;
    uint32_t m_nField18;
    uint32_t m_nField1c;
    uint32_t m_nField20;
    uint32_t m_nField24;
    uint32_t m_nField28;
    uint32_t m_nField2c;

    CCreatureTargetTracker(CGameCreature* pOwner) throw() {
        m_pOwner = pOwner;
        m_hTarget = g_invalidHandle;
        m_nField08 = 0;
        m_nField0c = 0;
        m_nField10 = -1;
        m_nField14 = 0;
        m_nField18 = 0;
        m_nField20 = 0;
        m_nField24 = 0;
        m_nField28 = 0;
        m_nField2c = 0;
    }
};

class CCreatureSubComponent {
public:
    uint8_t m_data[0x2c];
    void Init(CGameCreature* pOwner) throw();
};

struct Vec3Type {
    float x, y, z;
    Vec3Type() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CObjectFlags { uint32_t m_bits; void Clear(uint32_t mask) { m_bits &= ~mask; } };

class CGameCreature {
public:
    uint8_t pad_000[0x04];
    CObjectFlags m_flags;          // 0x004
    uint8_t pad_008[0x30];
    int32_t m_nField38;            // 0x038
    uint8_t pad_03c[0x31c];
    uint32_t m_nField358;          // 0x358
    uint8_t pad_35c[0x24];
    float m_fField380;             // 0x380
    uint16_t m_wField384;          // 0x384
    uint8_t pad_386[0x5a];
    uint32_t m_nField3e0;          // 0x3e0
    Vec3Type m_vField3e4;          // 0x3e4
    Vec3Type m_vField3f0;          // 0x3f0
    uint8_t pad_3fc[0x54];
    uint32_t m_nField450;          // 0x450
    uint32_t m_nField454;          // 0x454
    uint32_t m_nField458;          // 0x458
    uint8_t pad_45c[0x24];
    float m_fField480;             // 0x480
    uint8_t pad_484[0x44];
    uint32_t m_nField4c8;          // 0x4c8
    int32_t m_nField4cc;           // 0x4cc
    int32_t m_nField4d0;           // 0x4d0
    uint8_t pad_4d4[0x14];
    uint32_t m_nField4e8;          // 0x4e8
    uint32_t m_nField4ec;          // 0x4ec
    uint8_t pad_4f0[0x06];
    uint16_t m_wField4f6;          // 0x4f6
    uint8_t pad_4f8[0x28];
    uint32_t m_nField520;          // 0x520
    uint32_t m_nField524;          // 0x524
    uint8_t pad_528[0x08];
    uint32_t m_nField530;          // 0x530
    uint32_t m_nField534;          // 0x534
    float m_fField538;             // 0x538
    uint32_t m_nField53c;          // 0x53c
    uint32_t m_nField540;          // 0x540
    uint32_t m_nField544;          // 0x544
    uint32_t m_nField548;          // 0x548
    uint8_t pad_54c[0x24];
    float m_fField570;             // 0x570
    CCreatureCombatHelper* m_pCombatHelper; // 0x574
    CCreatureTargetTracker* m_pTargetTracker; // 0x578
    uint8_t pad_57c[0x08];
    int32_t m_nField584;           // 0x584
    uint32_t m_nField588;          // 0x588
    CCreatureSubComponent m_subComponent; // 0x58c
    uint32_t m_nField5b8;          // 0x5b8
    uint32_t m_nField5bc;          // 0x5bc
    uint32_t m_nField5c0;          // 0x5c0
    uint32_t m_nField5c4;          // 0x5c4
    uint8_t pad_5c8[0x4c];
    uint32_t m_nField614;          // 0x614
    uint8_t pad_618[0x04];
    uint32_t m_nField61c;          // 0x61c
    CCreatureUiPanel* m_pUiPanel;  // 0x620
    uint32_t m_nField624;          // 0x624
    uint8_t pad_628[0x04];
    uint32_t m_nField62c;          // 0x62c
    uint8_t pad_630[0x10];
    uint32_t m_nField640;          // 0x640
    uint8_t pad_644[0x10];
    uint32_t m_nField654;          // 0x654
    uint8_t pad_658[0x10];
    uint32_t m_nField668;          // 0x668
    uint8_t pad_66c[0xc0];
    uint32_t m_nField72c;          // 0x72c
    uint8_t pad_730[0x4c];
    uint32_t m_nField77c;          // 0x77c
    uint8_t pad_780[0x18];
    uint32_t m_nField798;          // 0x798
    uint32_t m_nField79c;          // 0x79c
    uint32_t m_nField7a0;          // 0x7a0
    uint8_t pad_7a4[0x08];
    uint32_t m_nField7ac;          // 0x7ac

    void InitBase() throw();
    void sub_004b64e0();
};

void CGameCreature::sub_004b64e0() {
    InitBase();
    m_vField3e4.y = 0.0f;
    m_vField3e4.x = 0.0f;
    m_vField3e4.z = 0.0f;
    m_vField3f0 = Vec3Type();
    je_render_005e4e30(&g_renderTarget, 6, 6, 3.0f);

    m_nField4c8 = 0;
    m_nField4cc = -1;
    m_nField4d0 = -1;
    m_flags.Clear(0x2u);
    m_nField5b8 = 0;
    m_nField5bc = 0;
    m_nField5c0 = 0;
    m_nField5c4 = 0;
    m_nField614 = 0;
    m_nField61c = 1;
    m_nField62c = 0;
    m_nField520 = 0;
    m_nField524 = 0;
    m_nField530 = 0;
    m_nField534 = 0;
    m_nField540 = 1;
    m_fField538 = 1000000.0f;
    m_nField53c = 0;
    m_nField454 = 0;
    m_nField458 = 0;
    m_nField450 = 0;
    m_nField4ec = 0;
    m_fField480 = 1.0f;
    m_nField4e8 = 0x7f;
    m_nField38 = -1;
    m_fField570 = 1.0f;

    m_pUiPanel = new CCreatureUiPanel();
    m_pCombatHelper = new CCreatureCombatHelper(this);
    m_pTargetTracker = new CCreatureTargetTracker(this);

    m_nField584 = -1;
    m_wField384 = 0;
    m_nField640 = 0;
    m_nField588 = 0;
    m_wField4f6 = 0;
    m_fField380 = 0.5f;
    m_nField654 = 0;
    m_nField624 = 0;
    m_subComponent.Init(this);

    m_flags.Clear(0x10u);
    m_nField72c = 0;
    m_nField358 = 0;
    m_nField544 = 0;
    m_nField548 = 0;
    m_nField668 = 0;
    m_nField798 = 0;
    m_nField79c = 0;
    m_nField7a0 = 0;
    m_nField3e0 = 0;
    m_nField7ac = 1;
    m_nField77c = g_defaultStateId;
}
