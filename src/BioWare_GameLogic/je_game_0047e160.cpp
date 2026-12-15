// Function: je_game_0047e160
// Address:  0x0047e160 (491 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:29:16.319Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0047e160
/*
 * Notes:
 * Role & Subsystem: CVirtualMachineCommands::ExecuteCommandAttachObjectToPart (BioWare_GameLogic.cpp / vmachinecommands.cpp) implements the NWScript VM command that attaches one game object's visual scene node to a named part/bone on another game object's visual scene node.
 * 
 * Parameters & Key Offsets:
 * - nCommandId, nParameters (int, int): standard BioWare VM command dispatch signature (unused directly).
 * - g_pAppManager->m_pVirtualMachine at +0x9C (CVirtualMachine*) and m_pServerExoApp at +0xA0 (CServerExoApp*).
 * - CGameObject::GetVisual() at vtable +0xCC, CObjectVisual::GetSceneNode(0xFF) at vtable +0x0C, CSceneNode::FindPart(const char*) at vtable +0x188, and CSceneNode::AttachToPart(CSceneNode*, CScenePart*, int, int) at vtable +0x94.
 * 
 * Algorithm & Side Effects:
 * 1. Pops two OBJECT_ID values (oidSource, oidTarget) and a 12-byte CExoString (sPartName) from the VM stack; if any pop fails, returns -100 (VM stack underflow error).
 * 2. Resolves both objects via g_pAppManager->m_pServerExoApp->GetGameObject(oid) (inline wrapper taking OBJECT_ID by value and forwarding its stack address).
 * 3. If both objects and their visual components are non-null, fetches each root scene node (index 0xFF) and looks up sPartName.CStr() via pTargetNode->FindPart().
 * 4. Triggers an assertion in vmachinecommands.cpp line 0x11D7 ("Not a valid partname!") if FindPart returns NULL.
 * 5. If pSourceNode and pPart are both non-null, calls pSourceNode->AttachToPart(pTargetNode, pPart, 0, 3) and sets bResult = 1.
 * 6. Pushes bResult onto the VM stack via StackPushInteger; returns -99 (VM stack overflow) on failure or 0 on success.
 * 
 * Compiler Codegen Notes:
 * Combining the three StackPop checks with || places the -100 error epilogue at the function tail while keeping SEH state 0 unwinding for sPartName; direct m_pServerExoApp access preserves exact oid/g_pAppManager load ordering and callee-saved register allocation.
 */

typedef unsigned long OBJECT_ID;

class CExoString {
public:
    char* m_sString;
    unsigned long m_nBufferLength;
    int m_nPoolId;

    CExoString();
    ~CExoString();
    const char* CStr() const;
};

