// Function: je_crt_00459ad0
// Address:  0x00459ad0 (167 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T06:12:43.727Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00459ad0
/*
 * Notes:
 * CFlagObj::SetFlag updates bit 0 of the bitfield byte at offset +0x16 (m_bFlag) from the single byte argument using a read-modify-write XOR mask. If the resulting bit is set and HasResource() returns non-zero on this object, it constructs a 12-byte stack CExoString under an EH guard (state 0) and populates it via GetName(&sName). It then queries the global application singleton's subsystem manager at offset +0xa0 (g_pApp->m_pMgrA0->GetCurrent()) for the active context object. When a valid context object is returned, it reads the 32-bit identifier at +0x08 (GetVal8()) and dispatches a notification to the sibling manager at offset +0x9c (g_pApp->GetMgr9C()->Notify(&sName, id, 1)). Finally, it resets the EH state to -1 and destroys the temporary CExoString. Modders hooking state toggles on this object can intercept the +0x9c notification call to observe or override flag-driven subsystem updates.
 */

typedef unsigned int uint32_t;
typedef unsigned char uint8_t;
typedef int int32_t;

class CExoString {
public:
    uint32_t m_a, m_b, m_c;
    CExoString();
    ~CExoString();
};

class CSubObj {
public:
    uint32_t m_pad00[2];
    uint32_t m_val8;
    uint32_t GetVal8() { return m_val8; }
};

class CMgrA0 {
public:
    CSubObj* GetCurrent();
};

class CMgr9C {
public:
    void Notify(CExoString* pStr, uint32_t id, int32_t flag);
};

class CApp {
public:
    uint8_t m_pad00[0x9c];
    CMgr9C* m_pMgr9C;
    CMgrA0* m_pMgrA0;
    CMgr9C* GetMgr9C() { return m_pMgr9C; }
};

extern CApp* g_pApp;

class CFlagObj {
public:
    uint8_t m_pad00[0x16];
    uint8_t m_bFlag : 1;

    int32_t HasResource();
    void GetName(CExoString* pOut);
    void SetFlag(uint8_t bVal);
};

void CFlagObj::SetFlag(uint8_t bVal) {
    m_bFlag = bVal;
    if (m_bFlag && HasResource()) {
        CExoString sName;
        GetName(&sName);
        CSubObj* pObj = g_pApp->m_pMgrA0->GetCurrent();
        if (pObj) {
            uint32_t id = pObj->GetVal8();
            g_pApp->GetMgr9C()->Notify(&sName, id, 1);
        }
    }
}
