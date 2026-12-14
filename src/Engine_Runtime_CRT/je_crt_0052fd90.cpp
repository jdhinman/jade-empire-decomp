// Function: je_crt_0052fd90
// Address:  0x0052fd90 (22 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:50:56.593Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0052fd90
/*
 * Notes:
 * Role and Subsystem:
 * This 22-byte `__thiscall` UI event callback (`CGuiDialogHandler::OnConfirmButtonClick`, `0x0052fd90`) belongs to the Aurora Engine GUI dialog subsystem and resolves a fixed TLK string reference (`0x1fce0`, decimal `130272`) to format or display a localized status/prompt message.
 * 
 * Parameters and Struct Layout:
 * - `this` (`ecx`): Pointer to the owning `CGuiDialogHandler` instance.
 * - `nControlId` (`[esp+0x4]`), `nEventCode` (`[esp+0x8]`): Standard 2-argument GUI callback parameters, unused by this handler but cleaned from the stack via `ret 0x8`.
 * - `m_pStringTable` (`+0x28`): Pointer to a polymorphic string/resource lookup provider whose vtable slot 0 (`GetStringByResRef`) accepts a 32-bit TLK StrRef and returns a `CLocalizedString*` object.
 * 
 * Algorithm and Side Effects:
 * Dereferences `this->m_pStringTable` at `+0x28`, invokes virtual slot 0 with the hardcoded StrRef `0x1fce0`, and immediately calls `CLocalizedString::FormatDisplayText()` (`0x00560520`) on the returned string object. Assumes both `m_pStringTable` and the returned object pointer are non-null.
 * 
 * Edge Cases and Compiler Codegen:
 * MSVC 7.1 `/O2` reuses `ecx` directly for `m_pStringTable`, loads its vtable into `eax`, pushes `0x1fce0`, invokes `call DWORD PTR [eax]`, transfers the returned pointer from `eax` into `ecx`, calls the member method, and returns with `ret 0x8` (no tail call possible due to callee-cleanup stack mismatch).
 */

class CLocalizedString {
public:
    void FormatDisplayText();
};

class CStringTable {
public:
    virtual CLocalizedString* GetStringByResRef(int nStrRef);
};

class CGuiDialogHandler {
public:
    unsigned char m_pad00[0x28];
    CStringTable* m_pStringTable;
    void OnConfirmButtonClick(int nControlId, int nEventCode);
};

void CGuiDialogHandler::OnConfirmButtonClick(int nControlId, int nEventCode) {
    (void)nControlId;
    (void)nEventCode;
    m_pStringTable->GetStringByResRef(0x1fce0)->FormatDisplayText();
}
