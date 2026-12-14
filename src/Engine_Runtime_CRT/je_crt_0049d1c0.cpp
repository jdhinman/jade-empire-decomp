// Function: je_crt_0049d1c0
// Address:  0x0049d1c0 (495 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:58:38.126Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049d1c0
/*
 * Notes:
 * CNWSVirtualMachineCommands::ExecuteCommandDelayCommand(int nCommandId, int nParameters) implements the NWScript DelayCommand(float fSeconds, action aActionToDelay) VM command. It pops fDelay (float) and pScript (CVirtualMachineScript*) from g_pGameApp->m_pVirtualMachine (+0x9c), returning -100 (0xffffff9c) if either pop fails, and logs "DelayCommand to future time: %f\n" via g_pExoBase->m_pDebug->WriteToLogFile. When m_nObjectType (+0x04) is 1, it verifies that the calling object exists via g_pGameApp->GetWorld()->GetGameObject(GetObjectId(), &pObj) (+0xa0, m_ObjectId at +0x08). On success, it schedules the delayed script on g_pGameApp->GetEventQueue()->AddEvent (+0xa8) with delay (int)(fDelay * 1000.0f), ownerId, targetId, g_nDelayEventId, and a stack-constructed CScriptHandle(pScript), then logs "DelayCommand successful.\n". If the caller is not an object or the object lookup fails, it logs the corresponding failure messages, deletes pScript if non-null, and returns 0. Declaring an empty ~CScriptHandle() {} and inline GetWorld/GetEventQueue getters reproduces MSVC 7.1's exact /G7 codegen including mov [esp+0x24], esp and inline fnstcw/fldcw/fistp.
 */

struct CObjectId {
    unsigned int m_nBits;
};

extern CObjectId g_InvalidObjectId;
extern unsigned char g_nLookupOk;
extern int g_nDelayEventId;

class CExoDebug {
public:
    void WriteToLogFile(const char* szFormat, ...);
};

struct CExoBase {
    unsigned char m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CVirtualMachineScript {
public:
    ~CVirtualMachineScript();
};

class CScriptHandle {
public:
    void* m_pData;
    int m_nFlags;
    CScriptHandle(CVirtualMachineScript* pScript);
    CScriptHandle(const CScriptHandle& rhs);
    ~CScriptHandle() {}
};

class CVirtualMachine {
public:
    int StackPopFloat(float* pOut);
    int StackPopCommand(CVirtualMachineScript** ppOut);
};

class CGameObject;

class CWorldManager {
public:
    unsigned char GetGameObject(const CObjectId& id, CGameObject** ppOut);
};

class CEventQueue {
public:
    void AddEvent(int nArg0, int nDelayMs, const CObjectId& ownerId, const CObjectId& targetId, int nEventType, CScriptHandle hScript);
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CWorldManager* m_pWorld;
    unsigned char m_pad04[0x04];
    CEventQueue* m_pEventQueue;

    inline CWorldManager* GetWorld() { return m_pWorld; }
    inline CEventQueue* GetEventQueue() { return m_pEventQueue; }
};

extern CGameApp* g_pGameApp;

class CNWSVirtualMachineCommands {
public:
    unsigned char m_pad00[0x04];
    int m_nObjectType;
    CObjectId m_ObjectId;

    inline CObjectId GetObjectId() const { return m_ObjectId; }
    int ExecuteCommandDelayCommand(int nCommandId, int nParameters);
};

int CNWSVirtualMachineCommands::ExecuteCommandDelayCommand(int nCommandId, int nParameters) {
    CVirtualMachineScript* pScript = 0;
    CVirtualMachine* pVM = g_pGameApp->m_pVirtualMachine;
    float fDelay;

    int bPopped = pVM->StackPopFloat(&fDelay);
    if (bPopped) {
        bPopped = pVM->StackPopCommand(&pScript);
    }
    if (!bPopped) {
        return -100;
    }

    g_pExoBase->m_pDebug->WriteToLogFile("DelayCommand to future time: %f\n", fDelay);

    if (m_nObjectType == 1) {
        CGameObject* pObj;
        if (g_pGameApp->GetWorld()->GetGameObject(GetObjectId(), &pObj) == g_nLookupOk) {
            CObjectId ownerId = g_InvalidObjectId;
            if (m_nObjectType == 1) {
                ownerId = m_ObjectId;
            }
            CObjectId targetId = m_ObjectId;
            g_pGameApp->GetEventQueue()->AddEvent(0, (int)(fDelay * 1000.0f), ownerId, targetId, g_nDelayEventId, CScriptHandle(pScript));
            g_pExoBase->m_pDebug->WriteToLogFile("DelayCommand successful.\n");
            return 0;
        } else {
            g_pExoBase->m_pDebug->WriteToLogFile("DelayCommand failed.  Object doesn't exist.\n");
            if (pScript) {
                delete pScript;
                pScript = 0;
            }
            g_pExoBase->m_pDebug->WriteToLogFile("AtTime Denied.  Object doesn't exist.\n");
            return 0;
        }
    } else {
        g_pExoBase->m_pDebug->WriteToLogFile("DelayCommand failed.  Not run from object.\n");
        if (pScript) {
            delete pScript;
            pScript = 0;
        }
        g_pExoBase->m_pDebug->WriteToLogFile("AtTime Denied.  Not run from object.\n");
        return 0;
    }
}
