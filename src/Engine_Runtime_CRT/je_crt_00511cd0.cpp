// Function: je_crt_00511cd0
// Address:  0x00511cd0 (70 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T01:46:39.877Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00511cd0
/*
 * Notes:
 * CBeamVisualEffect::InitializeBeamModel is a __thiscall visual-effect initialization method in Engine_Runtime_CRT.cpp (70 bytes, VA 0x00511cd0, taking no stack arguments and returning int 0/1). It loads a beam effect model using the object's configured model name and configures its render state before activation.
 * 
 * Struct layout and callees:
 * - m_sModelName (+0x18): embedded CExoString holding the beam model resource name; resolved to a non-null C-string via `CExoString::CStr()` (0x00653f10).
 * - m_pBeamModel (+0x50): CAuroraBeamModel* pointer receiving the newly created model instance.
 * - `LoadAuroraBeamModel` (0x005b61b0, __cdecl, 5 stack args = `add esp, 0x14`): invoked with `(m_sModelName.CStr(), "fxbeam", 0, 0, 0)`.
 * 
 * Execution flow & MSVC 7.1 (/O2) codegen:
 * - Evaluates the right-to-left __cdecl arguments (pushing three 0s and `"fxbeam"` before calling `m_sModelName.CStr()` and pushing EAX), calls `LoadAuroraBeamModel`, and stores the result in `m_pBeamModel` while testing for null (`test eax, eax; mov [esi+0x50], eax; jne`).
 * - On failure (null), returns 0 directly with EAX already zeroed.
 * - On success, dispatches virtual slot 80 (`+0x140`, `SetBlendMode(3)`) and virtual slot 86 (`+0x158`, `StartBeam()`) on `m_pBeamModel` (reloading `m_pBeamModel` from `[esi+0x50]` after the first virtual call), then returns 1.
 */

#include "je_common.h"

class CExoStringHelper {
public:
    char* m_sString;
    uint32_t m_nBufferLength;

    const char* CStr();
};

class CAuroraBeamModel {
public:
    virtual void VFunc00(); virtual void VFunc01(); virtual void VFunc02(); virtual void VFunc03();
    virtual void VFunc04(); virtual void VFunc05(); virtual void VFunc06(); virtual void VFunc07();
    virtual void VFunc08(); virtual void VFunc09(); virtual void VFunc10(); virtual void VFunc11();
    virtual void VFunc12(); virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15();
    virtual void VFunc16(); virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19();
    virtual void VFunc20(); virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23();
    virtual void VFunc24(); virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27();
    virtual void VFunc28(); virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31();
    virtual void VFunc32(); virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35();
    virtual void VFunc36(); virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39();
    virtual void VFunc40(); virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43();
    virtual void VFunc44(); virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47();
    virtual void VFunc48(); virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51();
    virtual void VFunc52(); virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55();
    virtual void VFunc56(); virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59();
    virtual void VFunc60(); virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63();
    virtual void VFunc64(); virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67();
    virtual void VFunc68(); virtual void VFunc69(); virtual void VFunc70(); virtual void VFunc71();
    virtual void VFunc72(); virtual void VFunc73(); virtual void VFunc74(); virtual void VFunc75();
    virtual void VFunc76(); virtual void VFunc77(); virtual void VFunc78(); virtual void VFunc79();
    virtual void SetBlendMode(int32_t nMode);
    virtual void VFunc81(); virtual void VFunc82(); virtual void VFunc83(); virtual void VFunc84();
    virtual void VFunc85();
    virtual void StartBeam();
};

extern "C" CAuroraBeamModel* __cdecl LoadAuroraBeamModel(
    const char* szModelName,
    const char* szEffectType,
    int32_t nParam3,
    int32_t nParam4,
    int32_t nParam5
);

class CBeamVisualEffect {
public:
    uint8_t m_pad00[0x18];
    CExoStringHelper m_sModelName;
    uint8_t m_pad20[0x30];
    CAuroraBeamModel* m_pBeamModel;

    int InitializeBeamModel();
};

int CBeamVisualEffect::InitializeBeamModel() {
    m_pBeamModel = LoadAuroraBeamModel(m_sModelName.CStr(), "fxbeam", 0, 0, 0);
    if (!m_pBeamModel) {
        return 0;
    }

    m_pBeamModel->SetBlendMode(3);
    m_pBeamModel->StartBeam();
    return 1;
}
