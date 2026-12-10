// Function: je_render_005e9dd0
// Address:  0x005e9dd0 (107 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T11:09:04.688Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005e9dd0
/*
 * Notes:
 * CAurScene::UpdateSceneObjects resets the per-frame active counter, optionally runs PreUpdateScene, and iterates backward through both scene object update lists while maintaining the global g_pCurrentScene context pointer.
 * 
 * Parameters: float fDeltaTime (elapsed frame time), bool bRunPreUpdate (whether to invoke virtual PreUpdateScene at vtable +0x2C before list traversal).
 * 
 * Key globals and fields: g_pCurrentScene (active CAurScene* pointer set during update and cleared on exit), CAurScene::m_aUpdateLists[2] (+0x408, two 12-byte CAuroraArray<CAurSceneObject*> containers), and m_nActiveCount (+0x4A4). CAurSceneObject exposes OnSceneUpdate(float) at vtable +0x224.
 * 
 * Algorithm: Sets m_nActiveCount = 0, calls PreUpdateScene(fDeltaTime) if bRunPreUpdate is true, sets g_pCurrentScene = this, and for each of the two lists walks i downward from m_nCount to 0. Because OnSceneUpdate may remove elements from the list, each iteration re-checks i < m_nCount before invoking m_pElements[i]->OnSceneUpdate(fDeltaTime). Clears g_pCurrentScene to null on exit.
 * 
 * Compiler codegen details: MSVC 7.1 tracks &m_aUpdateLists[nList].m_nCount in edi with stride 0x0C, accesses m_pElements via [edi-0x4], and counts down the outer 2-iteration loop in ebx.
 */

class CAurSceneObject {
public:
    virtual void V00(); virtual void V04(); virtual void V08(); virtual void V0C();
    virtual void V10(); virtual void V14(); virtual void V18(); virtual void V1C();
    virtual void V20(); virtual void V24(); virtual void V28(); virtual void V2C();
    virtual void V30(); virtual void V34(); virtual void V38(); virtual void V3C();
    virtual void V40(); virtual void V44(); virtual void V48(); virtual void V4C();
    virtual void V50(); virtual void V54(); virtual void V58(); virtual void V5C();
    virtual void V60(); virtual void V64(); virtual void V68(); virtual void V6C();
    virtual void V70(); virtual void V74(); virtual void V78(); virtual void V7C();
    virtual void V80(); virtual void V84(); virtual void V88(); virtual void V8C();
    virtual void V90(); virtual void V94(); virtual void V98(); virtual void V9C();
    virtual void VA0(); virtual void VA4(); virtual void VA8(); virtual void VAC();
    virtual void VB0(); virtual void VB4(); virtual void VB8(); virtual void VBC();
    virtual void VC0(); virtual void VC4(); virtual void VC8(); virtual void VCC();
    virtual void VD0(); virtual void VD4(); virtual void VD8(); virtual void VDC();
    virtual void VE0(); virtual void VE4(); virtual void VE8(); virtual void VEC();
    virtual void VF0(); virtual void VF4(); virtual void VF8(); virtual void VFC();
    virtual void V100(); virtual void V104(); virtual void V108(); virtual void V10C();
    virtual void V110(); virtual void V114(); virtual void V118(); virtual void V11C();
    virtual void V120(); virtual void V124(); virtual void V128(); virtual void V12C();
    virtual void V130(); virtual void V134(); virtual void V138(); virtual void V13C();
    virtual void V140(); virtual void V144(); virtual void V148(); virtual void V14C();
    virtual void V150(); virtual void V154(); virtual void V158(); virtual void V15C();
    virtual void V160(); virtual void V164(); virtual void V168(); virtual void V16C();
    virtual void V170(); virtual void V174(); virtual void V178(); virtual void V17C();
    virtual void V180(); virtual void V184(); virtual void V188(); virtual void V18C();
    virtual void V190(); virtual void V194(); virtual void V198(); virtual void V19C();
    virtual void V1A0(); virtual void V1A4(); virtual void V1A8(); virtual void V1AC();
    virtual void V1B0(); virtual void V1B4(); virtual void V1B8(); virtual void V1BC();
    virtual void V1C0(); virtual void V1C4(); virtual void V1C8(); virtual void V1CC();
    virtual void V1D0(); virtual void V1D4(); virtual void V1D8(); virtual void V1DC();
    virtual void V1E0(); virtual void V1E4(); virtual void V1E8(); virtual void V1EC();
    virtual void V1F0(); virtual void V1F4(); virtual void V1F8(); virtual void V1FC();
    virtual void V200(); virtual void V204(); virtual void V208(); virtual void V20C();
    virtual void V210(); virtual void V214(); virtual void V218(); virtual void V21C();
    virtual void V220();
    virtual void OnSceneUpdate(float fDeltaTime);
};

template <class T>
class CAuroraArray {
public:
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;
};

class CAurScene;
extern CAurScene* g_pCurrentScene;

class CAurScene {
public:
    virtual void S00(); virtual void S04(); virtual void S08(); virtual void S0C();
    virtual void S10(); virtual void S14(); virtual void S18(); virtual void S1C();
    virtual void S20(); virtual void S24(); virtual void S28();
    virtual void PreUpdateScene(float fDeltaTime);

    int m_nPad4[257];
    CAuroraArray<CAurSceneObject*> m_aUpdateLists[2];
    int m_nPad420[33];
    int m_nActiveCount;

    void UpdateSceneObjects(float fDeltaTime, bool bRunPreUpdate);
};

void CAurScene::UpdateSceneObjects(float fDeltaTime, bool bRunPreUpdate) {
    m_nActiveCount = 0;
    if (bRunPreUpdate) {
        PreUpdateScene(fDeltaTime);
    }
    g_pCurrentScene = this;
    for (int nList = 0; nList < 2; ++nList) {
        CAuroraArray<CAurSceneObject*>& arr = m_aUpdateLists[nList];
        int i = arr.m_nCount;
        while (i != 0) {
            --i;
            if (i < arr.m_nCount) {
                arr.m_pElements[i]->OnSceneUpdate(fDeltaTime);
            }
        }
    }
    g_pCurrentScene = 0;
}
