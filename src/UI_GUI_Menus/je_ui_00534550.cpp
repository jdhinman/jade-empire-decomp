// Function: je_ui_00534550
// Address:  0x00534550 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:50:57.742Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ui_00534550
/*
 * Notes:
 * Role and Subsystem:
 * This 22-byte `__thiscall` UI event callback (`CGuiScreenHandler::OnHelpButtonClick`, `0x00534550`) is a direct sibling of `0x0052fd90` in the Aurora Engine GUI subsystem, resolving a fixed TLK string reference (`0x1fc5a`, decimal `130138`) to display or format a localized prompt string.
 * 
 * Parameters and Struct Layout:
 * - `this` (`ecx`): Pointer to the owning `CGuiScreenHandler` instance.
 * - `nControlId` (`[esp+0x4]`), `nEventCode` (`[esp+0x8]`): Standard 2-argument GUI callback parameters, unused in the body and popped on return via `ret 0x8`.
 * - `m_pStringTable` (`+0x28`): Pointer to the polymorphic string table interface whose vtable slot 0 (`GetStringByResRef`) looks up the localized text entry by integer StrRef.
 * 
 * Algorithm and Side Effects:
 * Loads `this->m_pStringTable` from offset `+0x28`, calls its virtual slot 0 with immediate StrRef `0x1fc5a`, and passes the returned `CLocalizedString*` in `ecx` to `FormatDisplayText()` (`0x00560520`). Both `m_pStringTable` and the lookup result are assumed valid.
 * 
 * Edge Cases and Compiler Codegen:
 * MSVC 7.1 `/O2` emits the exact minimal 7-instruction `__thiscall` sequence (`mov ecx, [ecx+0x28]; mov eax, [ecx]; push 0x1fc5a; call [eax]; mov ecx, eax; call FormatDisplayText; ret 0x8`) with zero frame pointer or callee-saved register overhead.
 */

class CLocalizedString {
public:
    void FormatDisplayText();
};

class CStringTable {
public:
    virtual CLocalizedString* GetStringByResRef(int nStrRef);
};

class CGuiScreenHandler {
public:
    unsigned char m_pad00[0x28];
    CStringTable* m_pStringTable;
    void OnHelpButtonClick(int nControlId, int nEventCode);
};

void CGuiScreenHandler::OnHelpButtonClick(int nControlId, int nEventCode) {
    (void)nControlId;
    (void)nEventCode;
    m_pStringTable->GetStringByResRef(0x1fc5a)->FormatDisplayText();
}
