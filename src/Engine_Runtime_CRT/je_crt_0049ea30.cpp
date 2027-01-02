// Function: je_crt_0049ea30
// Address:  0x0049ea30 (178 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:48:03.224Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0049ea30
/*
 * Notes:
 * Script command handler, __stdcall with two unused arguments, ret 0x8. It pops two 4-byte values with the getter at 0x00694970 from the virtual machine at app+0x9c and returns -100 if either pop fails. A three-float vector is cleared and passed with one more float to a cdecl helper. A 0x20-byte object is allocated and constructed with (helper value, first popped value, second popped value, constant address, 0, 0), then added to the container at +0xebb0 of a global object. A failed allocation still adds a null pointer, and the vector is not used afterwards. The listing has no exception frame around the allocation, which throw() on the constructor models. Class names and value meanings are inferred.
 */

typedef unsigned int size_t;
void* __cdecl operator new(size_t nSize);

class Vector {
public:
    float x, y, z;
    Vector() {}
    Vector(float fX, float fY, float fZ) { x = fX; y = fY; z = fZ; }
};

class CVirtualMachine {
public:
    int StackPopFloat(float* pValue);
};

class CScreenFade {
public:
    char m_pad00[0x20];
    CScreenFade(float fStart, float fTarget, float fDuration, const char* sName, int nFlags, int nUser) throw();
};

class CAnimationList {
public:
    void Add(CScreenFade* pFade);
};

class CScene {
public:
    char m_pad0000[0xebb0];
    CAnimationList m_lstAnimations; // +0xebb0
};

class CAppManager {
public:
    char m_pad00[0x9c];
    CVirtualMachine* m_pVirtualMachine; // +0x9c
};

extern CAppManager* g_pAppManager;
extern CScene* g_pScene;
extern const char g_sFadeName[];
extern void __cdecl GetFogState(Vector* pColor, float* pDensity);

int __stdcall sub_0049ea30(int nCommandId, int nParameters) {
    CVirtualMachine* pVM = g_pAppManager->m_pVirtualMachine;
    float fTarget;
    float fDuration;
    if (!pVM->StackPopFloat(&fTarget) || !pVM->StackPopFloat(&fDuration)) {
        return -100;
    }

    Vector vColor(0.0f, 0.0f, 0.0f);
    float fCurrent;
    GetFogState(&vColor, &fCurrent);

    g_pScene->m_lstAnimations.Add(new CScreenFade(fCurrent, fTarget, fDuration, g_sFadeName, 0, 0));
    return 0;
}
