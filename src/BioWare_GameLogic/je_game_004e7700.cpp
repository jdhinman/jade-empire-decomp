// Function: je_game_004e7700
// Address:  0x004e7700 (80 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:36:31.749Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e7700
/*
 * Notes:
 * Purpose: CGameObject::sub_004e7700 (0x004e7700, 80 bytes, BioWare_GameLogic.cpp) gates forwarding a single 32-bit argument to a nested subobject based on a global state type check against 0x106f (4207). Struct offsets: global pointer (ds:<addr>) -> +0xa0 (CSubA*) -> +0x124 (CSubB*) -> vtable +0x90 (index 36, GetSubC(-1)) -> vtable +0x10 (index 4, GetType()); on `this` (`ESI`), +0x117c (CSubD*) -> +0x10 (CSubE*) -> non-virtual __thiscall Notify(arg0, 0) (je_crt_004143b0). ABI and codegen rationale: non-static member function uses __thiscall (`this` in ECX, 1 stack arg at [esp+0x8], callee cleanup `ret 0x4`). Returning `int` (BOOL) instead of `bool` is required so MSVC emits `mov eax, 1` and `xor eax, eax` rather than 8-bit AL operations (`mov al, 1` / `xor al, al`). Using `if (... == 0x106f) { ... return 1; } return 0;` produces the target `jne` branch to the trailing `xor eax, eax` epilogue rather than an inverted `je` early return. Edge cases: no null checks exist along either pointer chain, so all intermediate pointers and the GetSubC(-1) result are assumed valid.
 */

#include "je_common.h"

struct CSubC {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual int GetType();
};

struct CSubB {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual CSubC* GetSubC(int idx);
};

struct CSubA {
    uint8_t pad_0[0x124];
    CSubB* m_pSubB;
};

struct CGlobalManager {
    uint8_t pad_0[0xa0];
    CSubA* m_pSubA;
};

extern CGlobalManager* g_pGlobalManager;

struct CSubE {
    void Notify(int arg0, int arg1);
};

struct CSubD {
    uint8_t pad_0[0x10];
    CSubE* m_pSubE;
};

class CGameObject {
public:
    uint8_t pad_0[0x117c];
    CSubD* m_pSubD;
    int sub_004e7700(int arg0);
};

int CGameObject::sub_004e7700(int arg0) {
    if (g_pGlobalManager->m_pSubA->m_pSubB->GetSubC(-1)->GetType() == 0x106f) {
        m_pSubD->m_pSubE->Notify(arg0, 0);
        return 1;
    }
    return 0;
}
