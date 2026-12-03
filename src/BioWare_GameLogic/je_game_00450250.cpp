// Function: je_game_00450250
// Address:  0x00450250 (180 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T14:05:58.563Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00450250
/*
 * Notes:
 * Purpose: sub_00450250 is a BioWare game-logic C++ class constructor (__thiscall, 1 stack argument pOwner, returns `this` in EAX, callee-cleaned `ret 0x4`) that initializes a 0x78+ byte object instance and validates that its owner pointer is non-null.
 * 
 * Struct Layout & Field Offsets:
 * - +0x00 (void*): Owner pointer assigned from arg1.
 * - +0x04, +0x08 (uint32_t): Initialized to 0xFFFF (sentinel invalid 16-bit IDs/handles).
 * - +0x0C (uint32_t): Zero-initialized.
 * - +0x10 (float): Initialized to 1.0f (0x3F800000), likely a scale or rate multiplier.
 * - +0x14..+0x23 (16 bytes): Embedded resource-reference member constructed via je_res_00654d20 with a trivial/absent destructor.
 * - +0x24 (uint32_t): Initialized to 1 (boolean flag or default count).
 * - +0x28 (uint32_t): Zero-initialized.
 * - +0x2C (int32_t): Initialized to -1 (0xFFFFFFFF, invalid index sentinel).
 * - +0x30, +0x34, +0x38, +0x3C (uint32_t): Zero-initialized state block (followed by uninitialized +0x40..+0x4F).
 * - +0x50, +0x58, +0x5C (uint32_t): Zero-initialized state fields (+0x54 untouched).
 * - +0x60 (float): Initialized to 1.0f (0x3F800000).
 * - +0x64 (uint32_t): Initialized to 1.
 * - +0x68..+0x73 (12 bytes): Embedded managed member constructed via je_crt_00653480 with a non-trivial destructor.
 * - +0x74 (uint32_t): Zero-initialized.
 * 
 * ABI, SEH & Codegen Rationale: Under MSVC .NET 2003 (/O2 /EHsc), the constructor installs an fs:0 SEH frame with initial state -1 and spills `this` to [esp+0xC]. Because the +0x14 member has no destructor, constructing it leaves the EH state at -1. Once the +0x68 member finishes constructing, the EH state transitions to 0 (`mov [esp+0x18], edi`) so that if the potentially-throwing debug assert call (`g_pDebugSystem->m_pLogger->ReportAssert(0x42, file, expr)`) raises an exception, only the +0x68 subobject is unwound. Constant coalescing reuses EAX across pairs (0xFFFF, 1.0f, 1) and EDI (0) across all zeroed fields, while restoring the SEH chain via ECX hoisted to the post-branch merge.
 * 
 * Edge Cases: Passing a NULL owner pointer triggers the global debug assertion at line 66 (0x42), but execution still proceeds to store NULL into +0x00 and initialize all remaining fields if the assertion handler returns rather than aborting. Callers and modders extending this class must preserve offsets +0x14 and +0x68 and leave the untouched padding/fields (+0x40..+0x4F, +0x54) safe for post-construction initialization.
 */

#include "je_common.h"

struct CDebugLogger {
    void ReportAssert(int line, const char* file, const char* expr);
};

struct CDebugSystem {
    uint32_t m_unk0;
    uint32_t m_unk4;
    CDebugLogger* m_pLogger;
};

extern CDebugSystem* g_pDebugSystem;

struct CMemberResRef {
    char m_data[16];
    CMemberResRef();
};

struct CMemberOwned {
    uint32_t m_data[3];
    CMemberOwned();
    ~CMemberOwned();
};

struct sub_00450250 {
    void* m_pOwner;
    uint32_t m_nField04;
    uint32_t m_nField08;
    uint32_t m_nField0C;
    float m_fField10;
    CMemberResRef m_resRef14;
    uint32_t m_nField24;
    uint32_t m_nField28;
    int32_t m_nField2C;
    uint32_t m_nField30;
    uint32_t m_nField34;
    uint32_t m_nField38;
    uint32_t m_nField3C;
    uint32_t m_pad40[4];
    uint32_t m_nField50;
    uint32_t m_pad54;
    uint32_t m_nField58;
    uint32_t m_nField5C;
    float m_fField60;
    uint32_t m_nField64;
    CMemberOwned m_owned68;
    uint32_t m_nField74;

    sub_00450250(void* pOwner);
};

sub_00450250::sub_00450250(void* pOwner) {
    if (pOwner == 0) {
        g_pDebugSystem->m_pLogger->ReportAssert(0x42, "BioWare_GameLogic.cpp", "pOwner != NULL");
    }
    m_nField04 = 0xffff;
    m_nField08 = 0xffff;
    m_fField60 = 1.0f;
    m_fField10 = 1.0f;
    m_nField0C = 0;
    m_nField30 = 0;
    m_nField38 = 0;
    m_nField3C = 0;
    m_nField34 = 0;
    m_nField50 = 0;
    m_nField58 = 0;
    m_nField5C = 0;
    m_nField28 = 0;
    m_nField74 = 0;
    m_nField24 = 1;
    m_nField64 = 1;
    m_pOwner = pOwner;
    m_nField2C = -1;
}
