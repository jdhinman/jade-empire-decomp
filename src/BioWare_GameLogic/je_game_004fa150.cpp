// Function: je_game_004fa150
// Address:  0x004fa150 (323 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:13:59.945Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004fa150
/*
 * Notes:
 * Event dispatcher for merchant/store objects (`CStore::EventHandler`, originally in `.\cstore.cpp`).
 * 
 * Signature & Parameters:
 * `__thiscall` member function taking `(unsigned int nEventId, unsigned int nCallerId, CEventArg eventArg)` (`ret 0x18`), where `eventArg` is a 16-byte handle passed by value with a non-trivial destructor (`0x4012A0`, SEH state 0).
 * 
 * Algorithm & Side Effects:
 * 1. Constructs a local 12-byte `CExoString` (`sScript`, SEH state 1).
 * 2. If `nEventId == g_nEventDestroy` (`ds:0x6E1494`, value `3`), calls virtual `SetActive(0)` (vtable `+0xB0`) and removes the store from the world via `g_pAppManager->m_pWorld->RemoveStore(&m_nObjectId)` (`0x461740`, `m_nObjectId` at `+0x08`).
 * 3. Else if `nEventId == g_nEventScript` (`ds:0x6E148C`, value `1`), extracts `CStoreEventData* pData = eventArg.GetData()` (`0x401DC0`). Asserts at `.\cstore.cpp` line `0x109` (265) if `pData == NULL`.
 * 4. Switches on `pData->m_nEventType` (`uint16_t` at `[pData+0]`): maps `0x16 -> slot 9`, `0x17 -> slot 10`, `0x1E -> slot 7` via virtual `GetScriptResRef(slot)` (vtable `+0xC0`). If non-null, extracts the script name via `GetString(&sScript)` (`0x654E20`) and executes `pVM->RunScript(&sScript, m_nObjectId, 1)` (`0x697840`).
 * 5. Destroys and frees `pData` (`0x478FE0` + `operator delete`), calls `eventArg.Release()` (`0x401C00`), and unwinds `sScript` and `eventArg`.
 * 
 * Codegen Details:
 * Repeating the `if (pScriptRes) { ... RunScript(...); }` block inside each `switch` case (which MSVC tail-merges) and caching `nObjId`/`pVM` in locals reproduces all 90 instructions and exact `eax`/`edx`/`esi` register coloring.
 */

#include "je_common.h"

class CExoString12 {
public:
    char* m_sString;
    int m_nLength;
    int m_nBufferLength;

    CExoString12();
    ~CExoString12();
};

class CExoDebug {
public:
    void Assert(int nLine, const char* pszFile, const char* pszMsg);
};

struct CExoBase {
    int m_nPad[2];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CVirtualMachine {
public:
    void RunScript(CExoString12* pScript, unsigned int nObjectId, int bValid);
};

class CWorldManager {
public:
    void RemoveStore(unsigned int* pObjectId);
};

struct CAppManager {
    int m_nPad[0x9C / 4];
    CVirtualMachine* m_pVirtualMachine;
    CWorldManager* m_pWorld;
};

extern CAppManager* g_pAppManager;

class CScriptResRef {
public:
    void GetString(CExoString12* pOut);
};

struct CStoreEventData {
    unsigned short m_nEventType;
    unsigned short m_nPad02;

    ~CStoreEventData();
};

class CEventArg {
public:
    int m_nData[4];

    ~CEventArg();
    CStoreEventData* GetData();
    void Release();
};

extern unsigned int g_nEventDestroy;
extern unsigned int g_nEventScript;

class CStore {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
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
    virtual void SetActive(int bActive);
    virtual void VFunc45();
    virtual void VFunc46();
    virtual void VFunc47();
    virtual CScriptResRef* GetScriptResRef(int nScriptSlot);

    int m_nPad04;
    unsigned int m_nObjectId;

    void EventHandler(unsigned int nEventId, unsigned int nCallerId, CEventArg eventArg);
};

void CStore::EventHandler(unsigned int nEventId, unsigned int nCallerId, CEventArg eventArg) {
    CExoString12 sScript;

    if (nEventId == g_nEventDestroy) {
        SetActive(0);
        g_pAppManager->m_pWorld->RemoveStore(&m_nObjectId);
    } else if (nEventId == g_nEventScript) {
        CStoreEventData* pData = eventArg.GetData();
        if (pData == 0) {
            g_pExoBase->m_pDebug->Assert(0x109, ".\\cstore.cpp", "CStore::EventHandler processing an event without data");
        }

        CScriptResRef* pScriptRes;
        switch (pData->m_nEventType) {
            case 0x1E:
                pScriptRes = GetScriptResRef(7);
                if (pScriptRes != 0) {
                    pScriptRes->GetString(&sScript);
                    unsigned int nObjId = m_nObjectId;
                    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
                    pVM->RunScript(&sScript, nObjId, 1);
                }
                break;
            case 0x16:
                pScriptRes = GetScriptResRef(9);
                if (pScriptRes != 0) {
                    pScriptRes->GetString(&sScript);
                    unsigned int nObjId = m_nObjectId;
                    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
                    pVM->RunScript(&sScript, nObjId, 1);
                }
                break;
            case 0x17:
                pScriptRes = GetScriptResRef(10);
                if (pScriptRes != 0) {
                    pScriptRes->GetString(&sScript);
                    unsigned int nObjId = m_nObjectId;
                    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
                    pVM->RunScript(&sScript, nObjId, 1);
                }
                break;
        }

        delete pData;
    }

    eventArg.Release();
}
