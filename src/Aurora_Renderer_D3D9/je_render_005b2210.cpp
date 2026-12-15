// Function: je_render_005b2210
// Address:  0x005b2210 (313 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T08:01:52.192Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b2210
/*
 * Notes:
 * Implements CAurMeshNode::~CAurMeshNode() in Aurora_Renderer_D3D9.cpp, the destructor for an Aurora model mesh node derived from CAurNode.
 * 
 * Class Layout & Key Offsets:
 * - Base class CAurNode occupies +0x0..+0x12f with unsigned int m_nNodeType at +0x0 and a non-trivial ~CAurNode() base destructor.
 * - Derived CExoArrayList<T> members (12 bytes each: T* m_pElements, int m_nCount, int m_nAllocated) reside at +0x130, +0x13c, +0x148, +0x154, +0x160 (CExoArrayList<CExoString>, 12-byte elements), +0x178, +0x184, and +0x194.
 * - A raw heap pointer m_pMeshData sits at +0x190 between the +0x184 and +0x194 array lists.
 * 
 * Algorithm & Side Effects:
 * - If m_nNodeType != 0, invokes CAurNode::DestroyNode() to dispatch type-specific node teardown (switching on Aurora node flags such as 0x11 and 0x821).
 * - Clears m_nNodeType to 0 and unconditionally releases m_pMeshData via operator delete[].
 * - Unwinds all eight CExoArrayList members in reverse declaration order (EH states 8 down to 0). The +0x160 CExoString array invokes __ehvec_dtor with element size 12 and ~CExoString before freeing the array cookie pointer (eax - 4); the seven POD array lists conditionally free m_pElements. Finally invokes ~CAurNode() at EH state -1.
 * 
 * Codegen Notes:
 * - Exact 91/91 instruction match with 0 stack delta under MSVC 7.1 /O2 /EHsc.
 */

class CExoString {
public:
    char* m_sString;
    unsigned int m_nBufferLength;
    int m_nAllocTag;

    ~CExoString();
};

template <class T>
struct CExoArrayList {
    T* m_pElements;
    int m_nCount;
    int m_nAllocated;

    ~CExoArrayList() {
        if (m_pElements != 0) {
            delete[] m_pElements;
        }
    }
};

class CAurNode {
public:
    unsigned int m_nNodeType;
    unsigned char m_pad04[0x12c];

    ~CAurNode();
    void DestroyNode();
};

class CAurMeshNode : public CAurNode {
public:
    CExoArrayList<int> m_aVertexIndices;     // 0x130
    CExoArrayList<int> m_aFaceIndices;       // 0x13c
    CExoArrayList<int> m_aMaterialGroups;    // 0x148
    CExoArrayList<int> m_aTextureCoords;     // 0x154
    CExoArrayList<CExoString> m_aTextureNames; // 0x160
    unsigned char m_pad16c[0x0c];            // 0x16c
    CExoArrayList<int> m_aTangentData;       // 0x178
    CExoArrayList<int> m_aVertexColors;      // 0x184
    void* m_pMeshData;                       // 0x190
    CExoArrayList<int> m_aBoneMappings;      // 0x194

    ~CAurMeshNode();
};

CAurMeshNode::~CAurMeshNode() {
    if (m_nNodeType != 0) {
        DestroyNode();
    }
    m_nNodeType = 0;
    delete[] (unsigned char*)m_pMeshData;
}
