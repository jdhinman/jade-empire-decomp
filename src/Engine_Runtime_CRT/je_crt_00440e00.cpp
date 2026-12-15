// Function: je_crt_00440e00
// Address:  0x00440e00 (462 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:02:56.197Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_00440e00
/*
 * Notes:
 * CCombatStyleManager::UnloadStyleResources(int nStyleId) releases combat-style animation resources for a creature and removes the style ID from the manager's loaded-style list.
 * 
 * Key structures and offsets:
 * - CCombatStyleManager: m_pCreature at +0x000 (CSWSCreature*), m_aLoadedStyleIds at +0x340 (CExoArrayList<int>).
 * - CSWSCreature: virtual GetModel() at vtable +0xcc (slot 51), m_nKeepAnimActive flag at +0x588, and OnStyleUnloaded(int).
 * - CAppManager: m_pRules at +0xac (via inline GetRules()), CRules::m_pStyleTable at +0x0c, CRulesStyleTable::m_pStyles at +0x4c (stride 0xbc / 188 bytes per CStyleEntry, CResRef m_resAnim at +0x50).
 * - CModelObject::GetAnimLayer(int) at vtable +0x0c; CAnimLayer::UnloadAnimBank (+0x2c), HasAnimBank (+0x30), SetActive (+0x40).
 * 
 * Algorithm: queries the creature's model and returns early if null or nStyleId < 0. Resolves the style's animation ResRef string, then for animation layers 0xff and 0xfe unloads the bank if present (releasing the style table ref) and deactivates the layer when m_nKeepAnimActive is zero. Finally notifies the creature and removes nStyleId from m_aLoadedStyleIds if present. Defining CExoArrayList::Remove in-TU enables MSVC 7.1 to enregister nStyleId in EBX while passing &nStyleId by reference, and GetRules() matches the exact scratch register phase.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    CExoString();
    ~CExoString();
    CExoString& operator=(const char* szStr);
    char* CStr();
};

class CResRef {
public:
    unsigned char m_pad[0x10];
    char* GetResRefStr();
};

template <class T>
class CExoArrayList {
public:
    int m_nNumElements;
    int m_nAllocatedSize;
    T*  m_pElements;

    int Contains(const T& val) {
        int nCount = 0;
        for (int i = 0; i < m_nNumElements; i++) {
            if (m_pElements[i] == val) {
                nCount++;
            }
        }
        return nCount;
    }

    __declspec(noinline) void Remove(const T& val) {
        int i = 0;
        for (; i < m_nNumElements; i++) {
            if (m_pElements[i] == val) {
                break;
            }
        }
        if (i < m_nNumElements) {
            m_nNumElements--;
            for (int j = i; j < m_nNumElements; j++) {
                m_pElements[j] = m_pElements[j + 1];
            }
        }
    }
};

class CAnimLayer {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void UnloadAnimBank(const char* szBank);  // +0x2c
    virtual bool HasAnimBank(const char* szBank);     // +0x30
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void SetActive(int nActive);              // +0x40
};

class CModelObject {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual CAnimLayer* GetAnimLayer(int nLayerId);   // +0x0c
};

class CSWSCreature {
public:
    virtual void VFunc0();
    virtual void VFunc1();
    virtual void VFunc2();
    virtual void VFunc3();
    virtual void VFunc4();
    virtual void VFunc5();
    virtual void VFunc6();
    virtual void VFunc7();
    virtual void VFunc8();
    virtual void VFunc9();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void VFunc36();
    virtual void VFunc37();
    virtual void VFunc38();
    virtual void VFunc39();
    virtual void VFunc40();
    virtual void VFunc41();
    virtual void VFunc42();
    virtual void VFunc43();
    virtual void VFunc44();
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual void VFunc48();
    virtual void VFunc49();
    virtual void VFunc50();
    virtual CModelObject* GetModel();                 // +0xcc (slot 51)

    unsigned char m_pad04[0x584];
    int m_nKeepAnimActive;                            // +0x588

    void OnStyleUnloaded(int nStyleId);
};

struct CStyleEntry {
    unsigned char m_pad00[0x50];
    CResRef m_resAnim;                                // +0x50
    unsigned char m_pad60[0x5c];                      // total = 0xbc (188 B)
};

class CRulesStyleTable {
public:
    unsigned char m_pad00[0x4c];
    CStyleEntry* m_pStyles;                           // +0x4c

    void ReleaseStyleAnim(int nStyleId);
};

class CRules {
public:
    unsigned char m_pad00[0x0c];
    CRulesStyleTable* m_pStyleTable;                  // +0x0c
};

class CAppManager {
public:
    unsigned char m_pad00[0xac];
    CRules* m_pRules;                                 // +0xac

    CRules* GetRules() {
        return m_pRules;
    }
};

extern CAppManager* g_pAppManager;

class CCombatStyleManager {
public:
    CSWSCreature* m_pCreature;                        // +0x000
    unsigned char m_pad04[0x33c];
    CExoArrayList<int> m_aLoadedStyleIds;             // +0x340

    void UnloadStyleResources(int nStyleId);
};

void CCombatStyleManager::UnloadStyleResources(int nStyleId) {
    CExoString sAnimResName;
    CModelObject* pModel = m_pCreature->GetModel();
    if (!pModel || nStyleId < 0) {
        return;
    }

    sAnimResName = g_pAppManager->GetRules()->m_pStyleTable->m_pStyles[nStyleId].m_resAnim.GetResRefStr();

    CAnimLayer* pPrimaryLayer = pModel->GetAnimLayer(0xff);
    CRules* pRules = g_pAppManager->GetRules();
    if (pPrimaryLayer) {
        if (pPrimaryLayer->HasAnimBank(sAnimResName.CStr())) {
            pPrimaryLayer->UnloadAnimBank(sAnimResName.CStr());
            pRules->m_pStyleTable->ReleaseStyleAnim(nStyleId);
        }
        if (!m_pCreature->m_nKeepAnimActive) {
            pPrimaryLayer->SetActive(0);
        }
    }

    CAnimLayer* pSecondaryLayer = pModel->GetAnimLayer(0xfe);
    if (pSecondaryLayer) {
        if (pSecondaryLayer->HasAnimBank(sAnimResName.CStr())) {
            pSecondaryLayer->UnloadAnimBank(sAnimResName.CStr());
            pRules->m_pStyleTable->ReleaseStyleAnim(nStyleId);
        }
        if (!m_pCreature->m_nKeepAnimActive) {
            pSecondaryLayer->SetActive(0);
        }
    }

    m_pCreature->OnStyleUnloaded(nStyleId);
    if (m_aLoadedStyleIds.Contains(nStyleId)) {
        m_aLoadedStyleIds.Remove(nStyleId);
    }
}
