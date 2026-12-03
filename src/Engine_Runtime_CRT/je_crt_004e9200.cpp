// Function: je_crt_004e9200
// Address:  0x004e9200 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-30T09:25:05.989Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_004e9200
/*
 * Notes:
 * This tracker method flushes an accumulated counter (such as silver, XP, or item/stat change notifications) to the player HUD when m_nCount (+0x00) is positive and pActor->m_bFlag588 (+0x588) is enabled. It converts m_nCount to a decimal CExoString, binds it as custom token 0 on g_pGlobalRoot->m_pTlkTable (+0x10), clears m_bFlag0C (+0x0c), and looks up TLK StrRef 0xe733 (59187) into a CExoLocString via GetSimpleString(0xe733, &sMsg, 1, 1). It then constructs a temporary polymorphic CFeedbackSender on the stack, sends the formatted message with type 4 to pActor, and resets m_nCount to 0. Modders can edit StrRef 59187 in dialog.tlk to customize the notification text.
 */

typedef int int32_t;
typedef unsigned char uint8_t;

struct CExoString {
    char* m_sString;
    int32_t m_nBufferLength;
    int32_t m_nPad08;

    CExoString();
    CExoString(int32_t nVal);
    ~CExoString();
};

struct CExoLocString : public CExoString {
    int32_t m_nStrRef;
};

struct CTlkTable {
    int32_t m_pad00[3];
    uint8_t m_bFlag0C;

    void SetToken(int32_t nIdx, const CExoString& sVal);
    void GetSimpleString(int32_t nStrRef, CExoString* pOut, int32_t a3, int32_t a4);
};

struct CGlobalRoot {
    int32_t m_pad00[4];
    CTlkTable* m_pTlkTable;

    CTlkTable* GetTlk() { return m_pTlkTable; }
};

extern CGlobalRoot* g_pGlobalRoot;

struct CActor {
    char m_pad0[0x588];
    int32_t m_bFlag588;
};

struct CFeedbackSender {
    CFeedbackSender() {}
    virtual ~CFeedbackSender() {}

    void Send(CActor* pActor, int32_t nType, const CExoString& sMsg);
};

struct CTracker {
    int32_t m_nCount;

    void FlushNotification(CActor* pActor);
};

void CTracker::FlushNotification(CActor* pActor) {
    if (m_nCount > 0 && pActor->m_bFlag588 != 0) {
        CExoLocString sMsg;
        CExoString sNum(m_nCount);
        g_pGlobalRoot->GetTlk()->SetToken(0, sNum);
        CTlkTable* pTlk = g_pGlobalRoot->GetTlk();
        pTlk->m_bFlag0C = 0;
        pTlk->GetSimpleString(0xe733, &sMsg, 1, 1);
        CFeedbackSender().Send(pActor, 4, sMsg);
        m_nCount = 0;
    }
}
