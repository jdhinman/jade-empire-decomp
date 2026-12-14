// Function: je_render_0064b430
// Address:  0x0064b430 (128 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-14T17:15:54.843Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0064b430
/*
 * Notes:
 * CNodeListBase::SetLastNodeName(const char* szName) updates the name of the most recently added node in a renderer scene-controller node list, or falls back to a virtual empty-list handler when the list has no entries. CNodeListBase is a polymorphic secondary base class embedded at offset +0x29c inside CSceneController (after a polymorphic primary base CSceneBase of size 0x29c). Its layout includes a notification flag m_bNotifyOwner (+0x04), a registry pointer m_pRegistry (+0x08), a node pointer array m_ppNodes (+0x24), a node count m_nCount (+0x28), and a group identifier m_nGroupId (+0x50). The method computes nIndex = m_nCount - 1; if negative, it dispatches through vtable slot 36 (+0x90) OnEmptyList(szName) and returns 1. Otherwise it fetches m_ppNodes[nIndex], calls SetText(szName, strlen(szName)) using an inlined byte-scan strlen loop, and registers the node via m_pRegistry->RegisterNode(pNode, m_nGroupId, 0). When m_bNotifyOwner is non-zero, it downcasts this via static_cast<CSceneController*>(this) (emitting add esi, -0x29c with no null check because this is non-null in a member function) and calls OnNodeRenamed(nIndex) followed by RefreshNodes(), returning 1.
 */

#include <string.h>

class CNodeString {
public:
    void SetText(const char* szText, int nLen);
};

class CNodeRegistry {
public:
    void RegisterNode(CNodeString* pNode, int nId, int nFlags);
};

class CSceneBase {
public:
    virtual void BaseVFunc();
    unsigned char m_pad04[0x298];
};

class CSceneController;

class CNodeListBase {
public:
    virtual void VFunc00();
    virtual void VFunc01();
    virtual void VFunc02();
    virtual void VFunc03();
    virtual void VFunc04();
    virtual void VFunc05();
    virtual void VFunc06();
    virtual void VFunc07();
    virtual void VFunc08();
    virtual void VFunc09();
    virtual void VFunc10();
    virtual void VFunc11();
    virtual void VFunc12();
    virtual void VFunc13();
    virtual void VFunc14();
    virtual void VFunc15();
    virtual void VFunc16();
    virtual void VFunc17();
    virtual void VFunc18();
    virtual void VFunc19();
    virtual void VFunc20();
    virtual void VFunc21();
    virtual void VFunc22();
    virtual void VFunc23();
    virtual void VFunc24();
    virtual void VFunc25();
    virtual void VFunc26();
    virtual void VFunc27();
    virtual void VFunc28();
    virtual void VFunc29();
    virtual void VFunc30();
    virtual void VFunc31();
    virtual void VFunc32();
    virtual void VFunc33();
    virtual void VFunc34();
    virtual void VFunc35();
    virtual void OnEmptyList(const char* szName);

    unsigned char m_bNotifyOwner;
    unsigned char m_pad05[0x03];
    CNodeRegistry* m_pRegistry;
    unsigned char m_pad0c[0x18];
    CNodeString** m_ppNodes;
    int m_nCount;
    unsigned char m_pad2c[0x24];
    int m_nGroupId;

    int SetLastNodeName(const char* szName);
};

class CSceneController : public CSceneBase, public CNodeListBase {
public:
    void OnNodeRenamed(int nIndex);
    void RefreshNodes();
};

int CNodeListBase::SetLastNodeName(const char* szName) {
    int nIndex = m_nCount - 1;
    if (nIndex < 0) {
        OnEmptyList(szName);
        return 1;
    }
    CNodeString* pNode = m_ppNodes[nIndex];
    pNode->SetText(szName, (int)strlen(szName));
    m_pRegistry->RegisterNode(pNode, m_nGroupId, 0);
    if (m_bNotifyOwner != 0) {
        CSceneController* pOwner = static_cast<CSceneController*>(this);
        pOwner->OnNodeRenamed(nIndex);
        pOwner->RefreshNodes();
    }
    return 1;
}
