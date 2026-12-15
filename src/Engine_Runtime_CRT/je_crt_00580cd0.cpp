// Function: je_crt_00580cd0
// Address:  0x00580cd0 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:16:20.128Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00580cd0
/*
 * Notes:
 * CGuiStatusOverlay::ShowNotificationById(int nNotificationId) resolves the localized title string and icon resource reference for a notification identifier and enqueues it onto the overlay's secondary notification queue.
 * 
 * Parameters & Key Offsets:
 * - this (ecx -> esi): CGuiStatusOverlay HUD notification controller instance.
 * - this + 0x140C (m_aSecondaryQueue): secondary notification queue passed by address to EnqueueNotification.
 * - nNotificationId (stack +0x4, ret 0x4): integer notification/achievement/status entry ID.
 * - g_pClientExoApp + 0xBC: pointer to global CTlkTable retrieved via CClientExoApp::GetTlkTable().
 * - CExoString (12 bytes): char* m_sString (+0x0), uint32_t m_nBufferLength (+0x4), int32_t m_nPoolId (+0x8).
 * 
 * Algorithm & Side Effects:
 * Queries GetNotificationTitleStrRef(nNotificationId) for the TLK StrRef, retrieves the icon name via GetNotificationIcon(nNotificationId) into local sIconResRef, looks up the localized title via CTlkTable::GetSimpleString(nTitleStrRef, 1, 0) into local sTitle, and calls EnqueueNotification(sTitle, sIconResRef, &m_aSecondaryQueue) passing both CExoStrings by value. Destroys sTitle then sIconResRef under C++ EH unwinding.
 * 
 * Compiler Codegen:
 * Using inline CClientExoApp::GetTlkTable() matches MSVC 7.1's exact load ordering of [ecx+0xBC] before pushing the sret pointer in edx.
 */

typedef unsigned int uint32_t;
typedef int int32_t;

class CExoString {
public:
    char* m_sString;
    uint32_t m_nBufferLength;
    int32_t m_nPoolId;

    CExoString();
    CExoString(const char* sSource);
    CExoString(const CExoString& sOther);
    ~CExoString();
};

class CTlkTable {
public:
    CExoString GetSimpleString(uint32_t nStrRef, int bUseMale, int bUnused);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0xBC];
    CTlkTable* m_pTlkTable;

    CTlkTable* GetTlkTable() { return m_pTlkTable; }
};

extern CClientExoApp* g_pClientExoApp;

class CNotificationQueue {
public:
    int m_nReserved;
};

class CGuiStatusOverlay {
public:
    unsigned char m_pad00[0x140C];
    CNotificationQueue m_aSecondaryQueue;

    uint32_t GetNotificationTitleStrRef(int nNotificationId);
    CExoString GetNotificationIcon(int nNotificationId);
    void EnqueueNotification(CExoString sTitle, CExoString sIconResRef, CNotificationQueue* pQueue);
    void ShowNotificationById(int nNotificationId);
};

void CGuiStatusOverlay::ShowNotificationById(int nNotificationId) {
    uint32_t nTitleStrRef = GetNotificationTitleStrRef(nNotificationId);
    CExoString sIconResRef = GetNotificationIcon(nNotificationId);
    CExoString sTitle = g_pClientExoApp->GetTlkTable()->GetSimpleString(nTitleStrRef, 1, 0);
    EnqueueNotification(sTitle, sIconResRef, &m_aSecondaryQueue);
}
