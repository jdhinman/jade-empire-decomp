// Function: je_game_0049d950
// Address:  0x0049d950 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:55:00.164Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0049d950
/*
 * Notes:
 * Iterator-style script command, __stdcall (command id, parameter count), ret 0x8. For command 0x153 it pops an object id from the virtual machine at app+0x9c into a global and resets a global index to 0; a failed pop stores a global id value (presumably the invalid id) and returns -100. Any other command keeps the stored object and adds 1 to the index. If the object exists and converts through virtual slot +0x78, the indexed call at 0x0049c8f0 returns an entry, and when the byte at entry+3 is set the 16-bit value at entry+0 is pushed. A missing entry, a clear byte or a failed conversion pushes -1; a missing object pushes 0. A failed push returns -99. The state is global, so nested loops interfere. Entry names are inferred.
 */

class CObjectId {
public:
    unsigned long m_nId;
    CObjectId(unsigned long nId) { m_nId = nId; }
};

class CVirtualMachine {
public:
    int StackPopObject(unsigned long* pObjectId);
    int StackPushInteger(int nValue);
};

struct EffectIcon {
    unsigned short m_nIconId; // +0x00
    unsigned char m_nPad02;
    unsigned char m_bActive;  // +0x03
};

class CNWSCreature {
public:
    EffectIcon* GetEffectIcon(int nIndex);
};

class CNWSObject {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void Slot6c();
    virtual void Slot70();
    virtual void Slot74();
    virtual CNWSCreature* AsCreature(); // +0x78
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
extern unsigned long g_oidInvalid;
extern unsigned long g_oidIterator;
extern int g_nIteratorIndex;

int __stdcall sub_0049d950(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    int nIconId = 0;
    if (nCommandId == 0x153) {
        if (!pVM->StackPopObject(&g_oidIterator)) {
            g_oidIterator = g_oidInvalid;
            return -100;
        }
        g_nIteratorIndex = 0;
    } else {
        g_nIteratorIndex++;
    }

    CNWSObject* pObject = g_pAppManager->GetClientExoApp()->GetGameObject(CObjectId(g_oidIterator));
    if (pObject) {
        EffectIcon* pIcon;
        if (pObject->AsCreature() && (pIcon = pObject->AsCreature()->GetEffectIcon(g_nIteratorIndex)) != 0 &&
            pIcon->m_bActive) {
            nIconId = pIcon->m_nIconId;
        } else {
            nIconId = -1;
        }
    }

    if (!pVM->StackPushInteger(nIconId)) {
        return -99;
    }
    return 0;
}
