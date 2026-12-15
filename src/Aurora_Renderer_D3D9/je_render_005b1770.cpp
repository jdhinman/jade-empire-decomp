// Function: je_render_005b1770
// Address:  0x005b1770 (353 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T09:08:41.152Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b1770
/*
 * Notes:
 * CAuroraModel::ApplyMaterialToHierarchy (Aurora_Renderer_D3D9.cpp) applies a named .mab material override across every node in a model's hierarchy using breadth-first traversal.
 * 
 * Parameters and struct layout:
 * - __thiscall with one parameter: const char* sMaterialName (material resource name passed to the global material manager).
 * - CAuroraModel invokes virtual slot +0x1E8 (PrepareForMaterialOverride) before loading and reads its root CAuroraNode* at offset +0x6C.
 * - g_pMaterialManager (global pointer) resolves the .mab material via LoadMaterial (returns CAuroraMaterial* or null on failure).
 * - CAuroraNode stores CExoArrayList<CAuroraNode*> m_aChildren at offset +0x2C (element at +0x2C, num at +0x30, array_size at +0x34) and exposes SetMaterial(CAuroraMaterial*) at virtual slot +0x28.
 * 
 * Algorithm and side effects:
 * 1. Calls virtual slot +0x1E8 on this model, then loads sMaterialName through g_pMaterialManager; returns false immediately if the material cannot be loaded.
 * 2. Constructs a local CExoArrayList<CAuroraNode*> BFS queue pre-allocated to 36 (0x24) entries and appends m_pRootNode.
 * 3. While nodeQueue.num != 0, pops nodeQueue.element[0] via DelIndex(0) (shifting remaining pointers down), appends each child from pNode->m_aChildren, and calls pNode->SetMaterial(pMaterial).
 * 4. Releases the queue buffer in ~CExoArrayList and returns true.
 * 
 * Edge cases and codegen notes:
 * Assumes m_pRootNode is valid when LoadMaterial succeeds; nodes with zero children skip the inner append loop. Under MSVC 7.1 /O2 /EHsc, the local CExoArrayList destructor installs an SEH frame (fs:[0]). Defining CExoArrayList<T>::Allocate in-TU lets the optimizer prove nodeQueue does not escape, keeping element (edi) and num (esi) live in registers across DelIndex and the virtual SetMaterial call, while Add(const T&) spills the child pointer address across Allocate into the dead parameter slot.
 */

#include "je_common.h"

class CAuroraMaterial;
class CAuroraNode;

template <class T>
class CExoArrayList {
public:
    T* element;
    int num;
    int array_size;

    CExoArrayList(int nInitialSize) {
        num = 0;
        array_size = 0;
        element = 0;
        Allocate(nInitialSize);
    }

    ~CExoArrayList() {
        if (element) {
            delete[] element;
        }
    }

    void Allocate(int nSize) {
        int nCopy = num;
        T* pOld = element;
        if (nSize < nCopy) {
            nCopy = nSize;
        }
        if (nSize != 0) {
            element = new T[nSize];
            if (!element) {
                element = pOld;
                return;
            }
            array_size = nSize;
        } else {
            array_size = 0;
            element = 0;
        }
        for (int i = 0; i < nCopy; i++) {
            element[i] = pOld[i];
        }
        if (pOld) {
            delete[] pOld;
        }
    }

    void Add(const T& t) {
        if (num == array_size) {
            Allocate(array_size ? array_size * 2 : 8);
        }
        element[num++] = t;
    }

    void DelIndex(int nIndex) {
        num--;
        for (int i = nIndex; i < num; i++) {
            element[i] = element[i + 1];
        }
    }
};

class CAuroraMaterialManager {
public:
    CAuroraMaterial* LoadMaterial(const char* sMaterialName);
};

extern CAuroraMaterialManager* g_pMaterialManager;

class CAuroraNode {
public:
    virtual void Func00();
    virtual void Func04();
    virtual void Func08();
    virtual void Func0C();
    virtual void Func10();
    virtual void Func14();
    virtual void Func18();
    virtual void Func1C();
    virtual void Func20();
    virtual void Func24();
    virtual void SetMaterial(CAuroraMaterial* pMaterial);

    unsigned char m_pad04[0x28];
    CExoArrayList<CAuroraNode*> m_aChildren;
};

