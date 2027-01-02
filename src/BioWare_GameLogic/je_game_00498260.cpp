// Function: je_game_00498260
// Address:  0x00498260 (190 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:54:59.377Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00498260
/*
 * Notes:
 * Script command handler, __stdcall with two unused arguments, ret 0x8. It pops two object ids (getter 0x00694ca0), one value with the getter at 0x00694970 that other script handlers use for floats, and one integer (0x006948f0) from the virtual machine at app+0x9c. Any failed pop returns -100. If the unsigned counter at +0x1ec of the client app object (app+0xa0) is not zero, it calls 0x004248e0 to get a sub-object and then 0x00419d40 on it with both ids by value, the float, and the integer reduced to 0 or 1. It returns 0 whether or not that call was made. Names of the sub-object and its method are inferred placeholders.
 */

class CObjectId {
public:
    unsigned long m_nId;
    CObjectId() {}
    CObjectId(const CObjectId& other) { m_nId = other.m_nId; }
};

class CVirtualMachine {
public:
    int StackPopObject(CObjectId* pObjectId);
    int StackPopFloat(float* pValue);
    int StackPopInteger(int* pValue);
};

class CCameraDirector {
public:
    void SetFocus(CObjectId oidSource, CObjectId oidTarget, float fDuration, int bImmediate);
};

class CClientExoApp {
public:
    char m_pad000[0x1ec];
    unsigned int m_nAreaCount; // +0x1ec

    CCameraDirector* GetCameraDirector();
};

class CAppManager {
public:
    char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
    CClientExoApp* m_pClientExoApp;     // +0xa0

    CClientExoApp* GetClientExoApp() { return m_pClientExoApp; }
};

extern CAppManager* g_pAppManager;

int __stdcall sub_00498260(int nCommandId, int nParameters) {
    int nImmediate = 0;
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    CObjectId oidSource;
    CObjectId oidTarget;
    float fDuration;
    if (!pVM->StackPopObject(&oidSource) || !pVM->StackPopObject(&oidTarget) ||
        !pVM->StackPopFloat(&fDuration) || !pVM->StackPopInteger(&nImmediate)) {
        return -100;
    }
    if (g_pAppManager->GetClientExoApp()->m_nAreaCount > 0) {
        g_pAppManager->GetClientExoApp()->GetCameraDirector()->SetFocus(oidSource, oidTarget, fDuration, nImmediate != 0);
    }
    return 0;
}
