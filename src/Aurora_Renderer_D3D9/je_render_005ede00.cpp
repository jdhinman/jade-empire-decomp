// Function: je_render_005ede00
// Address:  0x005ede00 (207 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:16:30.044Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ede00
/*
 * Notes:
 * CAurSceneManager::CreateSceneObject allocates and initializes a new 0xf4-byte CAurSceneObject instance, assigns its initial world transform, appends it to the manager's scene object list, and returns the new pointer in the Aurora D3D9 renderer.
 * 
 * Parameters & Layout:
 * - __thiscall method taking (void* pModelData, const Vector3& vPosition, const Quaternion& qOrientation), cleaning 0x0c bytes on return.
 * - CAurSceneObject (size 0xf4) has constructor CAurSceneObject(void* pModelData) at 0x005eadd0, Vector3 m_vPosition at +0x90 (12 bytes), and Quaternion m_qOrientation at +0x9c (16 bytes).
 * - CAurSceneManager stores CExoArrayList<CAurSceneObject*> m_aSceneObjects at +0x48c (m_pElements at +0x48c, m_nNum at +0x490, m_nArraySize at +0x494), with reallocation helper Allocate(int32_t nSize) at 0x0059a2d0.
 * 
 * Algorithm & Side Effects:
 * - Allocates 0xf4 bytes via operator new (0x006b27aa) inside an SEH frame (state 0) so memory is freed if the constructor throws, then invokes CAurSceneObject::CAurSceneObject(pModelData).
 * - Copies vPosition (3 dwords) to +0x90 and qOrientation (4 dwords) to +0x9c.
 * - Appends pObject to m_aSceneObjects: if m_nNum == m_nArraySize, grows capacity to m_nArraySize ? m_nArraySize * 2 : 8 via Allocate, stores pObject at m_pElements[m_nNum], and increments m_nNum.
 * - Returns pObject in eax after restoring fs:0x0.
 * 
 * Codegen:
 * - Compiled with MSVC 7.1 /G7 (Pentium 4 tuning), emitting add DWORD PTR [esi+0x4], 0x1 for m_nNum++ and scheduling the SEH state reset to -1 right before the capacity check branch.
 */

#include "je_common.h"

template <class T>
class CExoArrayList {
public:
    T* m_pElements;
    int32_t m_nNum;
    int32_t m_nArraySize;

    void Allocate(int32_t nSize);

    void Add(T element) {
        if (m_nNum == m_nArraySize) {
            Allocate(m_nArraySize ? m_nArraySize * 2 : 8);
        }
        m_pElements[m_nNum] = element;
        m_nNum++;
    }
};

class CAurSceneObject {
public:
    uint8_t m_pad00[0x90];
    Vector3 m_vPosition;
    Quaternion m_qOrientation;
    uint8_t m_padAC[0x48];

    CAurSceneObject(void* pModelData);
};

class CAurSceneManager {
public:
    uint8_t m_pad00[0x48c];
    CExoArrayList<CAurSceneObject*> m_aSceneObjects;

    CAurSceneObject* CreateSceneObject(void* pModelData, const Vector3& vPosition, const Quaternion& qOrientation);
};

CAurSceneObject* CAurSceneManager::CreateSceneObject(void* pModelData, const Vector3& vPosition, const Quaternion& qOrientation) {
    CAurSceneObject* pObject = new CAurSceneObject(pModelData);
    pObject->m_vPosition = vPosition;
    pObject->m_qOrientation = qOrientation;
    m_aSceneObjects.Add(pObject);
    return pObject;
}
