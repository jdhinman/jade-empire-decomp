// Function: je_ui_005259e0
// Address:  0x005259e0 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:23:37.689Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_005259e0
/*
 * Notes:
 * CGuiIconTextLabel::Initialize (UI_GUI_Menus.cpp, defined in cguicontrol.h at line 1061 / 0x425) is an unimplemented/prohibited override of the base GUI control initialization method on CGuiIconTextLabel.
 * 
 * Role & Subsystem:
 * Part of the BioWare Aurora/Odyssey GUI control hierarchy (CGuiControl derivatives). Because CGuiIconTextLabel requires specialized initialization rather than the generic 4-parameter base Initialize signature, this override acts as a runtime guard to catch accidental invocations through a base class pointer or vtable dispatch.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, unused): pointer to the CGuiIconTextLabel instance.
 * - Four 32-bit stack arguments (16 bytes total, callee-cleaned via `ret 0x10` under __thiscall), all ignored.
 * - `g_pExoBase` (0x0076c588): global pointer to the CExoBase engine singleton.
 * - `CExoBase::m_pExoDebug` (+0x08): pointer to the CExoDebug diagnostic/logging subsystem.
 * 
 * Algorithm & Side Effects:
 * Dereferences `g_pExoBase` and loads `m_pExoDebug` at offset +0x08 into ECX as the receiver for `CExoDebug::Assert` (0x006531f0), passing line number 1061 (0x425), source path `"c:\\backup\\bioware\\jadepc\\warriors\\cguicontrol.h"`, and diagnostic message `"CGuiIconTextLabel::Initialize - don't call this"`. No control state is modified and no error code is returned.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with no stack frame setup; loads `g_pExoBase` into EAX, `m_pExoDebug` into ECX, pushes the three arguments right-to-left, calls the __thiscall helper, and cleans 16 bytes of caller stack arguments via `ret 0x10`.
 */

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x08];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CGuiIconTextLabel {
public:
    void Initialize(void* pParent, void* pResource, int nParam1, int nParam2);
};

void CGuiIconTextLabel::Initialize(void* pParent, void* pResource, int nParam1, int nParam2) {
    g_pExoBase->m_pExoDebug->Assert(
        0x425,
        "c:\\backup\\bioware\\jadepc\\warriors\\cguicontrol.h",
        "CGuiIconTextLabel::Initialize - don't call this"
    );
}
