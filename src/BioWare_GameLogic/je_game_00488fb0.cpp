// Function: je_game_00488fb0
// Address:  0x00488fb0 (310 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T13:41:48.244Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00488fb0
/*
 * Notes:
 * NWScript virtual machine command handler at 0x00488fb0 (BioWare_GameLogic.cpp) querying a boolean entry flag (bit 1 of byte +0x16) from a ResRef-keyed table on the active game object. It initializes a 12-byte string and a 16-byte CResRef, pops a string and an integer index from g_pApp+0x9c (returning -100 if either pop fails), and assigns the string into the CResRef. If g_pApp+0xa0 and its current object are valid and the sub-table at +0x7f0 (retrieved via inline GetSub7F0) is non-null, it looks up the list by CResRef (0x00459f80) and the entry by integer index (0x00459cf0), reading bit 1 of the flag byte at entry+0x16 into the integer result (defaulting to 0). Finally it pushes the integer result onto the VM stack (returning -99 on failure or 0 on success). Modders debugging quest/journal or dialog state flags exposed to NWScript can inspect entry byte +0x16 bit 1.
 */

struct CString0C {
    char* m_sString;
    uint32_t m_nLen;
    uint32_t m_nCap;
    CString0C();
    ~CString0C();
};

struct CResRef16 {
    char m_resRef[16];
    CResRef16();
    CResRef16 operator=(const CString0C& sVal);
};

struct CEntry {
    uint8_t m_pad[0x16];
    uint8_t m_bBit0 : 1;
    uint8_t m_bBit1 : 1;
};

struct CList {
    CEntry* GetEntry(int32_t nIdx);
};

struct CSub7F0 {
    CList* FindList(const CResRef16& res);
};

struct CCurrentObj {
    int32_t m_pad[508];
    CSub7F0* m_p7F0;
    CSub7F0* GetSub7F0() { return m_p7F0; }
};

struct CVM {
    int32_t StackPopString(CString0C* pOut);
    int32_t StackPopInt(int32_t* pOut);
    int32_t StackPushInt(int32_t nVal);
};

struct CObjectMgr {
    CCurrentObj* GetCurrentObj();
};

struct CApp {
    int32_t m_pad[39];
    CVM* m_pVM;
    CObjectMgr* m_pObjMgr;
};

extern CApp* g_pApp;

struct CCommandHandler {
    int32_t ExecuteCommandCheckFlag(int32_t nCmd, int32_t nArgs);
};

int32_t CCommandHandler::ExecuteCommandCheckFlag(int32_t nCmd, int32_t nArgs) {
    CString0C sTag;
    int32_t nIndex;
    int32_t nResult = 0;
    CResRef16 resRef;
    CVM* pVM = g_pApp->m_pVM;
    if (!pVM->StackPopString(&sTag)) {
        return -100;
    }
    if (!pVM->StackPopInt(&nIndex)) {
        return -100;
    }
    resRef = sTag;
    if (g_pApp->m_pObjMgr && g_pApp->m_pObjMgr->GetCurrentObj()) {
        CSub7F0* pSub = g_pApp->m_pObjMgr->GetCurrentObj()->GetSub7F0();
        if (pSub) {
            CList* pList = pSub->FindList(resRef);
            if (pList) {
                CEntry* pEntry = pList->GetEntry(nIndex);
                if (pEntry) {
                    nResult = pEntry->m_bBit1;
                }
            }
        }
    }
    if (!pVM->StackPushInt(nResult)) {
        return -99;
    }
    return 0;
}
