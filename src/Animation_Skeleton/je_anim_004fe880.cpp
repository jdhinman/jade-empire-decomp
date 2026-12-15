// Function: je_anim_004fe880
// Address:  0x004fe880 (72 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T02:06:19.721Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004fe880
/*
 * Notes:
 * CSkeletalModelInstance::Cleanup (Animation_Skeleton.cpp, VA 0x004fe880, 72 bytes) detaches and destroys the instance's Aurora scene model object and frees its associated bone data array.
 * 
 * Parameters and key struct fields (this in ECX):
 * - +0x00 (CAurObject* m_pModel): polymorphic Aurora render object with a virtual deleting destructor at vtable slot 0.
 * - +0x04 (uint32_t* m_pBoneData): heap-allocated buffer for per-bone animation/skeleton data.
 * - +0x08 (uint32_t m_nBoneCount): element count for m_pBoneData, reset to 0 on cleanup.
 * - +0x1c (CAurScene* m_pScene): owning Aurora scene handle from which m_pModel is detached.
 * 
 * Algorithm and side effects:
 * If both m_pScene and m_pModel are non-null, calls AurSceneRemoveObject(m_pScene, m_pModel) (cdecl at 0x006174a0), then invokes the virtual deleting destructor on m_pModel (push 1; call [vtable+0]) and clears m_pModel to NULL. Unconditionally passes m_pBoneData to operator delete (0x006b2306), clears m_pBoneData to NULL, and zeroes m_nBoneCount.
 * 
 * Edge cases and codegen notes:
 * If m_pScene is NULL, m_pModel is not removed or deleted (leaving only m_pBoneData freed), whereas operator delete safely handles a NULL m_pBoneData. Under MSVC 7.1 /O2, reloading m_pModel after AurSceneRemoveObject and checking for non-null before the scalar deleting destructor call matches the exact compiler-emitted delete sequence.
 */

#include "je_common.h"

class CAurScene;

class CAurObject {
public:
    virtual ~CAurObject();
};

extern "C" void AurSceneRemoveObject(CAurScene* pScene, CAurObject* pObject);

class CSkeletalModelInstance {
public:
    CAurObject* m_pModel;
    uint32_t* m_pBoneData;
    uint32_t m_nBoneCount;
    unsigned char m_pad000c[0x10];
    CAurScene* m_pScene;

    void Cleanup();
};

void CSkeletalModelInstance::Cleanup() {
    if (m_pScene != 0 && m_pModel != 0) {
        AurSceneRemoveObject(m_pScene, m_pModel);
        if (m_pModel != 0) {
            delete m_pModel;
        }
        m_pModel = 0;
    }
    delete m_pBoneData;
    m_pBoneData = 0;
    m_nBoneCount = 0;
}
