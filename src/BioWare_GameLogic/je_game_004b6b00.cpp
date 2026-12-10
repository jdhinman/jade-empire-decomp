// Function: je_game_004b6b00
// Address:  0x004b6b00 (276 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T03:11:32.296Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b6b00
/*
 * Notes:
 * `CCombatAttributeProvider::GetAttributeBySlot` (at `0x004b6b00`, 276 B symbol span including inline jump table and adjacent sibling function; active code body 62 bytes / 17 instructions) dispatches a 0..3 stat slot index to one of four consecutive virtual attribute getters on a creature/combat attribute interface.
 * 
 * ### Parameters & Key Fields
 * - `this` (`CCombatAttributeProvider*`): Polymorphic game logic object exposing four consecutive virtual `int32_t` getters in vtable slots 56–59:
 *   - `+0xe0` (slot 56): `GetBodyScore()`
 *   - `+0xe4` (slot 57): `GetSpiritScore()`
 *   - `+0xe8` (slot 58): `GetMindScore()`
 *   - `+0xec` (slot 59): `GetCharmScore()`
 * - `nSlot` (`int32_t`): Zero-based attribute slot selector (`0..3`).
 * 
 * ### Algorithm & Side Effects
 * 1. Initializes `nResult = 0`.
 * 2. Switches on `nSlot`:
 *    - `case 0`: calls virtual slot `+0xe0` and returns its result.
 *    - `case 1`: calls virtual slot `+0xe4` and returns its result.
 *    - `case 2`: calls virtual slot `+0xe8` and returns its result.
 *    - `case 3`: calls virtual slot `+0xec` and returns its result.
 * 3. For any out-of-range `nSlot` (`(uint32_t)nSlot > 3`), skips the jump table and returns `0`. No member state is mutated.
 * 
 * ### Compiler Codegen Notes
 * MSVC 7.1 `/O2` hoists `xor eax, eax` before the unsigned range check `cmp edx, 3; ja default`, emits a 4-entry direct jump table at `0x004b6b40`, alternates vtable pointer scratch registers (`eax`/`edx`) across the four cases, and duplicates the `ret 4` epilogue into each case arm.
 */

#include "je_common.h"

class CCombatAttributeProvider {
public:
    virtual void V00() {} virtual void V01() {} virtual void V02() {} virtual void V03() {}
    virtual void V04() {} virtual void V05() {} virtual void V06() {} virtual void V07() {}
    virtual void V08() {} virtual void V09() {} virtual void V0A() {} virtual void V0B() {}
    virtual void V0C() {} virtual void V0D() {} virtual void V0E() {} virtual void V0F() {}
    virtual void V10() {} virtual void V11() {} virtual void V12() {} virtual void V13() {}
    virtual void V14() {} virtual void V15() {} virtual void V16() {} virtual void V17() {}
    virtual void V18() {} virtual void V19() {} virtual void V1A() {} virtual void V1B() {}
    virtual void V1C() {} virtual void V1D() {} virtual void V1E() {} virtual void V1F() {}
    virtual void V20() {} virtual void V21() {} virtual void V22() {} virtual void V23() {}
    virtual void V24() {} virtual void V25() {} virtual void V26() {} virtual void V27() {}
    virtual void V28() {} virtual void V29() {} virtual void V2A() {} virtual void V2B() {}
    virtual void V2C() {} virtual void V2D() {} virtual void V2E() {} virtual void V2F() {}
    virtual void V30() {} virtual void V31() {} virtual void V32() {} virtual void V33() {}
    virtual void V34() {} virtual void V35() {} virtual void V36() {} virtual void V37() {}
    virtual int32_t GetBodyScore() { return 0; }
    virtual int32_t GetSpiritScore() { return 0; }
    virtual int32_t GetMindScore() { return 0; }
    virtual int32_t GetCharmScore() { return 0; }

    int32_t GetAttributeBySlot(int32_t nSlot);
};

int32_t CCombatAttributeProvider::GetAttributeBySlot(int32_t nSlot) {
    int32_t nResult = 0;
    switch (nSlot) {
        case 0:
            nResult = GetBodyScore();
            break;
        case 1:
            nResult = GetSpiritScore();
            break;
        case 2:
            nResult = GetMindScore();
            break;
        case 3:
            nResult = GetCharmScore();
            break;
    }
    return nResult;
}
