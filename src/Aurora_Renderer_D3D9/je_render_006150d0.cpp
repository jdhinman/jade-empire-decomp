// Function: je_render_006150d0
// Address:  0x006150d0 (150 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T18:35:58.399Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_006150d0
/*
 * Notes:
 * CAurSceneLightManager::RemoveLightFromSectors unregisters a scene object's light node from every render sector tracked by the scene light manager. Using the __thiscall convention with one stack argument pObj (cleaned via ret 0x4), it first invokes the virtual method pObj->GetLightNode() at vtable offset +0x70 to obtain the light node pointer.
 * 
 * It then iterates over all sectors in the CAurSectorArray pointed to by m_pSectors (offset +0x0C, containing CAurRenderSector** m_pData at +0x00 and int m_nCount at +0x04). For each sector, if pLightNode is non-null and the sector's light array m_aLights (at offset +0x30: m_pData at +0x30, m_nCount at +0x34) contains at least one match via CountMatches(pLightNode), the function removes the first matching entry by locating its index (IndexOf, returning -1 if absent), decrementing m_nCount, and shifting all subsequent entries left by one slot.
 * 
 * Under MSVC 7.1 /O2, inlining CountMatches, IndexOf, and Remove directly into the sector loop keeps pLightNode in eax across all three inner loops and emits the exact 62-instruction sequence with zero stack locals.
 */

struct CAurPtrArray {
    void** m_pData;
    int m_nCount;

    int CountMatches(void* pItem) {
        int nMatches = 0;
        for (int i = 0; i < m_nCount; i++) {
            if (m_pData[i] == pItem) {
                nMatches++;
            }
        }
        return nMatches;
    }

    __forceinline int IndexOf(void* pItem) {
        for (int i = 0; i < m_nCount; i++) {
            if (m_pData[i] == pItem) {
                return i;
            }
        }
        return -1;
    }

    __forceinline void Remove(void* pItem) {
        int nIdx = IndexOf(pItem);
        m_nCount--;
        for (int i = nIdx; i < m_nCount; i++) {
            m_pData[i] = m_pData[i + 1];
        }
    }
};

struct CAurRenderSector {
    unsigned char m_pad00[0x30];
    CAurPtrArray m_aLights;
};

struct CAurSectorArray {
    CAurRenderSector** m_pData;
    int m_nCount;
};

class CAurSceneObject {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0c();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1c();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2c();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3c();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4c();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5c();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6c();
    virtual void* GetLightNode();
};

class CAurSceneLightManager {
public:
    unsigned char m_pad00[0xc];
    CAurSectorArray* m_pSectors;

    void RemoveLightFromSectors(CAurSceneObject* pObj);
};

void CAurSceneLightManager::RemoveLightFromSectors(CAurSceneObject* pObj) {
    void* pLightNode = pObj->GetLightNode();
    for (int i = 0; i < m_pSectors->m_nCount; i++) {
        CAurRenderSector* pSector = m_pSectors->m_pData[i];
        if (pLightNode && pSector->m_aLights.CountMatches(pLightNode)) {
            pSector->m_aLights.Remove(pLightNode);
        }
    }
}
