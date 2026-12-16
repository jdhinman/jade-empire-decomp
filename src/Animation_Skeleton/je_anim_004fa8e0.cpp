// Function: je_anim_004fa8e0
// Address:  0x004fa8e0 (47 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:48:34.614Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fa8e0
/*
 * Notes:
 * CAnimController::GetTag (VA 0x004FA8E0, 47 bytes, Animation_Skeleton.cpp; called from CAnimController::TriggerTransition at je_anim_004fb5b0) is a null-checked accessor returning a pointer to the actor tag CExoString embedded at offset +0xD4 within the controller's data object.
 * 
 * Calling Convention & ABI:
 * - MSVC __thiscall member function: `this` passed in ECX, 0 stack arguments, plain `ret`, returns `CExoString*` in EAX.
 * - Preserves ESI (`this`) across the optional assertion call; no local stack frame or SEH record is needed.
 * 
 * Struct Layouts & Callees:
 * - CAnimController: +0x1C `CAnimControllerData* m_pData`.
 * - CAnimControllerData: +0xD4 `CExoString m_sTag` (12-byte BioWare string).
 * - Global `g_pAppManager`: +0x08 `CExoDebug* m_pDebug`.
 * - Callee `je_res_006531f0` (`CExoDebug::Assert(int32_t nLine, const char* szFile, const char* szMessage)`): called with `this` in ECX (`g_pAppManager->m_pDebug`), line number `0x153` (339), source file string, and detail message string, displaying a system-modal error dialog.
 * 
 * Edge Cases & Invariants:
 * - If `m_pData == NULL`, the assertion dialog fires at line 339, after which `m_pData` is reloaded from `[esi+0x1c]` and `+0xD4` is added unconditionally (matching BioWare's non-aborting assertion macro pattern; callers assume `m_pData` is valid in release builds).
 * 
 * MSVC .NET 2003 Codegen Rationale:
 * - Under `/O2 /Ob2 /Oy`, x86 `__thiscall` pushes arguments right-to-left (`push szMessage; push szFile; push 0x153`), ordering `push 0x153` immediately before `call je_res_006531f0`, and `&m_pData->m_sTag` reloads `[esi+0x1c]` into EAX followed by `add eax, 0xd4`, yielding a 100% (14/14 instructions, 47 bytes) exact match.
 */

#include "je_common.h"

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, const char* szMessage);
};

struct CAppManager {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CAppManager* g_pAppManager;

struct CAnimControllerData {
    uint8_t m_pad00[0xd4];
    CExoString m_sTag;
};

class CAnimController {
public:
    uint8_t m_pad00[0x1c];
    CAnimControllerData* m_pData;

    CExoString* GetTag();
};

CExoString* CAnimController::GetTag() {
    if (m_pData == 0) {
        g_pAppManager->m_pDebug->Assert(0x153, "AnimController.cpp", "m_pData != NULL");
    }
    return &m_pData->m_sTag;
}
