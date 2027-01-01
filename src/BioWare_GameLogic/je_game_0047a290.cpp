// Function: je_game_0047a290
// Address:  0x0047a290 (98 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:35:28.653Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047a290
/*
 * Notes:
 * ApplyLocString resolves a localized string object and writes the resulting CExoString into the embedded text field at offset +0x28c. The method is thiscall with one stack argument and ret 4. GetString is called with flag 0, returning a 12-byte CExoString by value into an EH-guarded stack temporary. The field setter consumes that temporary by const reference, after which the temporary destructor releases any heap buffer. Modders changing caption text should hook GetString or the field setter rather than the stack temporary, and must keep the +0x28c field offset aligned with the owning screen layout. A null loc-string pointer is not checked here and would fault inside GetString.
 */

struct CExoString {
    char* m_sString;
    int m_nBufferLength;
    int m_nTag;
    ~CExoString();
};
struct CExoLocString {
    CExoString GetString(unsigned char bFlag);
};
struct GuiTextField {
    char m_data[12];
    void SetString(const CExoString& s);
};
struct Obj0047a290 {
    char m_pad[0x28c];
    GuiTextField m_field;
    void ApplyLocString(CExoLocString* pLoc);
};
void Obj0047a290::ApplyLocString(CExoLocString* pLoc) {
    m_field.SetString(pLoc->GetString(0));
}
