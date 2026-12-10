// Function: je_crt_004cd940
// Address:  0x004cd940 (95 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T18:54:48.892Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004cd940
/*
 * Notes:
 * Role/Subsystem:
 * Part of the engine's stateful visual/creature controller (`CVisualStateController::SetTrackedValue` in `Engine_Runtime_CRT.cpp`). Updates the tracked integer field at `+0x780`, bracketing the mutation with `BeginStateUpdate` and `EndStateUpdate` notifications whenever the controller is active and its current mode descriptor falls outside the standard `0..4, 6..8` range.
 * 
 * Parameters & Key Struct Offsets:
 * - `this`: `CVisualStateController*` in `ecx` (preserved in `esi`).
 * - `nValue` (`int`, `[esp+0x4]`): new value stored into `m_nTrackedValue` (`ret 0x4`).
 * - Vtable `+0x7c`: `GetModeDescriptor()` returning `CModeDescriptor*` whose `m_nModeType` (`int`) sits at `+0x08`.
 * - `+0x588` (`m_bIsActive`, `int`): non-zero when live state-change notifications are enabled.
 * - `+0x780` (`m_nTrackedValue`, `int`): updated property value.
 * 
 * Algorithm & Side Effects:
 * 1. If `m_bIsActive != 0`, queries `nType = GetModeDescriptor()->m_nModeType`; if `nType == 5 || nType < 0 || nType > 8`, calls `BeginStateUpdate()` (`0x4b8870`).
 * 2. Writes `m_nTrackedValue = nValue`.
 * 3. Re-checks `m_bIsActive` (which `BeginStateUpdate` could have mutated) and `GetModeDescriptor()->m_nModeType`; if the same condition holds, calls `EndStateUpdate()` (`0x4caf70`).
 * 
 * Modding & Codegen Notes:
 * MSVC 7.1 schedules `cmp [esi+0x588], 0` immediately before storing `m_nTrackedValue` at `+0x780` because the two fields cannot alias, then branches on the flags right after the store.
 */

struct CModeDescriptor {
    unsigned char m_pad00[0x8];
    int m_nModeType;
};

class CVisualStateController {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6C();
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual CModeDescriptor* GetModeDescriptor();

    unsigned char m_pad04[0x584];
    int m_bIsActive;
    unsigned char m_pad58C[0x1F4];
    int m_nTrackedValue;

    void BeginStateUpdate();
    void EndStateUpdate();
    void SetTrackedValue(int nValue);
};

void CVisualStateController::SetTrackedValue(int nValue) {
    if (m_bIsActive) {
        int nType = GetModeDescriptor()->m_nModeType;
        if (nType == 5 || nType < 0 || nType > 8) {
            BeginStateUpdate();
        }
    }
    m_nTrackedValue = nValue;
    if (m_bIsActive) {
        int nType = GetModeDescriptor()->m_nModeType;
        if (nType == 5 || nType < 0 || nType > 8) {
            EndStateUpdate();
        }
    }
}
