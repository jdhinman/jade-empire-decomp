// Function: je_render_005bdf90
// Address:  0x005bdf90 (2679 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T12:39:10.880Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005bdf90
/*
 * Notes:
 * ParseNode (0x005bdf90, 2679 bytes) parses an ASCII Aurora MDL node block header and body into a typed CModelNode hierarchy entry, attaches it to its owning CGeometryHeader (model or animation), resolves material references, registers the node name, and builds runtime geometry data.
 * 
 * Node Instantiation & Animation Conversion:
 * The function extracts szType and szName (64-byte stack buffers) via sscanf(szLine, "%s %s", szType, szName) and dispatches via case-insensitive _stricmp comparisons across 15 concrete node classes: camera (0x3c), emitter (0x1e8), light (0xd8), trimesh (0x120), cloth (0x1a8), reference (0xac), aabb (0x148), skin (0x1c0), lightsaber/weapontrail (0x140), gob (0x58), collisionsphere (0x54), collisioncapsule (0x60), collisionlozenge (0x6c), danglybone (0x84), and default dummy CModelNode (0x3c). Mesh-bearing types (trimesh, skin, weapontrail via AsTriMesh; cloth via AsCloth) capture pointers to m_pMaterial (+0xf4) and m_nMaterialId (+0xf8). When pHeader->AsAnimation() is non-null, a CModelNodeAnim (0x60) replaces the allocated node after saving m_nType into m_nOrigNodeType (+0x3c), clearing the material pointers, and destroying the temporary typed node through a 17-branch type-checked delete cascade.
 * 
 * Property Parsing, Materials, & Name Registration:
 * The parser stores pHeader into m_pGeometryHeader (+0x08), publishes g_pCurrentParsingNode and g_szCurrentNodeName (strncpy 64 bytes), and reads lines via ReadNextAsciiLine while stripping leading spaces/tabs until EOF or an "endnode" line, forwarding each line to CModelNode::ParsePropertyLine. After resetting g_nCurrentMaterialIndex to -1, any pending *pMaterialId != -1 is resolved through g_pMaterialManager->GetMaterial, updating *ppMaterial and writing back pMat->m_nResolvedId (+0x120). For model headers (AsModel), a heap copy of szName is appended to CModel::m_aNodeNames (+0xc0) and assigned to m_nNodeNumber (+0x06); for animation headers (AsAnimation), m_pModel->m_aNodeNames is scanned backwards via while (i--) with _stricmp and appended only if absent.
 * 
 * Validation & Compiler Codegen:
 * If m_pParent (+0x0c) is null and pHeader->m_pRootNode (+0x28) differs from the node, the function throws integer 0 (_CxxThrowException). It then assigns m_nNodeIndex (+0x04) from pHeader->m_nNumNodes (+0x2c), increments m_nNumNodes, optionally invokes CModelNode::Build(0, 0) when g_bSkipNodeBuild is zero, clears the parser globals, and returns the node. Under MSVC 7.1 /O2 /GS /EHsc, a boolean sentinel loop (while (!bDone)) prevents loop-header duplication of ReadNextAsciiLine, __forceinline on DestroyModelNode matches the 17-branch tail-merged destructor cascade, and while (i--) with CAuroraNodeNameArray::operator[] reproduces the exact 733-instruction schedule and 16-state EH table.
 */

#include <stdio.h>
#include <string.h>

class CMaterial {
public:
    int m_aPadLead[72];
    int m_nResolvedId; // +0x120
};

class CMaterialManager {
public:
    CMaterial* GetMaterial(int nMaterialId);
};

extern CMaterialManager* g_pMaterialManager;

template <typename T>
class CAuroraNodeNameArray {
public:
    T* m_pElements;
    int m_nNum;
    int m_nAllocated;

    void Allocate(int nNewSize);
    T& operator[](int nIndex) { return m_pElements[nIndex]; }
    void Add(T elem) {
        if (m_nNum == m_nAllocated) {
            Allocate(m_nAllocated ? m_nAllocated * 2 : 8);
        }
        m_pElements[m_nNum] = elem;
        m_nNum++;
    }
};

class CModel;
class CAnimation;

class CGeometryHeader {
public:
    int m_aPadLead[10];
    class CModelNode* m_pRootNode; // +0x28
    int m_nNumNodes;               // +0x2c

    CModel* AsModel();
    CAnimation* AsAnimation();
};

class CModel : public CGeometryHeader {
public:
    int m_aPadModel[36];
    CAuroraNodeNameArray<char*> m_aNodeNames; // +0xc0
};

