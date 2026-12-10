// Function: je_game_0048ad00
// Address:  0x0048ad00 (123 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T19:30:11.706Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0048ad00
/*
 * Notes:
 * CScriptCommands::ExecuteGetAreaWindVector (VA 0x0048ad00, 123 B, BioWare_GameLogic.cpp / NWScript command dispatcher) queries a 2D float pair from the active area's environment controller (vtable +0xac), packs it into a 3D CVector3 with z = 0.0f, and pushes the vector onto the NWScript VM stack.
 * 
 * Parameters & Layout:
 * - this (ECX): CScriptCommands* command dispatcher.
 * - nCmd (int, [esp+0x4]), nArgs (int, [esp+0x8]): standard NWScript command signature.
 * - Globals & Structs:
 *   - g_pGameEngine (0x76c924): +0x9c CScriptVM*, +0xa0 CWorldManager*.
 *   - CWorldArea: +0x1c8 CAreaEnvironment* (virtual GetWindVector2D at vtable +0xac).
 *   - CVector3 (12 bytes): float x, y, z passed by value to CScriptVM::PushVector (VA 0x00694a70).
 * - Returns: 0 on success, -99 (0xffffff9d) if PushVector fails.
 * 
 * Algorithm & Side Effects:
 * 1. Loads CScriptVM* into ESI and zero-initializes local CVector3 vResult {0.0f, 0.0f, 0.0f}.
 * 2. Fetches the active area via CWorldManager::GetActiveArea (VA 0x004246d0) and calls its environment interface's vtable +0xac method with (&vResult.x, &vResult.y).
 * 3. Copies the 12-byte CVector3 onto the call stack and invokes CScriptVM::PushVector (VA 0x00694a70).
 * 4. Converts the boolean return branchlessly (`neg/sbb/and 0x63/add -99`) into 0 or -99.
 * 
 * Modding & Codegen Notes:
 * Using inline getters GetScriptVM(), GetWorld(), and CWorldArea::GetEnvironment() reproduces the direct `mov ecx, [eax+0x1c8]` without an intermediate `mov ecx, eax`. Scripts invoking this built-in always observe vResult.z == 0.0f.
 */

struct CVector3 {
    float x;
    float y;
    float z;
};

class CAreaEnvironment {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0c();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1c();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2c();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3c();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4c();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5c();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6c();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7c();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8c();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9c();
    virtual void Va0(); virtual void Va4(); virtual void Va8();
    virtual void GetWindVector2D(float* pOutX, float* pOutY); // +0xac
};

class CWorldArea {
public:
    unsigned char m_pad00[0x1c8];
    CAreaEnvironment* m_pEnvironment; // +0x1c8

    CAreaEnvironment* GetEnvironment() { return m_pEnvironment; }
};

class CScriptVM {
public:
    int PushVector(CVector3 vVal);
};

class CWorldManager {
public:
    CWorldArea* GetActiveArea();
};

class CGameEngine {
public:
    unsigned char m_pad00[0x9c];
    CScriptVM* m_pScriptVM;           // +0x9c
    CWorldManager* m_pWorld;          // +0xa0

    CScriptVM* GetScriptVM() { return m_pScriptVM; }
    CWorldManager* GetWorld() { return m_pWorld; }
};

extern CGameEngine* g_pGameEngine;

class CScriptCommands {
public:
    int ExecuteGetAreaWindVector(int nCmd, int nArgs);
};

int CScriptCommands::ExecuteGetAreaWindVector(int nCmd, int nArgs) {
    CScriptVM* pVM = g_pGameEngine->GetScriptVM();
    CVector3 vResult;
    vResult.x = 0.0f;
    vResult.y = 0.0f;
    vResult.z = 0.0f;
    g_pGameEngine->GetWorld()->GetActiveArea()->GetEnvironment()->GetWindVector2D(&vResult.x, &vResult.y);
    return pVM->PushVector(vResult) ? 0 : -99;
}
