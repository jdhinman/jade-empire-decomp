// Function: je_crt_0055ff10
// Address:  0x0055ff10 (442 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T10:49:06.409Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0055ff10
/*
 * Notes:
 * Displays or queues a modal GUI message box (`CGui::Show`, `__thiscall`, `ret 0x48` / 18 stack dwords = 12 parameters including two 16-byte `CResRef` values passed by value).
 * 
 * Behavior & struct layout:
 * - Checks `m_pMessageBox` at `this+0x58`.
 * - When no message box is active (`m_pMessageBox == 0`):
 *   - Allocates `CGuiMessageBox` (`sizeof == 0xd00`) inside SEH state `0`, invoking `CGuiMessageBox::CGuiMessageBox(this, &resGui)` (`0x518380`).
 *   - Registers the panel via `AddPanel(m_pMessageBox, 1, 1)` (`0x51d6e0`).
 *   - Sets `pBox->m_bModal = 1` (`+0x0d0`) and calls `pBox->SetVisible((pBox->m_nFlags >> 1) & 1)` (flags at `+0x48`, vtable slot `+0x3c`).
 *   - Calls `m_pMessageBox->DisplayMessage(...)` (`0x518080`) forwarding all 11 message parameters (including the 16-byte `resIcon` by value).
 * - When a message box is already active (`m_pMessageBox != 0`):
 *   - Allocates an `0x50`-byte `SQueuedMessage` node inside SEH state `1` (`0x55d940`).
 *   - Copies all fields: `m_nType` (`+0x00`), `m_nStrRef` (`+0x04`), `m_sText` (`+0x08`, `CExoString::operator=` `0x653700`), `m_nOkStrRef` (`+0x14`), `m_nCancelStrRef` (`+0x18`), `m_resIcon` (`+0x1c`, `CResRef::operator=` `0x655020` returning `CResRef` by value into the 16-byte local temp), `m_nFlags` (`+0x2c`), `m_vOkColor` (`+0x30`), `m_nCallbackId` (`+0x3c`), `m_vCancelColor` (`+0x40`), and `m_nPriority` (`+0x4c`).
 *   - Appends the node to `m_pMessageBox->m_queuedMessages` (`+0xcf4`, `AddTail` `0x654ab0`).
 */

#include <stddef.h>

struct Vector3 {
    float x, y, z;
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nReserved;

    CExoString& operator=(const CExoString& sOther);
};

class CResRef {
public:
    char m_resRef[16];

    CResRef operator=(const CResRef& other);
};

struct SQueuedMessage {
    int m_nType;                // +0x00
    int m_nStrRef;              // +0x04
    CExoString m_sText;         // +0x08
    int m_nOkStrRef;            // +0x14
    int m_nCancelStrRef;        // +0x18
    CResRef m_resIcon;          // +0x1c
    int m_nFlags;               // +0x2c
    Vector3 m_vOkColor;         // +0x30
    int m_nCallbackId;          // +0x3c
    Vector3 m_vCancelColor;     // +0x40
    int m_nPriority;            // +0x4c

    SQueuedMessage();
};

class CExoLinkedList {
public:
    void AddTail(SQueuedMessage* pNode);
};

class CGui;

class CGuiMessageBox {
public:
    unsigned char m_pad04[0x44];        // +0x004
    unsigned int m_nFlags;              // +0x048
    unsigned char m_pad4c[0x84];        // +0x04c
    int m_bModal;                       // +0x0d0
    unsigned char m_padD4[0xc20];       // +0x0d4
    CExoLinkedList m_queuedMessages;    // +0xcf4
    unsigned char m_padCf5[0x0b];       // +0xcf5 .. +0xcff (sizeof == 0xd00)

    CGuiMessageBox(CGui* pOwner, const CResRef* pResGui);

    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual void Dummy8();
    virtual void Dummy9();
    virtual void Dummy10();
    virtual void Dummy11();
    virtual void Dummy12();
    virtual void Dummy13();
    virtual void Dummy14();
    virtual void SetVisible(int bVisible); // vtable +0x3c

    void DisplayMessage(
        int nType,
        int nStrRef,
        const CExoString* pText,
        int nOkStrRef,
        int nCancelStrRef,
        CResRef resIcon,
        int nFlags,
        const Vector3* pOkColor,
        int nCallbackId,
        const Vector3* pCancelColor,
        int nPriority);
};

class CGui {
public:
    unsigned char m_pad00[0x58];
    CGuiMessageBox* m_pMessageBox;

    void AddPanel(CGuiMessageBox* pPanel, int bShow, int bFocus);

    void Show(int nType, int nStrRef, intptr_t pText, int nOkStrRef, int nCancelStrRef, CResRef resIcon, int nFlags, intptr_t pOkColor, int nCallbackId, intptr_t pCancelColor, int nPriority, CResRef resGui);
};

void CGui::Show(int nType, int nStrRef, intptr_t pText, int nOkStrRef, int nCancelStrRef, CResRef resIcon, int nFlags, intptr_t pOkColor, int nCallbackId, intptr_t pCancelColor, int nPriority, CResRef resGui) {
    const CExoString* pMessageText = reinterpret_cast<const CExoString*>(pText);
    const Vector3* pColor1 = reinterpret_cast<const Vector3*>(pOkColor);
    const Vector3* pColor2 = reinterpret_cast<const Vector3*>(pCancelColor);

    if (m_pMessageBox == 0) {
        m_pMessageBox = new CGuiMessageBox(this, &resGui);
        AddPanel(m_pMessageBox, 1, 1);
        CGuiMessageBox* pBox = m_pMessageBox;
        pBox->m_bModal = 1;
        pBox->SetVisible((pBox->m_nFlags >> 1) & 1);
        m_pMessageBox->DisplayMessage(
            nType,
            nStrRef,
            pMessageText,
            nOkStrRef,
            nCancelStrRef,
            resIcon,
            nFlags,
            pColor1,
            nCallbackId,
            pColor2,
            nPriority);
    } else {
        SQueuedMessage* pMsg = new SQueuedMessage();
        pMsg->m_nType = nType;
        pMsg->m_nStrRef = nStrRef;
        pMsg->m_sText = *pMessageText;
        pMsg->m_nOkStrRef = nOkStrRef;
        pMsg->m_nCancelStrRef = nCancelStrRef;
        pMsg->m_resIcon = resIcon;
        pMsg->m_nFlags = nFlags;
        pMsg->m_vOkColor = *pColor1;
        pMsg->m_nCallbackId = nCallbackId;
        pMsg->m_vCancelColor = *pColor2;
        pMsg->m_nPriority = nPriority;
        m_pMessageBox->m_queuedMessages.AddTail(pMsg);
    }
}
