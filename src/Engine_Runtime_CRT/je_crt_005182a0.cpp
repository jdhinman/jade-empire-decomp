// Function: je_crt_005182a0
// Address:  0x005182a0 (213 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T21:11:08.639Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005182a0
/*
 * Notes:
 * CGuiMessageOverlay::HandleDismissEvent handles confirmation/dismissal events on a modal tutorial or message overlay, dequeuing and displaying the next queued message if any remain or closing the active modal popup otherwise. Key offsets on CGuiMessageOverlay are m_nPanelFlags (+0x49), m_bActive (+0xcec), and m_Queue (+0xcf4: m_pHead at +0xcf4, m_pTail at +0xcf8, unsigned m_nCount at +0xcfc).
 * 
 * The method returns immediately unless pEventId equals (void*)1 or &g_ConfirmButtonToken. It clears bit 0x04 on m_nPanelFlags and returns if m_bActive is zero. When m_Queue.m_nCount > 0, it retrieves the head SQueuedMessage* via inline GetHead() (returning null if m_pHead is null, else m_pHead->m_pData at +0x08), removes the head node via PopHead(), forwards all 11 fields of SQueuedMessage (including the 16-byte SGuiRect at +0x1c passed by value) to ShowQueuedMessage(), and destroys the message with delete pMsg. When the queue is empty, it checks g_pGameApp->m_pGui->m_pModalPopup (+0x58): if non-null, it invokes ClosePopup(0) (virtual slot 17 at +0x44) and nulls m_pModalPopup.
 */

struct SGuiRect {
    int m_nLeft;
    int m_nTop;
    int m_nWidth;
    int m_nHeight;
};

struct SQueuedMessage {
    int m_nField00;
    int m_nField04;
    unsigned char m_aField08[0xc];
    int m_nField14;
    int m_nField18;
    SGuiRect m_Rect1C;
    int m_nField2C;
    unsigned char m_aField30[0xc];
    int m_nField3C;
    unsigned char m_aField40[0xc];
    int m_nField4C;

    ~SQueuedMessage();
};

struct SMessageListNode {
    unsigned char m_pad00[0x8];
    SQueuedMessage* m_pData;
};

class CMessageQueue {
public:
    SMessageListNode* m_pHead;
    SMessageListNode* m_pTail;
    unsigned int m_nCount;

    SQueuedMessage* GetHead() {
        if (!m_pHead) {
            return 0;
        }
        return m_pHead->m_pData;
    }
    void PopHead();
};

class CGuiModalPopup {
public:
    virtual void V0(); virtual void V1(); virtual void V2(); virtual void V3();
    virtual void V4(); virtual void V5(); virtual void V6(); virtual void V7();
    virtual void V8(); virtual void V9(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16();
    virtual void ClosePopup(int nResult);
};

struct CGuiManager {
    unsigned char m_pad00[0x58];
    CGuiModalPopup* m_pModalPopup;
};

struct CGameApp {
    unsigned char m_pad00[0xb4];
    CGuiManager* m_pGui;
};

extern CGameApp* g_pGameApp;
extern int g_ConfirmButtonToken;

class CGuiMessageOverlay {
public:
    unsigned char m_pad00[0x49];
    unsigned char m_nPanelFlags;
    unsigned char m_pad4a[0xca2];
    int m_bActive;
    unsigned char m_padCF0[0x4];
    CMessageQueue m_Queue;

    void ShowQueuedMessage(int n00, int n04, void* p08, int n14, int n18, SGuiRect rect1C, int n2C, void* p30, int n3C, void* p40, int n4C);
    void HandleDismissEvent(void* pCtrl, void* pEventId);
};

void CGuiMessageOverlay::HandleDismissEvent(void* pCtrl, void* pEventId) {
    if (pEventId != (void*)1 && pEventId != &g_ConfirmButtonToken) {
        return;
    }

    m_nPanelFlags &= ~0x04;
    if (!m_bActive) {
        return;
    }

    if (m_Queue.m_nCount > 0) {
        SQueuedMessage* pMsg = m_Queue.GetHead();
        m_Queue.PopHead();
        ShowQueuedMessage(
            pMsg->m_nField00, pMsg->m_nField04, pMsg->m_aField08,
            pMsg->m_nField14, pMsg->m_nField18, pMsg->m_Rect1C,
            pMsg->m_nField2C, pMsg->m_aField30, pMsg->m_nField3C,
            pMsg->m_aField40, pMsg->m_nField4C);
        delete pMsg;
    } else {
        CGuiManager* pGui = g_pGameApp->m_pGui;
        if (pGui->m_pModalPopup) {
            pGui->m_pModalPopup->ClosePopup(0);
            pGui->m_pModalPopup = 0;
        }
    }
}