struct CExoAssertManager {
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

struct CExoDebug {
    unsigned char m_pad00[0x08];
    CExoAssertManager* m_pAssert;
};

extern CExoDebug* g_pExoDebug;

class CScenePart;

class CSceneNode {
public:
    virtual void Pad000(); virtual void Pad004(); virtual void Pad008(); virtual void Pad00C();
    virtual void Pad010(); virtual void Pad014(); virtual void Pad018(); virtual void Pad01C();
    virtual void Pad020(); virtual void Pad024(); virtual void Pad028(); virtual void Pad02C();
    virtual void Pad030(); virtual void Pad034(); virtual void Pad038(); virtual void Pad03C();
    virtual void Pad040(); virtual void Pad044(); virtual void Pad048(); virtual void Pad04C();
    virtual void Pad050(); virtual void Pad054(); virtual void Pad058(); virtual void Pad05C();
    virtual void Pad060(); virtual void Pad064(); virtual void Pad068(); virtual void Pad06C();
    virtual void Pad070(); virtual void Pad074(); virtual void Pad078(); virtual void Pad07C();
    virtual void Pad080(); virtual void Pad084(); virtual void Pad088(); virtual void Pad08C();
    virtual void Pad090();
    virtual void AttachToPart(CSceneNode* pTarget, CScenePart* pPart, int nFlags, int nMode); // +0x94
    virtual void Pad098(); virtual void Pad09C();
    virtual void Pad0A0(); virtual void Pad0A4(); virtual void Pad0A8(); virtual void Pad0AC();
    virtual void Pad0B0(); virtual void Pad0B4(); virtual void Pad0B8(); virtual void Pad0BC();
    virtual void Pad0C0(); virtual void Pad0C4(); virtual void Pad0C8(); virtual void Pad0CC();
    virtual void Pad0D0(); virtual void Pad0D4(); virtual void Pad0D8(); virtual void Pad0DC();
    virtual void Pad0E0(); virtual void Pad0E4(); virtual void Pad0E8(); virtual void Pad0EC();
    virtual void Pad0F0(); virtual void Pad0F4(); virtual void Pad0F8(); virtual void Pad0FC();
    virtual void Pad100(); virtual void Pad104(); virtual void Pad108(); virtual void Pad10C();
    virtual void Pad110(); virtual void Pad114(); virtual void Pad118(); virtual void Pad11C();
    virtual void Pad120(); virtual void Pad124(); virtual void Pad128(); virtual void Pad12C();
    virtual void Pad130(); virtual void Pad134(); virtual void Pad138(); virtual void Pad13C();
    virtual void Pad140(); virtual void Pad144(); virtual void Pad148(); virtual void Pad14C();
    virtual void Pad150(); virtual void Pad154(); virtual void Pad158(); virtual void Pad15C();
    virtual void Pad160(); virtual void Pad164(); virtual void Pad168(); virtual void Pad16C();
    virtual void Pad170(); virtual void Pad174(); virtual void Pad178(); virtual void Pad17C();
    virtual void Pad180(); virtual void Pad184();
    virtual CScenePart* FindPart(const char* szPartName); // +0x188
};

class CObjectVisual {
public:
    virtual void Pad00();
    virtual void Pad04();
    virtual void Pad08();
    virtual CSceneNode* GetSceneNode(int nIndex); // +0x0c
};

class CGameObject {
public:
    virtual void Pad00(); virtual void Pad04(); virtual void Pad08(); virtual void Pad0C();
    virtual void Pad10(); virtual void Pad14(); virtual void Pad18(); virtual void Pad1C();
    virtual void Pad20(); virtual void Pad24(); virtual void Pad28(); virtual void Pad2C();
    virtual void Pad30(); virtual void Pad34(); virtual void Pad38(); virtual void Pad3C();
    virtual void Pad40(); virtual void Pad44(); virtual void Pad48(); virtual void Pad4C();
    virtual void Pad50(); virtual void Pad54(); virtual void Pad58(); virtual void Pad5C();
    virtual void Pad60(); virtual void Pad64(); virtual void Pad68(); virtual void Pad6C();
    virtual void Pad70(); virtual void Pad74(); virtual void Pad78(); virtual void Pad7C();
    virtual void Pad80(); virtual void Pad84(); virtual void Pad88(); virtual void Pad8C();
    virtual void Pad90(); virtual void Pad94(); virtual void Pad98(); virtual void Pad9C();
    virtual void PadA0(); virtual void PadA4(); virtual void PadA8(); virtual void PadAC();
    virtual void PadB0(); virtual void PadB4(); virtual void PadB8(); virtual void PadBC();
    virtual void PadC0(); virtual void PadC4(); virtual void PadC8();
    virtual CObjectVisual* GetVisual(); // +0xcc
};

class CVirtualMachine {
public:
    int StackPopObject(OBJECT_ID* pObjectId);
    int StackPopString(CExoString* pString);
    int StackPushInteger(int nValue);
};

class CServerExoApp {
public:
    CGameObject* GetGameObjectByPtr(OBJECT_ID* pObjectId);

    CGameObject* GetGameObject(OBJECT_ID oid) {
        return GetGameObjectByPtr(&oid);
    }
};

struct CAppManager {
    unsigned char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine;
    CServerExoApp* m_pServerExoApp;
};

extern CAppManager* g_pAppManager;

class CVirtualMachineCommands {
public:
    int ExecuteCommandAttachObjectToPart(int nCommandId, int nParameters);
};

int CVirtualMachineCommands::ExecuteCommandAttachObjectToPart(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CExoString sPartName;
    OBJECT_ID oidSource;
    OBJECT_ID oidTarget;
    int bResult = 0;

    if (!pVM->StackPopObject(&oidSource) ||
        !pVM->StackPopObject(&oidTarget) ||
        !pVM->StackPopString(&sPartName)) {
        return -100;
    }

    CGameObject* pSourceObj = g_pAppManager->m_pServerExoApp->GetGameObject(oidSource);
    CGameObject* pTargetObj = g_pAppManager->m_pServerExoApp->GetGameObject(oidTarget);

    if (pSourceObj != 0 && pSourceObj->GetVisual() != 0 &&
        pTargetObj != 0 && pTargetObj->GetVisual() != 0) {
        CSceneNode* pSourceNode = pSourceObj->GetVisual()->GetSceneNode(0xff);
        CSceneNode* pTargetNode = pTargetObj->GetVisual()->GetSceneNode(0xff);
        CScenePart* pPart = pTargetNode->FindPart(sPartName.CStr());
        if (pPart == 0) {
            g_pExoDebug->m_pAssert->Assert(0x11d7, ".\\vmachinecommands.cpp", "Not a valid partname!");
        }
        if (pSourceNode != 0 && pPart != 0) {
            pSourceNode->AttachToPart(pTargetNode, pPart, 0, 3);
            bResult = 1;
        }
    }

    if (!pVM->StackPushInteger(bResult)) {
        return -99;
    }
    return 0;
}