class CAnimation : public CGeometryHeader {
public:
    int m_aPadAnim[22];
    CModel* m_pModel; // +0x88
};

class CModelNodeAABB;
class CModelNodeCamera;
class CModelNodeEmitter;
class CModelNodeLight;
class CModelNodeWeaponTrail;
class CModelNodeReference;
class CModelNodeSkin;
class CModelNodeTriMesh;
class CModelNodeGob;
class CModelNodeCollision;
class CModelNodeCollisionSphere;
class CModelNodeCollisionCapsule;
class CModelNodeCollisionLozenge;
class CModelNodeCloth;
class CModelNodeDanglyBone;
class CModelNodeAnim;

class CModelNode {
public:
    unsigned int m_nType;               // +0x00
    unsigned short m_nNodeIndex;        // +0x04
    unsigned short m_nNodeNumber;       // +0x06
    CGeometryHeader* m_pGeometryHeader; // +0x08
    CModelNode* m_pParent;              // +0x0c
    int m_aPadBase[11];                 // +0x10..+0x3b (size 0x3c)

    CModelNode(const char* szName);
    ~CModelNode();

    bool IsAABB();
    bool IsCamera();
    bool IsEmitter();
    bool IsLight();
    bool IsWeaponTrail();
    bool IsReference();
    bool IsSkin();
    bool IsTriMesh();
    bool IsGob();
    bool IsCollision();
    bool IsCollisionSphere();
    bool IsCollisionCapsule();
    bool IsCollisionLozenge();
    bool IsCloth();
    bool IsDanglyBone();
    bool IsAnimNode();

    CModelNodeAABB* AsAABB();
    CModelNodeCamera* AsCamera();
    CModelNodeEmitter* AsEmitter();
    CModelNodeLight* AsLight();
    CModelNodeWeaponTrail* AsWeaponTrail();
    CModelNodeReference* AsReference();
    CModelNodeSkin* AsSkin();
    CModelNodeTriMesh* AsTriMesh();
    CModelNodeGob* AsGob();
    CModelNodeCollision* AsCollision();
    CModelNodeCollisionSphere* AsCollisionSphere();
    CModelNodeCollisionCapsule* AsCollisionCapsule();
    CModelNodeCollisionLozenge* AsCollisionLozenge();
    CModelNodeCloth* AsCloth();
    CModelNodeDanglyBone* AsDanglyBone();
    CModelNodeAnim* AsAnimNode();

    void ParsePropertyLine(const char* szLine);
    void Build(int nParamA, int nParamB);
};

class CModelNodeCamera : public CModelNode {
public:
    CModelNodeCamera(const char* szName);
};

class CModelNodeEmitter : public CModelNode {
public:
    int m_aPadEmitter[107]; // 0x3c + 0x1ac = 0x1e8

    CModelNodeEmitter(const char* szName);
    ~CModelNodeEmitter();
};

class CModelNodeLight : public CModelNode {
public:
    int m_aPadLight[39]; // 0x3c + 0x9c = 0xd8

    CModelNodeLight(const char* szName);
    ~CModelNodeLight();
};

class CModelNodeTriMesh : public CModelNode {
public:
    int m_aPadTriMeshLead[46]; // +0x3c..+0xf3
    CMaterial* m_pMaterial;    // +0xf4
    int m_nMaterialId;         // +0xf8
    int m_aPadTriMeshTail[9];  // +0xfc..+0x11f (size 0x120)

    CModelNodeTriMesh(const char* szName);
    ~CModelNodeTriMesh();
};

class CModelNodeCloth : public CModelNode {
public:
    int m_aPadClothLead[46];  // +0x3c..+0xf3
    CMaterial* m_pMaterial;   // +0xf4
    int m_nMaterialId;        // +0xf8
    int m_aPadClothTail[43];  // +0xfc..+0x1a7 (size 0x1a8)

    CModelNodeCloth(const char* szName);
    ~CModelNodeCloth();
};

class CModelNodeReference : public CModelNode {
public:
    int m_aPadReference[28]; // 0x3c + 0x70 = 0xac

    CModelNodeReference(const char* szName);
};

class CModelNodeAABB : public CModelNode {
public:
    int m_aPadAABB[67]; // 0x3c + 0x10c = 0x148

    CModelNodeAABB(const char* szName);
    ~CModelNodeAABB();
};

class CModelNodeSkin : public CModelNode {
public:
    int m_aPadSkin[97]; // 0x3c + 0x184 = 0x1c0

    CModelNodeSkin(const char* szName);
    ~CModelNodeSkin();
};

