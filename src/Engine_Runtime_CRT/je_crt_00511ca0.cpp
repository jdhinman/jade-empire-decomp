// Function: je_crt_00511ca0
// Address:  0x00511ca0 (45 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T22:29:28.893Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511ca0
/*
 * Notes:
 * CFxBeamEffect::ResetBeamModel (Engine_Runtime_CRT.cpp) clears the active transform and emitter parameters on a visual beam effect's Aurora model instance ("fxbeam").
 * 
 * Parameters and object layout:
 * - Implicit __thiscall receiver (this in ECX): CFxBeamEffect instance owning m_pBeamModel (CAuroraModel*) at byte offset +0x50 (loaded from the "fxbeam" model resource by the neighboring loader method).
 * - CAuroraModel virtual dispatch slots invoked:
 *   - Slot 36 (vtable offset +0x90): SetBeamPosition(int/float x, int/float y, int/float z, int nFlags) — called with (0, 0, 0, 3).
 *   - Slot 35 (vtable offset +0x8C): SetBeamParameter(int/float value, int nFlags) — called with (0, 3).
 * 
 * Algorithm and edge cases:
 * - Checks whether m_pBeamModel (+0x50) is non-NULL; if NULL, returns immediately without side effects.
 * - Otherwise invokes vtable +0x90 with (0, 0, 0, 3) to zero the beam's 3-component position/vector parameter under flag 3, reloads m_pBeamModel from [this+0x50] (in case the first virtual call mutated object state), and invokes vtable +0x8C with (0, 3).
 * 
 * Codegen notes:
 * - Under MSVC 7.1 (/O2 /Oy), preserving this in ESI across both virtual calls, the compiler loads the vtable pointer into EAX for the first call and EDX for the second call, pushing all immediate 0 and 3 arguments directly and matching all 18 instructions exactly.
 */

#include "je_common.h"

class CAuroraModel {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void SetBeamParameter(int nValue, int nFlags);
    virtual void SetBeamPosition(int nX, int nY, int nZ, int nFlags);
};

class CFxBeamEffect {
public:
    unsigned char m_pad0[0x50];
    CAuroraModel* m_pBeamModel;

    void ResetBeamModel();
};

void CFxBeamEffect::ResetBeamModel() {
    if (m_pBeamModel != 0) {
        m_pBeamModel->SetBeamPosition(0, 0, 0, 3);
        m_pBeamModel->SetBeamParameter(0, 3);
    }
}
