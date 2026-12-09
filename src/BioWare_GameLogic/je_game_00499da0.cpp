// Function: je_game_00499da0
// Address:  0x00499da0 (205 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T20:21:28.216Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00499da0
/*
 * Notes:
 * Member function CScriptCommands::CmdSetEnvColor(int nCommandId, int nNumParams) in the NWScript/Aurora scripting VM command table (0x00499da0, 205 bytes, __thiscall, 0x24-byte local frame).
 * 
 * Role and Algorithm:
 * Script command handler that pops three parameters from g_pGameApp->m_pScriptVM (offset 0x9C): a 3D color vector vColor via PopVector (0x006949f0), a float transition duration fDuration via PopFloat (0x00694970), and an integer parameter nChannel via PopInt (0x006948f0). If any pop fails, returns script error -100 (0xffffff9c).
 * Otherwise, checks whether g_pGameApp->m_pAreaManager (offset 0xA0) has at least one active area (m_nActiveAreaCount at offset 0x1EC > 0). If so, converts vColor into a 16-byte CColor4 using ConvertVectorToColor(&tmpColor, &vColor, &g_DefaultColorAlpha) (0x005dfbe0, global 0x0075d0e4), obtains the active area's CEnvColorController via GetColorController() (0x004248e0), and calls SetTargetColor(*pColor, fDuration, 0) (0x0041a260). Returns 0 on success.
 * 
 * Compiler Codegen Notes:
 * Declaring CAreaManager* pAreaMgr = g_pGameApp->m_pAreaManager inside the if (g_pGameApp->m_pAreaManager->m_nActiveAreaCount > 0) guard matches the exact ecx-based comparison followed by mov esi, ecx across ConvertVectorToColor, with the 16-byte CColor4 copied onto the stack by value.
 */

struct CVector3 {
    float x;
    float y;
    float z;

    CVector3() : x(0.0f), y(0.0f), z(0.0f) {}
};

struct CColor4 {
    float r;
    float g;
    float b;
    float a;
};

extern CColor4* ConvertVectorToColor(CColor4* pOut, const CVector3* pVec, const void* pDefaultAlpha);
extern int g_DefaultColorAlpha;

class CScriptVM {
public:
    int PopVector(CVector3* pOut);
    int PopFloat(float* pOut);
    int PopInt(int* pOut);
};

class CEnvColorController {
public:
    void SetTargetColor(CColor4 color, float fDuration, int bImmediate);
};

class CAreaManager {
public:
    unsigned char m_pad00[0x1ec];
    unsigned int m_nActiveAreaCount;

    CEnvColorController* GetColorController();
};

struct CGameApp {
    unsigned char m_pad00[0x9c];
    CScriptVM* m_pScriptVM;
    CAreaManager* m_pAreaManager;
};

extern CGameApp* g_pGameApp;

class CScriptCommands {
public:
    int CmdSetEnvColor(int nCommandId, int nNumParams);
};

int CScriptCommands::CmdSetEnvColor(int nCommandId, int nNumParams) {
    CVector3 vColor;
    float fDuration;
    int nChannel;

    CScriptVM* pVM = g_pGameApp->m_pScriptVM;
    if (!pVM->PopVector(&vColor) || !pVM->PopFloat(&fDuration) || !pVM->PopInt(&nChannel)) {
        return -100;
    }

    if (g_pGameApp->m_pAreaManager->m_nActiveAreaCount > 0) {
        CAreaManager* pAreaMgr = g_pGameApp->m_pAreaManager;
        CColor4 tmpColor;
        CColor4* pColor = ConvertVectorToColor(&tmpColor, &vColor, &g_DefaultColorAlpha);
        pAreaMgr->GetColorController()->SetTargetColor(*pColor, fDuration, 0);
    }

    return 0;
}
