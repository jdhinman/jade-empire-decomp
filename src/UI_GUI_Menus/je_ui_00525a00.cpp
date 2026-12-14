// Function: je_ui_00525a00
// Address:  0x00525a00 (31 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T20:23:59.919Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00525a00
/*
 * Notes:
 * CGuiInGameItemEntry::Initialize (UI_GUI_Menus.cpp, defined in cguicontrol.h at line 1064 / 0x428) is a prohibited override of the base 2-parameter GUI control initialization method on CGuiInGameItemEntry.
 * 
 * Role & Subsystem:
 * Part of the BioWare Aurora/Odyssey GUI control hierarchy (CGuiControl derivatives used in in-game item/inventory menu lists). Because CGuiInGameItemEntry uses a specialized initialization path rather than the base 2-parameter Initialize method, this override serves as a runtime assertion guard when invoked via base-class virtual dispatch.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, unused): pointer to the CGuiInGameItemEntry instance.
 * - Two 32-bit stack arguments (8 bytes total, callee-cleaned via `ret 0x8` under __thiscall), both ignored.
 * - `g_pExoBase` (0x0076c588): global pointer to the CExoBase engine singleton.
 * - `CExoBase::m_pExoDebug` (+0x08): pointer to the CExoDebug diagnostic/logging subsystem.
 * 
 * Algorithm & Side Effects:
 * Loads `g_pExoBase` into EAX and dereferences `m_pExoDebug` at offset +0x08 into ECX as the `this` pointer for `CExoDebug::Assert` (0x006531f0), passing line 1064 (0x428), file path `"c:\\backup\\bioware\\jadepc\\warriors\\cguicontrol.h"`, and message `"CGuiInGameItemEntry::Initialize - don't call this"`. Performs no state mutations and returns immediately.
 * 
 * Compiler Codegen:
 * Compiled by MSVC 7.1 (/O2 /Oy) with frameless codegen: loads `g_pExoBase`, extracts `m_pExoDebug` into ECX, pushes the three assert arguments right-to-left, invokes `CExoDebug::Assert`, and cleans 8 bytes of stack arguments with `ret 0x8`.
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

class CGuiInGameItemEntry {
public:
    void Initialize(void* pParent, void* pResource);
};

void CGuiInGameItemEntry::Initialize(void* pParent, void* pResource) {
    g_pExoBase->m_pExoDebug->Assert(
        0x428,
        "c:\\backup\\bioware\\jadepc\\warriors\\cguicontrol.h",
        "CGuiInGameItemEntry::Initialize - don't call this"
    );
}
