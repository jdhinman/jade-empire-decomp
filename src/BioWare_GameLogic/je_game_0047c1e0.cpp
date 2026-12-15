// Function: je_game_0047c1e0
// Address:  0x0047c1e0 (645 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T05:39:49.537Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047c1e0
/*
 * Notes:
 * Implements the NWScript virtual machine command handler `CNWVirtualMachineCommands::ExecuteCommandActionMoveToLocation` (`__thiscall`, 2 stack args: `nCommandId`, `nParameters`, 645 bytes) covering both `ActionMoveToLocation` (0x15) and `ActionForceMoveToLocation` (0x17e). Pops a `CScriptLocation*` (engine struct type 2) and `bRun` integer from `g_pAppManager->m_pVM` (+0x9c), plus optional `fTimeout` (default 30.0f, for 0x17e) and optional `nMoveStyle` (default -1, when `nParameters > 3` for 0x17e or `> 2` for 0x15), returning `-100` (and deleting `pLoc`) on any stack-pop failure. When `m_bValidObject == 1` (+0x04), resolves `m_oidObjectRunScript` (+0x08) via `CAppManager::GetObjectArray()->GetGameObject()`, verifies `AsNWSObject()` (vtable +0x18), logs `"Script Command: MoveToPoint %s (%f,%f,%f)\n"`, resolves `pLoc->m_oidArea` (+0x18, falling back to `CGameObject::GetArea()`), and verifies the object type bits equal 2. If valid, calls `pObj->AsNWSObject()->AddMoveToPointAction(0xffff, pLoc->m_vPosition, g_oidInvalid, bRun, 0, timeout, nMoveStyle, -1)` (passing 0.0f for 0x15 or `fTimeout` for 0x17e), deletes `pLoc`, and returns 0. On failure, deletes `pLoc` and logs the command-specific failure message. Codegen note: putting the 8 arguments on `AddMoveToPointAction` (with 0-arg vcall `AsNWSObject()`) and using `CAppManager::GetObjectArray()` reproduces the exact `edx/esi` vector copy, `ecx` receiver scheduling, and tail-merged `if/else if` call.
 */

typedef unsigned int uint32_t;

struct CVector { float x, y, z; };

struct CExoString {
    char* m_sString;
    const char* CStr() const;
};

struct CScriptLocation {
    CVector m_vPosition;
    float m_vOrientation[3];
    int m_oidArea;
    int m_pad1c[8];
    ~CScriptLocation();
};

struct CNWSObject;

struct CGameObject {
    virtual int v0();
    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual CNWSObject* AsNWSObject();
    int m_nObjectType;
    uint32_t m_oidSelf;
    char m_pad0c[0x14];
    CExoString m_sTag;
    int GetArea();
};

struct CNWSObject {
    void AddMoveToPointAction(int nGroupId, CVector vPos, int oidArea, int bRun, int nUnknown, float fTimeout, int nMoveStyle, int nEndId);
};

struct CVirtualMachine {
    int StackPopEngineStructure(int nStructType, CScriptLocation** ppLoc);
    int StackPopInteger(int* pVal);
    int StackPopFloat(float* pVal);
};

struct CObjectArray {
    char GetGameObject(int* pOid, void** ppObj);
};

struct CAppManager {
    char m_pad00[0x9c];
    CVirtualMachine* m_pVM;
    CObjectArray* m_pObjectArray;

    CObjectArray* GetObjectArray() { return m_pObjectArray; }
};

struct CExoDebug {
    char m_pad00[0x8];
    void* m_pLog;
};

extern CAppManager* g_pAppManager;
extern CExoDebug* g_pExoDebug;
extern char g_nObjArraySuccess;
extern unsigned int g_nObjTypeMask;
extern unsigned int g_nObjTypeShift;
extern int g_oidInvalid;

void WriteToLogFile(void* pLog, const char* szFmt, ...);

struct CNWVirtualMachineCommands {
    int m_nField00;
    int m_bValidObject;
    int m_oidObjectRunScript;
    int ExecuteCommandActionMoveToLocation(int nCommandId, int nParameters);
};

int CNWVirtualMachineCommands::ExecuteCommandActionMoveToLocation(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVM;
    int bRun = 0;
    float fTimeout = 30.0f;
    int nMoveStyle = -1;
    CScriptLocation* pLoc;
    void* pObj;
    int pArea;

    if (!pVM->StackPopEngineStructure(2, &pLoc))
        return -100;
    if (!pVM->StackPopInteger(&bRun)) {
        delete pLoc;
        return -100;
    }
    if (nCommandId == 0x17e && !pVM->StackPopFloat(&fTimeout)) {
        delete pLoc;
        return -100;
    }
    if (nParameters > ((nCommandId == 0x17e) ? 3 : 2) && !pVM->StackPopInteger(&nMoveStyle)) {
        delete pLoc;
        return -100;
    }

    if (m_bValidObject == 1) {
        int oidTarget = m_oidObjectRunScript;
        char cRes = g_pAppManager->GetObjectArray()->GetGameObject(&oidTarget, &pObj);
        if (cRes == g_nObjArraySuccess) {
            if (((CGameObject*)pObj)->AsNWSObject()) {
                void* pLog = g_pExoDebug->m_pLog;
                WriteToLogFile(pLog, "Script Command: MoveToPoint %s (%f,%f,%f)\n",
                    ((CGameObject*)pObj)->m_sTag.CStr(),
                    pLoc->m_vPosition.x, pLoc->m_vPosition.y, pLoc->m_vPosition.z);
                oidTarget = pLoc->m_oidArea;
                char cAreaRes = g_pAppManager->GetObjectArray()->GetGameObject(&oidTarget, (void**)&pArea);
                if (cAreaRes != g_nObjArraySuccess)
                    pArea = ((CGameObject*)pObj)->GetArea();
                if (pArea != 0 && ((((CGameObject*)pObj)->m_oidSelf & g_nObjTypeMask) >> g_nObjTypeShift) == 2) {
                    int oidArea = g_oidInvalid;
                    if (nCommandId == 0x15) {
                        ((CGameObject*)pObj)->AsNWSObject()->AddMoveToPointAction(0xffff, pLoc->m_vPosition, oidArea, bRun, 0, 0.0f, nMoveStyle, -1);
                    } else if (nCommandId == 0x17e) {
                        ((CGameObject*)pObj)->AsNWSObject()->AddMoveToPointAction(0xffff, pLoc->m_vPosition, oidArea, bRun, 0, fTimeout, nMoveStyle, -1);
                    }
                    delete pLoc;
                    return 0;
                }
            }
        }
    }
    delete pLoc;
    if (nCommandId == 0x15) {
        WriteToLogFile(g_pExoDebug->m_pLog, "ActionMoveToLocation failed.\n");
        return 0;
    }
    if (nCommandId == 0x17e)
        WriteToLogFile(g_pExoDebug->m_pLog, "ActionForceMoveToLocation failed.\n");
    return 0;
}
