// Function: je_crt_00569be0
// Address:  0x00569be0 (360 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:23:27.568Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00569be0
/*
 * Notes:
 * CStartMenu::GetStartRoomName (Engine_Runtime_CRT.cpp) looks up the current start-room area name from startrooms.2da, configures the menu preview controller's resource reference, and returns the resolved room name by value as a CExoString.
 * 
 * Parameters and struct layout:
 * - __thiscall returning CExoString by value (hidden return-value pointer in stack arg +0x04, ret 0x4).
 * - Global g_pAppManager holds CClientExoApp* m_pClientExoApp at +0xB8, which stores the 1-based int m_nStartRoomIndex at +0x18C.
 * - CStartMenu embeds CPreviewController at +0x3CC and CResRef m_cDefaultResRef (16 bytes) at +0x126C.
 * - C2DA (size 0x84) exposes virtual destructor at vtable +0x00 and an embedded C2DATable subobject at +0x1C (GetNumRows at vtable +0x08, GetCExoStringEntry at vtable +0x0C).
 * 
 * Algorithm and side effects:
 * 1. Reads nRoomIndex from g_pAppManager->m_pClientExoApp->m_nStartRoomIndex, allocates and loads new C2DA("startrooms", 0).
 * 2. Clamps nRoomIndex to GetNumRows() and converts to 0-based (nRoomIndex--), then reads column 1 into sRoomName.
 * 3. Checks column 2 via GetINTEntry; if non-zero, passes m_cDefaultResRef to m_cPreviewController.SetResRef(..., 0), otherwise passes an empty CResRef("").
 * 4. If global g_bOverrideStartRoom is non-zero, overrides sRoomName with "AUI2".
 * 5. Deletes pStartRooms and returns sRoomName.
 * 
 * Edge cases and codegen notes:
 * Clamps out-of-range high indices to the final 2DA row. Under MSVC 7.1 /O2 /EHsc /G7, implicit CResRef("startrooms") construction avoids an extra 16-byte temp, scoping nUseDefault lets it share the 4-byte new-temp slot [esp+0x10] (0x2C local frame, no /GS cookie), and caching pApp = g_pAppManager->m_pClientExoApp preserves EAX reuse and defers spilling ECX (this) until the operator new call.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    unsigned int m_nLength;

    CExoString();
    CExoString(const CExoString& sOther);
    ~CExoString();
    CExoString& operator=(const char* sOther);
};

class CResRef {
public:
    unsigned int m_nResRef[4];
    CResRef(const char* sName);
};

class C2DATable {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual int GetNumRows();
    virtual int GetCExoStringEntry(int nRow, int nCol, CExoString* pOut);
};

class C2DA {
public:
    virtual ~C2DA();

    unsigned char m_pad04[0x18];
    C2DATable m_cTable;
    unsigned char m_pad20[0x64];

    C2DA(CResRef cResRef, int bSetAutoRequest);
    int Load2DArray();
    int GetINTEntry(int nRow, int nCol, int* pOut);
};

class CClientExoApp {
public:
    unsigned char m_pad00[0x18C];
    int m_nStartRoomIndex;
};

class CAppManager {
public:
    unsigned char m_pad00[0xB8];
    CClientExoApp* m_pClientExoApp;
};

extern CAppManager* g_pAppManager;
extern int g_bOverrideStartRoom;

class CPreviewController {
public:
    void SetResRef(const CResRef& cResRef, int bFlag);
};

class CStartMenu {
public:
    unsigned char m_pad00[0x3CC];
    CPreviewController m_cPreviewController;
    unsigned char m_pad3CD[0x126C - 0x3CD];
    CResRef m_cDefaultResRef;

    CExoString GetStartRoomName();
};

CExoString CStartMenu::GetStartRoomName() {
    CClientExoApp* pApp = g_pAppManager->m_pClientExoApp;
    int nRoomIndex = pApp->m_nStartRoomIndex;
    C2DA* pStartRooms = new C2DA("startrooms", 0);
    pStartRooms->Load2DArray();

    int nNumRows = pStartRooms->m_cTable.GetNumRows();
    if (nRoomIndex > nNumRows) {
        nRoomIndex = nNumRows;
    }
    nRoomIndex--;

    CExoString sRoomName;
    pStartRooms->m_cTable.GetCExoStringEntry(nRoomIndex, 1, &sRoomName);

    {
        int nUseDefault;
        if (pStartRooms->GetINTEntry(nRoomIndex, 2, &nUseDefault) && nUseDefault) {
            m_cPreviewController.SetResRef(m_cDefaultResRef, 0);
        } else {
            CResRef cEmpty("");
            m_cPreviewController.SetResRef(cEmpty, 0);
        }
    }

    if (g_bOverrideStartRoom) {
        sRoomName = "AUI2";
    }

    delete pStartRooms;
    return sRoomName;
}
