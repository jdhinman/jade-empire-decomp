// Function: je_game_004e2930
// Address:  0x004e2930 (143 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:38:02.170Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e2930
/*
 * Notes:
 * BioWare_GameLogic.cpp __thiscall method (VA 0x004E2930, 143 bytes, 0 stack args, ret) that updates a sound emitter's 3D audio position from its owning game object. First checks the 32-bit global audio/engine flag at [g_pEngineState+0x260]; if zero, it returns immediately without touching the owner or audio state. Otherwise, it fetches the owner's position via an inlined OwnerObject::GetPosition() returning const Vector3& on [this+0x30]: this invokes vtable slot 29 (+0x74) to obtain PositionData*, reports an assertion at source line 0xE3 (227) through [g_pAssertSystem+0x08] (je_res_006531f0) if null, and re-invokes vtable +0x74 to read Vector3 position at offset +0x04. Returning const Vector3& causes MSVC 2003 to emit add eax, 0x4, hold the inlined owner pointer in ESI across the assert, scalar-replace pos.x/pos.y into ESI/EBX while storing pos.z at [esp+0x14] in the 12-byte local frame, and reload [edi+0x30] before calling vtable slot 13 (+0x34). When vtable +0x34 returns zero, pos.z is incremented by 0.5f using x87 fld/fadd/fstp before passing pos by value (12 bytes on stack) to this->SetAudioPosition(Vector3) (je_audio_00676960). Edge case: if vtable +0x74 returns null, execution logs the assertion and still dereferences the second vtable +0x74 return value at +0x04.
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

struct EngineState {
    uint8_t pad00[0x260];
    int32_t audioEnabled;
};

struct PositionData {
    uint32_t pad00;
    Vector3 position;
};

struct OwnerObject {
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
    virtual int32_t IsPositionAdjusted();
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
    virtual PositionData *GetPositionData();

    const Vector3 &GetPosition() {
        if (GetPositionData() == 0) {
            extern AssertSystem *g_pAssertSystem;
            extern const char g_szAssertFile[];
            extern const char g_szAssertExpr[];
            g_pAssertSystem->logger->Report(0xe3, g_szAssertFile, g_szAssertExpr);
        }
        return GetPositionData()->position;
    }
};

extern EngineState *g_pEngineState;

struct SoundEmitter {
    uint8_t pad00[0x30];
    OwnerObject *m_pOwner;

    void SetAudioPosition(Vector3 pos);
    void sub_004e2930();
};

void SoundEmitter::sub_004e2930() {
    if (g_pEngineState->audioEnabled != 0) {
        Vector3 pos = m_pOwner->GetPosition();
        if (m_pOwner->IsPositionAdjusted() == 0) {
            pos.z += 0.5f;
        }
        SetAudioPosition(pos);
    }
}
