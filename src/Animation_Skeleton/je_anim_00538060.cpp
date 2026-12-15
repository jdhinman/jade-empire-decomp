// Function: je_anim_00538060
// Address:  0x00538060 (337 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:37:48.872Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00538060
/*
 * Notes:
 * CPanelCharModel::LoadRimRooms (.\cpanelcharmodel.cpp, lines 395-403) preloads the three RIM room archives used by the character-selection model preview panel via g_pExoResMan (0x0076ad7c). It takes no parameters, returns void, and is called during CPanelCharModel construction (0x0053ac50).
 * 
 * Behavior and side effects:
 * 1. Calls g_pExoResMan->AddResourceImageFile("HD0:\\Data\\AUI0_01", 0, 0, 1) (0x00657a00); on 0 return, logs via g_pExoBase->m_pExoDebug->Assert(395, ".\\cpanelcharmodel.cpp", "Could Not Load MODELSELECT_RIM_ROOM") through g_pExoBase (0x0076c588, offset +0x08).
 * 2. Loads "HD0:\\Data\\AUI0-a"; on failure, logs line 399 ("Could Not Load MODELSELECT_RIM_ROOM2").
 * 3. Loads "HD0:\\Data\\AUI0_01-a"; on failure, logs line 403 ("Could Not Load MODELSELECT_RIM_ROOM_ALIGNED").
 * 
 * Structs and codegen:
 * CExoString is 12 bytes (char* m_sString at +0x00, unsigned int m_nBufferLength at +0x04, int m_nMemPoolId at +0x08) with a non-trivial destructor, yielding a 24-byte frame with SEH states 0-2 (reusing slot 1 for calls 1-2, slot 2 for call 3). Implicit const char* to const CExoString& conversion makes MSVC 7.1 emit lea/push per call rather than reusing ctor eax.
 */

class CExoString
{
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nMemPoolId;

    CExoString(const char* szSource);
    ~CExoString();
};

class CExoResMan
{
public:
    int AddResourceImageFile(const CExoString& sFileName, int nParam2, int nParam3, int nParam4);
};

class CExoDebug
{
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase
{
public:
    int m_nPad0;
    int m_nPad4;
    CExoDebug* m_pExoDebug;
};

extern CExoResMan* g_pExoResMan;
extern CExoBase* g_pExoBase;

class CPanelCharModel
{
public:
    static void LoadRimRooms();
};

void CPanelCharModel::LoadRimRooms()
{
    if (!g_pExoResMan->AddResourceImageFile("HD0:\\Data\\AUI0_01", 0, 0, 1))
    {
        g_pExoBase->m_pExoDebug->Assert(395, ".\\cpanelcharmodel.cpp", "Could Not Load MODELSELECT_RIM_ROOM");
    }

    if (!g_pExoResMan->AddResourceImageFile("HD0:\\Data\\AUI0-a", 0, 0, 1))
    {
        g_pExoBase->m_pExoDebug->Assert(399, ".\\cpanelcharmodel.cpp", "Could Not Load MODELSELECT_RIM_ROOM2");
    }

    if (!g_pExoResMan->AddResourceImageFile("HD0:\\Data\\AUI0_01-a", 0, 0, 1))
    {
        g_pExoBase->m_pExoDebug->Assert(403, ".\\cpanelcharmodel.cpp", "Could Not Load MODELSELECT_RIM_ROOM_ALIGNED");
    }
}