class CModelNodeWeaponTrail : public CModelNode {
public:
    int m_aPadWeaponTrail[65]; // 0x3c + 0x104 = 0x140

    CModelNodeWeaponTrail(const char* szName);
    ~CModelNodeWeaponTrail();
};

class CModelNodeGob : public CModelNode {
public:
    int m_aPadGob[7]; // 0x3c + 0x1c = 0x58

    CModelNodeGob(const char* szName);
};

class CModelNodeCollision : public CModelNode {
public:
    int m_aPadCollision[6];
};

class CModelNodeCollisionSphere : public CModelNode {
public:
    int m_aPadSphere[6]; // 0x3c + 0x18 = 0x54

    CModelNodeCollisionSphere(const char* szName);
};

class CModelNodeCollisionCapsule : public CModelNode {
public:
    int m_aPadCapsule[9]; // 0x3c + 0x24 = 0x60

    CModelNodeCollisionCapsule(const char* szName);
};

class CModelNodeCollisionLozenge : public CModelNode {
public:
    int m_aPadLozenge[12]; // 0x3c + 0x30 = 0x6c

    CModelNodeCollisionLozenge(const char* szName);
};

class CModelNodeDanglyBone : public CModelNode {
public:
    int m_aPadDangly[18]; // 0x3c + 0x48 = 0x84

    CModelNodeDanglyBone(const char* szName);
    ~CModelNodeDanglyBone();
};

class CModelNodeAnim : public CModelNode {
public:
    unsigned int m_nOrigNodeType; // +0x3c
    int m_aPadAnimTail[8];        // +0x40..+0x5f (size 0x60)

    CModelNodeAnim(const char* szName);
    ~CModelNodeAnim();
};

extern CModelNode* g_pCurrentParsingNode;
extern char g_szCurrentNodeName[64];
extern int g_nCurrentMaterialIndex;
extern unsigned char g_bSkipNodeBuild;

char* ReadNextAsciiLine();

static __forceinline void DestroyModelNode(CModelNode* pNode) {
    if (pNode->IsAABB()) {
        delete pNode->AsAABB();
    } else if (pNode->IsCamera()) {
        delete pNode->AsCamera();
    } else if (pNode->IsEmitter()) {
        delete pNode->AsEmitter();
    } else if (pNode->IsLight()) {
        delete pNode->AsLight();
    } else if (pNode->IsWeaponTrail()) {
        delete pNode->AsWeaponTrail();
    } else if (pNode->IsReference()) {
        delete pNode->AsReference();
    } else if (pNode->IsSkin()) {
        delete pNode->AsSkin();
    } else if (pNode->IsTriMesh()) {
        delete pNode->AsTriMesh();
    } else if (pNode->IsGob()) {
        delete pNode->AsGob();
    } else if (pNode->IsCollision()) {
        delete pNode->AsCollision();
    } else if (pNode->IsCollisionSphere()) {
        delete pNode->AsCollisionSphere();
    } else if (pNode->IsCollisionCapsule()) {
        delete pNode->AsCollisionCapsule();
    } else if (pNode->IsCollisionLozenge()) {
        delete pNode->AsCollisionLozenge();
    } else if (pNode->IsCloth()) {
        delete pNode->AsCloth();
    } else if (pNode->IsDanglyBone()) {
        delete pNode->AsDanglyBone();
    } else if (pNode->IsAnimNode()) {
        delete pNode->AsAnimNode();
    } else {
        delete pNode;
    }
}

