// Function: je_render_0063c6a0
// Address:  0x0063c6a0 (295 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T07:39:14.261Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_0063c6a0
/*
 * Notes:
 * Virtual destructor for a multiple-inheritance render mesh container class (CRenderMeshContainer::~CRenderMeshContainer) in Aurora_Renderer_D3D9.cpp (BioWare Aurora D3D9 renderer subsystem).
 * 
 * Signature & Class Layout:
 * - __thiscall destructor (this in ECX, 0 stack args, void return).
 * - Inherits from CRenderModelBase (size 0x260), which itself uses multiple inheritance with a primary vtable at +0x00 and a secondary interface vtable at +0x44; both vtable pointers are restored on destructor entry.
 * - Contains six consecutive 12-byte CExoArrayList members at +0x260, +0x26c, +0x278, +0x284, +0x290 (m_aMeshEntries), and +0x29c.
 * - Each CRenderMeshEntry* in m_aMeshEntries owns a polymorphic CRenderSubData* at +0x22c.
 * 
 * Algorithm & Codegen:
 * 1. Installs SEH frame at EH state 6, restores primary (+0x00) and secondary (+0x44) vtables.
 * 2. Loops i = 0..m_aMeshEntries.m_nNumElements-1, deleting m_aMeshEntries[i]->m_pSubData (+0x22c) and then m_aMeshEntries[i] via virtual scalar deleting destructors (null-checked).
 * 3. Unwinds the six CExoArrayList members in reverse declaration order (EH states 5..0), freeing each non-null m_pElements buffer via operator delete.
 * 4. Drops EH state to -1 and invokes CRenderModelBase::~CRenderModelBase().
 */

template <typename T>
class CExoArrayList {
public:
    T* m_pElements;
    int m_nNumElements;
    int m_nArraySize;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

class CRenderSubData {
public:
    virtual ~CRenderSubData();
};

class CRenderMeshEntry {
public:
    unsigned char m_pad04[0x228];
    CRenderSubData* m_pSubData;

    virtual ~CRenderMeshEntry();
};

class CRenderPrimaryBase {
public:
    unsigned char m_pad04[0x40];
    virtual ~CRenderPrimaryBase();
};

class CRenderSecondaryInterface {
public:
    virtual void OnInterfaceNotify() = 0;
};

class CRenderModelBase : public CRenderPrimaryBase, public CRenderSecondaryInterface {
public:
    unsigned char m_pad48[0x218];
    virtual ~CRenderModelBase();
};

class CRenderMeshContainer : public CRenderModelBase {
public:
    CExoArrayList<void*> m_aList0;
    CExoArrayList<void*> m_aList1;
    CExoArrayList<void*> m_aList2;
    CExoArrayList<void*> m_aList3;
    CExoArrayList<CRenderMeshEntry*> m_aMeshEntries;
    CExoArrayList<void*> m_aList5;

    virtual ~CRenderMeshContainer();
    virtual void OnInterfaceNotify() {}
};

CRenderMeshContainer::~CRenderMeshContainer() {
    for (int i = 0; i < m_aMeshEntries.m_nNumElements; ++i) {
        delete m_aMeshEntries.m_pElements[i]->m_pSubData;
        delete m_aMeshEntries.m_pElements[i];
    }
}