class CAuroraModel {
public:
    virtual void VFunc000();
    virtual void VFunc004();
    virtual void VFunc008();
    virtual void VFunc00C();
    virtual void VFunc010();
    virtual void VFunc014();
    virtual void VFunc018();
    virtual void VFunc01C();
    virtual void VFunc020();
    virtual void VFunc024();
    virtual void VFunc028();
    virtual void VFunc02C();
    virtual void VFunc030();
    virtual void VFunc034();
    virtual void VFunc038();
    virtual void VFunc03C();
    virtual void VFunc040();
    virtual void VFunc044();
    virtual void VFunc048();
    virtual void VFunc04C();
    virtual void VFunc050();
    virtual void VFunc054();
    virtual void VFunc058();
    virtual void VFunc05C();
    virtual void VFunc060();
    virtual void VFunc064();
    virtual void VFunc068();
    virtual void VFunc06C();
    virtual void VFunc070();
    virtual void VFunc074();
    virtual void VFunc078();
    virtual void VFunc07C();
    virtual void VFunc080();
    virtual void VFunc084();
    virtual void VFunc088();
    virtual void VFunc08C();
    virtual void VFunc090();
    virtual void VFunc094();
    virtual void VFunc098();
    virtual void VFunc09C();
    virtual void VFunc0A0();
    virtual void VFunc0A4();
    virtual void VFunc0A8();
    virtual void VFunc0AC();
    virtual void VFunc0B0();
    virtual void VFunc0B4();
    virtual void VFunc0B8();
    virtual void VFunc0BC();
    virtual void VFunc0C0();
    virtual void VFunc0C4();
    virtual void VFunc0C8();
    virtual void VFunc0CC();
    virtual void VFunc0D0();
    virtual void VFunc0D4();
    virtual void VFunc0D8();
    virtual void VFunc0DC();
    virtual void VFunc0E0();
    virtual void VFunc0E4();
    virtual void VFunc0E8();
    virtual void VFunc0EC();
    virtual void VFunc0F0();
    virtual void VFunc0F4();
    virtual void VFunc0F8();
    virtual void VFunc0FC();
    virtual void VFunc100();
    virtual void VFunc104();
    virtual void VFunc108();
    virtual void VFunc10C();
    virtual void VFunc110();
    virtual void VFunc114();
    virtual void VFunc118();
    virtual void VFunc11C();
    virtual void VFunc120();
    virtual void VFunc124();
    virtual void VFunc128();
    virtual void VFunc12C();
    virtual void VFunc130();
    virtual void VFunc134();
    virtual void VFunc138();
    virtual void VFunc13C();
    virtual void VFunc140();
    virtual void VFunc144();
    virtual void VFunc148();
    virtual void VFunc14C();
    virtual void VFunc150();
    virtual void VFunc154();
    virtual void VFunc158();
    virtual void VFunc15C();
    virtual void VFunc160();
    virtual void VFunc164();
    virtual void VFunc168();
    virtual void VFunc16C();
    virtual void VFunc170();
    virtual void VFunc174();
    virtual void VFunc178();
    virtual void VFunc17C();
    virtual void VFunc180();
    virtual void VFunc184();
    virtual void VFunc188();
    virtual void VFunc18C();
    virtual void VFunc190();
    virtual void VFunc194();
    virtual void VFunc198();
    virtual void VFunc19C();
    virtual void VFunc1A0();
    virtual void VFunc1A4();
    virtual void VFunc1A8();
    virtual void VFunc1AC();
    virtual void VFunc1B0();
    virtual void VFunc1B4();
    virtual void VFunc1B8();
    virtual void VFunc1BC();
    virtual void VFunc1C0();
    virtual void VFunc1C4();
    virtual void VFunc1C8();
    virtual void VFunc1CC();
    virtual void VFunc1D0();
    virtual void VFunc1D4();
    virtual void VFunc1D8();
    virtual void VFunc1DC();
    virtual void VFunc1E0();
    virtual void VFunc1E4();
    virtual void PrepareForMaterialOverride();

    unsigned char m_pad04[0x68];
    CAuroraNode* m_pRootNode;

    bool ApplyMaterialToHierarchy(const char* sMaterialName);
};

bool CAuroraModel::ApplyMaterialToHierarchy(const char* sMaterialName) {
    PrepareForMaterialOverride();

    CAuroraMaterial* pMaterial = g_pMaterialManager->LoadMaterial(sMaterialName);
    if (!pMaterial) {
        return false;
    }

    CExoArrayList<CAuroraNode*> nodeQueue(36);
    nodeQueue.Add(m_pRootNode);

    while (nodeQueue.num != 0) {
        CAuroraNode* pNode = nodeQueue.element[0];
        nodeQueue.DelIndex(0);

        for (int i = 0; i < pNode->m_aChildren.num; i++) {
            nodeQueue.Add(pNode->m_aChildren.element[i]);
        }

        pNode->SetMaterial(pMaterial);
    }

    return true;
}
