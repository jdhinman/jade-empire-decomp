// Function: je_anim_00538480
// Address:  0x00538480 (191 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T11:05:10.895Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_00538480
/*
 * Notes:
 * Copies the root node transform of an animation tree onto a model. Thiscall, no stack arguments, returns nothing. It does nothing when the model pointer at this+0x5bfc is null. Otherwise it reads the tree at this+0x174 and the node pointer at tree+0x70. A null node triggers an engine assert (line 0x445) and execution then continues with the null node. A three-dword value is fetched for the node from the tree and passed by value to the model's virtual slot +0xa4, then a four-dword value is fetched and passed to slot +0xa8. Both slots return a struct by value that is ignored, so they need a hidden return pointer. The position and orientation meaning is inferred from the sizes and from the sibling orientation setter at 004ff5b0; class names and the assert file name are guesses. Compiler quirk: the discarded return buffers share stack space with the getter temporaries, which keeps the frame at 0x20 bytes.
 */

#include "je_common.h"

struct CVector3 {
    float x;
    float y;
    float z;
};

struct CQuaternion {
    float w;
    float x;
    float y;
    float z;
};

class CExoDebug {
public:
    void Assert(int32_t nLine, const char* szFile, int32_t nCode);
};

class CExoBase {
public:
    uint8_t m_pad00[0x8];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

class CModelInstance {
public:
    virtual void VFunc00();
    virtual void VFunc04();
    virtual void VFunc08();
    virtual void VFunc0C();
    virtual void VFunc10();
    virtual void VFunc14();
    virtual void VFunc18();
    virtual void VFunc1C();
    virtual void VFunc20();
    virtual void VFunc24();
    virtual void VFunc28();
    virtual void VFunc2C();
    virtual void VFunc30();
    virtual void VFunc34();
    virtual void VFunc38();
    virtual void VFunc3C();
    virtual void VFunc40();
    virtual void VFunc44();
    virtual void VFunc48();
    virtual void VFunc4C();
    virtual void VFunc50();
    virtual void VFunc54();
    virtual void VFunc58();
    virtual void VFunc5C();
    virtual void VFunc60();
    virtual void VFunc64();
    virtual void VFunc68();
    virtual void VFunc6C();
    virtual void VFunc70();
    virtual void VFunc74();
    virtual void VFunc78();
    virtual void VFunc7C();
    virtual void VFunc80();
    virtual void VFunc84();
    virtual void VFunc88();
    virtual void VFunc8C();
    virtual void VFunc90();
    virtual void VFunc94();
    virtual void VFunc98();
    virtual void VFunc9C();
    virtual void VFuncA0();
    virtual CVector3 SetPosition(CVector3 vPosition);
    virtual CQuaternion SetOrientation(CQuaternion qOrientation);
};

class CAnimationNode;

class CAnimationTree {
public:
    CVector3 GetNodePosition(CAnimationNode* pNode);
    CQuaternion GetNodeOrientation(CAnimationNode* pNode);

    uint8_t m_pad00[0x70];
    CAnimationNode* m_pRootNode;
};

class CAnimatedObject {
public:
    void SyncModelTransform();

    uint8_t m_pad00[0x174];
    CAnimationTree* m_pTree;
    uint8_t m_pad178[0x5A84];
    CModelInstance* m_pModel;
};

void CAnimatedObject::SyncModelTransform() {
    if (m_pModel) {
        CAnimationTree* pTree = m_pTree;
        CAnimationNode* pRoot = pTree->m_pRootNode;
        if (!pRoot) {
            g_pExoBase->m_pDebug->Assert(0x445, ".\\animatedobject.cpp", 0);
        }
        m_pModel->SetPosition(pTree->GetNodePosition(pRoot));
        m_pModel->SetOrientation(pTree->GetNodeOrientation(pRoot));
    }
}
