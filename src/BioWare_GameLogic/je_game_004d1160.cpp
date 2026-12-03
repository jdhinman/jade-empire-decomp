// Function: je_game_004d1160
// Address:  0x004d1160 (137 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T03:56:44.546Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004d1160
/*
 * Notes:
 * Purpose: Enqueues BioWare action ID 14 (0x0e) onto the object's action queue via je_ai_004da670, which follows the engine's 26-argument AddAction signature (actionId, groupId, followed by 12 (paramType, void* paramPtr) pairs). Parameter 1 is a float (type 2) initialized to 0.3f (0x3e99999a) and reduced to 0.1f (0x3dcccccd) when the virtual predicate at vtable offset +0x28 returns non-zero. Parameter 2 is an integer (type 1) set to 0x7fffffff (INT_MAX). The remaining 10 parameter pairs are zero-filled (20 null arguments).
 * 
 * Struct & Vtable Offsets: No direct data member offsets on this are accessed; all interaction goes through the vtable pointer at [this+0x00]. Slot 10 (vtable+0x28) returns an int predicate tested with test eax, eax. Slot 31 (vtable+0x7c) returns an ActionTarget* pointer and is invoked twice: first for a null check and again as the receiver for je_ai_004da670.
 * 
 * ABI & Codegen Rationale: Compiled as a __thiscall member function taking one 32-bit stack parameter (groupId, cleaned up via ret 0x4) with an 8-byte local frame (sub esp, 0x8). Because &duration and &maxCount are passed to je_ai_004da670, both locals must live on the stack; declaring maxCount before duration places maxCount at [esp+0x8] and duration at [esp+0x4] and matches the initial store order. Calling GetActionTarget()->je_ai_004da670(...) without caching the pointer causes MSVC 2003 to push all 26 arguments right-to-left before invoking vtable+0x7c to populate ecx.
 * 
 * Edge Cases: Always returns 1 regardless of whether GetActionTarget() is null. If GetActionTarget() returns null, the action enqueue is skipped cleanly without side effects. Modders tweaking the 0.3f/0.1f constants or 0x7fffffff value should keep in mind that je_ai_004da670 dereferences the pointers according to their type tags (2=float, 1=int).
 */

#include "je_common.h"

struct ActionTarget {
    int je_ai_004da670(
        int actionId, int groupId,
        int type1, void* val1,
        int type2, void* val2,
        int type3, void* val3,
        int type4, void* val4,
        int type5, void* val5,
        int type6, void* val6,
        int type7, void* val7,
        int type8, void* val8,
        int type9, void* val9,
        int type10, void* val10,
        int type11, void* val11,
        int type12, void* val12
    );
};

class GameBehavior {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual int IsShortInterval();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual ActionTarget* GetActionTarget();

    int sub_004d1160(int groupId);
};

int GameBehavior::sub_004d1160(int groupId) {
    int maxCount = 0x7fffffff;
    float duration = 0.3f;
    if (IsShortInterval()) {
        duration = 0.1f;
    }
    if (GetActionTarget()) {
        GetActionTarget()->je_ai_004da670(
            14, groupId,
            2, &duration,
            1, &maxCount,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
            0, 0, 0, 0, 0, 0, 0, 0, 0, 0
        );
    }
    return 1;
}
