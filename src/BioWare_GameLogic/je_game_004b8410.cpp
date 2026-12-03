// Function: je_game_004b8410
// Address:  0x004b8410 (140 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T04:20:12.465Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b8410
/*
 * Notes:
 * Purpose: Cooldown-gated action dispatcher (CGameActor::sub_004b8410) in BioWare_GameLogic.cpp. Queries the engine microsecond timer (je_render_004a5750), converts microseconds to whole seconds via unsigned 64-bit division by 1,000,000 (je_crt_006b28e0 / __aulldiv), and tests whether at least 5 seconds have elapsed since the previous trigger stored in m_nLastActionSec. When the cooldown has elapsed, it validates that virtual GetTargetObject() is non-null (reporting an assertion failure at line 302 through the engine error handler je_res_006531f0 if null), dispatches ExecuteCommand(10) (je_crt_004e35b0) on the target object, and records the new timestamp. When still within the 5-second cooldown window, it triggers UI notification code 13 via je_ui_0051bf00.
 * 
 * Struct Offsets:
 * - CEngineGlobals (+0x08): CErrorHandler* m_pErrorHandler (3-arg __thiscall error/assert reporter, passed line 0x12e and two string pointers).
 * - CEngineGlobals (+0xb4): CUIController* m_pUI (1-arg __thiscall UI notification handler, passed 0xd).
 * - CEngineGlobals (+0xd0): CTimer* m_pTimer (0-arg __thiscall returning uint64_t microseconds in edx:eax).
 * - CGameActor (+0x00): vtable pointer; slot 34 (+0x88) is virtual CTargetObject* GetTargetObject().
 * - CGameActor (+0x724): uint32_t m_nLastActionSec (last action timestamp in seconds).
 * 
 * ABI and Codegen Rationale:
 * - Compiled as a 0-argument __thiscall member function with this passed in ecx and preserved in esi, while the converted second timestamp is held in edi.
 * - MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc /GR-) interleaves the global pointer load (mov eax, ds:<addr>) before push esi and reloads the global pointer after calls since external calls may mutate global state.
 * - Unsigned 32-bit subtraction (nowSec - m_nLastActionSec >= 5U) emits sub ecx, [esi+0x724]; cmp ecx, 5; jb and cleanly handles 32-bit rollover.
 * - Evaluating GetTargetObject()->ExecuteCommand(10) pushes the argument 0xa before calling [edx+0x88] because MSVC pushes __thiscall stack arguments before evaluating the zero-arg receiver expression into ecx.
 * - Both branches duplicate the short pop edi; pop esi; ret epilogue rather than jumping to a shared return block.
 * 
 * Edge Cases:
 * - If GetTargetObject() returns null and ReportError does not abort/longjmp, the subsequent call to GetTargetObject()->ExecuteCommand(10) invokes the method with a null this pointer.
 * - Unsigned delta arithmetic avoids false cooldown lockouts if the 32-bit second counter wraps around.
 */

#include "je_common.h"

struct CTimer {
    uint64_t GetMicroseconds();
};

struct CErrorHandler {
    void ReportError(int32_t line, const char* expr, const char* file);
};

struct CUIController {
    void TriggerNotification(int32_t code);
};

struct CEngineGlobals {
    uint8_t m_pad0[0x8];
    CErrorHandler* m_pErrorHandler;
    uint8_t m_pad1[0xb4 - 0xc];
    CUIController* m_pUI;
    uint8_t m_pad2[0xd0 - 0xb8];
    CTimer* m_pTimer;
};

extern CEngineGlobals* g_pEngine;

struct CTargetObject {
    void ExecuteCommand(int32_t cmd);
};

struct CGameActor {
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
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
    virtual CTargetObject* GetTargetObject();

    uint8_t m_pad[0x724 - 0x4];
    uint32_t m_nLastActionSec;

    void sub_004b8410();
};

void CGameActor::sub_004b8410() {
    uint32_t nowSec = static_cast<uint32_t>(g_pEngine->m_pTimer->GetMicroseconds() / 1000000ULL);
    if (nowSec - m_nLastActionSec >= 5U) {
        if (GetTargetObject() == 0) {
            g_pEngine->m_pErrorHandler->ReportError(302, "GetTargetObject()", "BioWare_GameLogic.cpp");
        }
        GetTargetObject()->ExecuteCommand(10);
        m_nLastActionSec = nowSec;
    } else {
        g_pEngine->m_pUI->TriggerNotification(13);
    }
}
