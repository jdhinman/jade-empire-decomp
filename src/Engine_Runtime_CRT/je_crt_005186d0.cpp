// Function: je_crt_005186d0
// Address:  0x005186d0 (113 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T16:46:26.741Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005186d0
/*
 * Notes:
 * Runtime setter that copies a localized or talk-table string into the CExoString member at +0x30. The method is __thiscall with one integer id and ret 4. It loads the global application object, reads the talk manager pointer at +0xbc, and calls GetString with a hidden return slot, the id, and the constants 1 and 0. The returned temporary is then assigned into the member string. EH state 0 covers the assignment; state -1 is stored before the temporary destructor. Callers include 0x004a0270, 0x004ec500, 0x004efac0 and 0x004f2880. Mods that change GetString to return a pointer instead of a 12-byte string by value will break both the hidden return slot and the EH lifetime of the temporary. The constants 1 and 0 are part of the lookup ABI and likely select a language or gender variant.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nAllocated;
    ~CExoString();
    void Assign(const CExoString* other);
};
class TalkMgr_005186d0 {
public:
    CExoString GetString(int nId, int a, int b);
};
class App_005186d0 {
public:
    unsigned char pad[0xbc];
    TalkMgr_005186d0* m_pTalk;
};
extern App_005186d0* g_pApp_005186d0;
class Cls_005186d0 {
public:
    unsigned char pad[0x30];
    CExoString m_str;
    void SetText(int nId);
};
void Cls_005186d0::SetText(int nId) {
    App_005186d0* pApp = g_pApp_005186d0;
    TalkMgr_005186d0* pTalk = pApp->m_pTalk;
    CExoString tmp = pTalk->GetString(nId, 1, 0);
    m_str.Assign(&tmp);
}
