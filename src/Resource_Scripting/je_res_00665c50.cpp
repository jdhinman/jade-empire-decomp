// Function: je_res_00665c50
// Address:  0x00665c50 (15 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T13:08:45.916Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_res_00665c50
/*
 * Notes:
 * CScriptResourceEntry::CScriptResourceEntry() (Resource_Scripting.cpp, __thiscall, 15 bytes) is the default constructor for `CScriptResourceEntry`, initializing its embedded `CScriptResourceTable` member located at byte offset `+0x58` and returning `this`.
 * 
 * Parameters & Layout:
 * - `this` (`CScriptResourceEntry*`, passed in `ecx`): object instance containing 0x58 bytes of uninitialized POD fields followed by `CScriptResourceTable m_table` at offset `+0x58`.
 * - Returns (`CScriptResourceEntry*`, in `eax`): the constructed `this` pointer per MSVC x86 C++ constructor ABI.
 * 
 * Behavior & Side Effects:
 * Invokes `CScriptResourceTable::CScriptResourceTable()` (at 0x00594b80), which copies static default table entries from `.rdata` (starting at 0x00703298) into the embedded member at `this + 0x58`. Leading fields `[0x00..0x57]` are left untouched by this constructor.
 * 
 * Codegen Notes:
 * Under MSVC 7.1 `/O2 /Oy`, the compiler preserves `this` in `esi`, computes `lea ecx, [esi+0x58]`, calls the member constructor, moves `esi` into `eax` as the C++ constructor return value, restores `esi`, and returns. No SEH frame is emitted because no subsequent throwing subobject constructions follow.
 */

class CScriptResourceTable {
public:
    CScriptResourceTable();
};

class CScriptResourceEntry {
public:
    unsigned char m_pad00[0x58];
    CScriptResourceTable m_table;

    CScriptResourceEntry();
};

CScriptResourceEntry::CScriptResourceEntry() {
}
