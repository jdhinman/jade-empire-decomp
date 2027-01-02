// Function: je_crt_0049d3b0
// Address:  0x0049d3b0 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:54:22.850Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049d3b0
/*
 * Notes:
 * Script command handler, __stdcall with two unused arguments, ret 0x8. It pops an object id and then an integer from the virtual machine at app+0x9c, returning -100 if either pop fails. The id is copied to a temporary whose address goes to the object lookup at 0x00461950 on app+0xa0. If the object converts through virtual slot +0x18, the integer is looked up with 0x004bd360, and when the result is not -1 the element of the container at +0x464 is fetched and the byte at +0x05 of that entry is pushed. Every other case pushes 0. A failed push returns -99. The names Style and Level are inferred placeholders; offsets and return codes come from the listing.
 */

class CObjectId {
public:
    unsigned long m_nId;
    CObjectId(unsigned long nId) { m_nId = nId; }
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pObjectId);
    int StackPopInteger(int* pValue);
    int StackPushInteger(int nValue);
};

struct StyleEntry {
    char m_pad00[5];
    unsigned char m_nLevel; // +0x05
};

class CStyleList {
public:
    StyleEntry*& operator[](int nIndex);
};

class CNWSCreature {
public:
    char m_pad000[0x464];
    CStyleList m_lstStyles; // +0x464

    CStyleList& GetStyles() { return m_lstStyles; }

    int FindStyle(int nStyleId);
};

class CNWSObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual CNWSCreature* AsCreature(); // +0x18
};

class CClientExoApp {
public:
    CNWSObject* GetGameObject(const CObjectId& oidObject);
};

class CAppManager {
public:
    char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CClientExoApp* m_pClientExoApp;     // +0xa0

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

int __stdcall sub_0049d3b0(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nLevel = 0;
    unsigned long oidCreature;
    int nStyleId;
    if (!pVM->StackPopObject(&oidCreature)) {
        return -100;
    }
    if (!pVM->StackPopInteger(&nStyleId)) {
        return -100;
    }

    CNWSObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(CObjectId(oidCreature));
    if (pObject && pObject->AsCreature()) {
        int nIndex = pObject->AsCreature()->FindStyle(nStyleId);
        if (nIndex != -1) {
            nLevel = pObject->AsCreature()->GetStyles()[nIndex]->m_nLevel;
        }
    }

    if (!pVM->StackPushInteger(nLevel)) {
        return -99;
    }
    return 0;
}