CModelNode* ParseNode(const char* szLine, CGeometryHeader* pHeader) {
    char szType[64];
    char szName[64];
    CMaterial** ppMaterial = 0;
    int* pMaterialId = 0;

    sscanf(szLine, "%s %s", szType, szName);

    CModelNode* pNode;
    if (_stricmp(szType, "camera") == 0) {
        pNode = new CModelNodeCamera(szName);
    } else if (_stricmp(szType, "emitter") == 0) {
        pNode = new CModelNodeEmitter(szName);
    } else if (_stricmp(szType, "light") == 0) {
        pNode = new CModelNodeLight(szName);
    } else if (_stricmp(szType, "trimesh") == 0) {
        pNode = new CModelNodeTriMesh(szName);
        ppMaterial = &pNode->AsTriMesh()->m_pMaterial;
        pMaterialId = &pNode->AsTriMesh()->m_nMaterialId;
    } else if (_stricmp(szType, "cloth") == 0) {
        pNode = new CModelNodeCloth(szName);
        ppMaterial = &pNode->AsCloth()->m_pMaterial;
        pMaterialId = &pNode->AsCloth()->m_nMaterialId;
    } else if (_stricmp(szType, "reference") == 0) {
        pNode = new CModelNodeReference(szName);
    } else if (_stricmp(szType, "aabb") == 0) {
        pNode = new CModelNodeAABB(szName);
    } else if (_stricmp(szType, "skin") == 0) {
        pNode = new CModelNodeSkin(szName);
        ppMaterial = &pNode->AsTriMesh()->m_pMaterial;
        pMaterialId = &pNode->AsTriMesh()->m_nMaterialId;
    } else if (_stricmp(szType, "lightsaber") == 0 || _stricmp(szType, "weapontrail") == 0) {
        pNode = new CModelNodeWeaponTrail(szName);
        ppMaterial = &pNode->AsTriMesh()->m_pMaterial;
        pMaterialId = &pNode->AsTriMesh()->m_nMaterialId;
    } else if (_stricmp(szType, "gob") == 0) {
        pNode = new CModelNodeGob(szName);
    } else if (_stricmp(szType, "collisionsphere") == 0) {
        pNode = new CModelNodeCollisionSphere(szName);
    } else if (_stricmp(szType, "collisioncapsule") == 0) {
        pNode = new CModelNodeCollisionCapsule(szName);
    } else if (_stricmp(szType, "collisionlozenge") == 0) {
        pNode = new CModelNodeCollisionLozenge(szName);
    } else if (_stricmp(szType, "danglybone") == 0) {
        pNode = new CModelNodeDanglyBone(szName);
    } else {
        pNode = new CModelNode(szName);
    }

    if (pHeader->AsAnimation()) {
        CModelNodeAnim* pAnimNode = new CModelNodeAnim(szName);
        pAnimNode->m_nOrigNodeType = pNode->m_nType;
        CModelNode* pOldNode = pNode;
        pNode = pAnimNode;
        ppMaterial = 0;
        pMaterialId = 0;
        DestroyModelNode(pOldNode);
    }

    pNode->m_pGeometryHeader = pHeader;
    g_pCurrentParsingNode = pNode;
    strncpy(g_szCurrentNodeName, szName, 64);

    bool bDone = false;
    while (!bDone) {
        char* pLine = ReadNextAsciiLine();
        if (!pLine) {
            break;
        }
        while (*pLine == ' ' || *pLine == '\t') {
            pLine++;
        }
        if (_strnicmp(pLine, "endnode", 7) == 0) {
            bDone = true;
        } else {
            pNode->ParsePropertyLine(pLine);
        }
    }

    g_nCurrentMaterialIndex = -1;
    if (pMaterialId && *pMaterialId != -1) {
        CMaterial* pMat = g_pMaterialManager->GetMaterial(*pMaterialId);
        *ppMaterial = pMat;
        if (pMat) {
            *pMaterialId = pMat->m_nResolvedId;
        }
    }

    if (pNode->m_pGeometryHeader->AsModel()) {
        char* szCopy = new char[strlen(szName) + 1];
        strcpy(szCopy, szName);
        pNode->m_pGeometryHeader->AsModel()->m_aNodeNames.Add(szCopy);
        pNode->m_nNodeNumber = (unsigned short)(pNode->m_pGeometryHeader->AsModel()->m_aNodeNames.m_nNum - 1);
    } else {
        int i = pNode->m_pGeometryHeader->AsAnimation()->m_pModel->m_aNodeNames.m_nNum;
        while (i--) {
            if (_stricmp(pNode->m_pGeometryHeader->AsAnimation()->m_pModel->m_aNodeNames[i], szName) == 0) {
                pNode->m_nNodeNumber = (unsigned short)i;
                break;
            }
        }
        if (i == -1) {
            char* szCopy = new char[strlen(szName) + 1];
            strcpy(szCopy, szName);
            pNode->m_pGeometryHeader->AsAnimation()->m_pModel->m_aNodeNames.Add(szCopy);
            pNode->m_nNodeNumber = (unsigned short)(pNode->m_pGeometryHeader->AsAnimation()->m_pModel->m_aNodeNames.m_nNum - 1);
        }
    }

    if (pNode->m_pParent == 0 && pHeader->m_pRootNode != pNode) {
        throw 0;
    }

    pNode->m_nNodeIndex = (unsigned short)pHeader->m_nNumNodes;
    pHeader->m_nNumNodes++;

    if (!g_bSkipNodeBuild) {
        pNode->Build(0, 0);
    }

    g_pCurrentParsingNode = 0;
    g_szCurrentNodeName[0] = 0;
    return pNode;
}
