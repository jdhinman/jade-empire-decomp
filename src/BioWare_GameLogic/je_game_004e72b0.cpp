// Function: je_game_004e72b0
// Address:  0x004e72b0 (319 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:09:02.949Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004e72b0
/*
 * Notes:
 * Implements DuplicateHenchmanStore() in BioWare_GameLogic.cpp, cloning the henchman store game object tagged "j00h_henchstore" into a duplicate store tagged "j00h_henchstorea".
 * 
 * Key Structures & Offsets:
 * - Accesses CServerExoApp* via g_pAppManager->m_pServerExoApp (+0xa0) through an inline GetServerExoApp() accessor.
 * - CNWSObject stores its object ID m_idSelf at +0x8, its 16-byte template CResRef m_resRef at +0xc, and its 12-byte CExoString m_sTag at +0x20, with virtual slots AsStore() (+0x40) and Initialize() (+0xac).
 * 
 * Algorithm & Side Effects:
 * - Initializes bResult = 0 and looks up "j00h_henchstore" via CServerExoApp::GetObjectByTag(sTag, 0, 0), resolving the returned ID with GetGameObject(&oidStore).
 * - If the store object exists, spawns a new object of type 0xe from pStore->m_resRef via CreateObject(pStore->m_resRef, 0xe).
 * - When creation succeeds, calls pCopy->Initialize(), copies store contents with pCopy->AsStore()->CopyFrom(pStore), assigns pCopy->m_sTag = "j00h_henchstorea", and registers the clone in the lookup table via AddObjectToLookupTable(&pCopy->m_sTag, pCopy->m_idSelf, 1).
 * - Returns 1 if "j00h_henchstore" was found (even if cloning returns null), or 0 otherwise.
 * 
 * Codegen Notes:
 * - Combining the inline GetServerExoApp() helper with a named CExoString sTag scope and int bResult = 0 reproduces MSVC 7.1's exact esi zero-hoisting, CResRef by-value copy register allocation, and EH state transitions (92/92 instructions, 0 stack delta).
 */

struct CResRef {
    char m_resRef[16];
};

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString(const char* sSource);
    ~CExoString();
    CExoString& operator=(const CExoString& rhs);
};

class CNWSObject;

class CNWSStore {
public:
    void CopyFrom(CNWSObject* pSource);
};

class CNWSObject {
public:
    unsigned char m_pad04[0x04];
    unsigned int m_idSelf;          // 0x08
    CResRef m_resRef;               // 0x0c
    unsigned char m_pad1c[0x04];    // 0x1c
    CExoString m_sTag;              // 0x20

    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual CNWSStore* AsStore();   // +0x40 (slot 16)
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Initialize();      // +0xac (slot 43)
};

class CServerExoApp {
public:
    unsigned int GetObjectByTag(const CExoString& sTag, int nIndex, int bGlobal);
    CNWSObject* GetGameObject(unsigned int* pObjectId);
    CNWSObject* CreateObject(CResRef resRef, int nObjectType);
    void AddObjectToLookupTable(CExoString* pTag, unsigned int nObjectId, int bReplace);
};

struct CAppManager {
    unsigned char m_pad00[0xa0];
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

static inline CServerExoApp* GetServerExoApp() {
    return g_pAppManager->m_pServerExoApp;
}

int DuplicateHenchmanStore() {
    int bResult = 0;
    unsigned int oidStore;
    {
        CExoString sTag("j00h_henchstore");
        oidStore = GetServerExoApp()->GetObjectByTag(sTag, 0, 0);
    }
    CNWSObject* pStore = GetServerExoApp()->GetGameObject(&oidStore);
    if (pStore != 0) {
        CNWSObject* pCopy = GetServerExoApp()->CreateObject(pStore->m_resRef, 0xe);
        if (pCopy != 0) {
            pCopy->Initialize();
            pCopy->AsStore()->CopyFrom(pStore);
            pCopy->m_sTag = "j00h_henchstorea";
            GetServerExoApp()->AddObjectToLookupTable(&pCopy->m_sTag, pCopy->m_idSelf, 1);
        }
        bResult = 1;
    }
    return bResult;
}
