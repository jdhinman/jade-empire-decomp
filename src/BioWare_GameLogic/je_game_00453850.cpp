// Function: je_game_00453850
// Address:  0x00453850 (315 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:08:26.595Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00453850
/*
 * Notes:
 * CCdFighter::CCdFighter(CServerModel* pModel, int nSkeletonType) constructs a fighter collision-detection object (`cdfighter.cpp`) by initializing its CCdObject base, zeroing its 14-slot bone pointer array, selecting the skeleton bone-name table, and binding bone nodes from the model hierarchy.
 * 
 * Parameters & Key Offsets:
 * - `this` (ECX, `CCdFighter*`): inherits from `CCdObject` (size `0x2c`), which exposes `m_pBoneTable` (`void**` at `+0x14`), `m_nBoneCount` (`int` at `+0x18`), and `m_pBoneNames` (`const char**` at `+0x28`). `CCdFighter` adds `m_aBones[14]` (`0x38` bytes at `+0x2c`).
 * - Stack arguments (`ret 0x8`): `pModel` (`+0x04`, queried via virtual slot `+0xcc` for its root model node) and `nSkeletonType` (`+0x08`, skeleton enum `0..8`).
 * 
 * Algorithm & Edge Cases:
 * - Calls `CCdObject::CCdObject()`, installs `CCdFighter`'s vtable, clears `m_aBones[14]` with `memset` (`rep stosd` of 14 dwords), and points `m_pBoneTable` to `m_aBones`.
 * - Switches on `nSkeletonType` (`0..8`) via a 9-entry dense jump table to configure `m_nBoneCount` (`11, 13, 11, 14, 12, 11, 11, 13, 10`) and the corresponding static bone-name array `m_pBoneNames`.
 * - For unrecognized skeleton IDs (`default`), sets `m_nBoneCount = 0` and triggers `g_pExoBase->m_pExoDebug->Assert(0x113, ".\\cdfighter.cpp", "CCdFighter::CCdFighter(): Unrecognized skeleton ")`.
 * - Finally invokes `BindBoneNodes(pModel->GetRootNode())` and returns `this`.
 * 
 * Codegen Notes:
 * - Non-trivial `~CCdObject()` generates a 1-state SEH unwind frame (`fs:0`) that saves `this` on the stack (`push ecx`) and arms state `0` after base construction.
 */

#include "je_common.h"
#include <string.h>

class CExoDebug {
public:
    void Assert(int nLine, const char* szFile, const char* szMessage);
};

class CExoBase {
public:
    unsigned char m_pad00[0x8];
    CExoDebug* m_pExoDebug;
};

extern CExoBase* g_pExoBase;

class CModelNode;

class CServerModel {
public:
    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25(); virtual void VSlot26(); virtual void VSlot27();
    virtual void VSlot28(); virtual void VSlot29(); virtual void VSlot30(); virtual void VSlot31();
    virtual void VSlot32(); virtual void VSlot33(); virtual void VSlot34(); virtual void VSlot35();
    virtual void VSlot36(); virtual void VSlot37(); virtual void VSlot38(); virtual void VSlot39();
    virtual void VSlot40(); virtual void VSlot41(); virtual void VSlot42(); virtual void VSlot43();
    virtual void VSlot44(); virtual void VSlot45(); virtual void VSlot46(); virtual void VSlot47();
    virtual void VSlot48(); virtual void VSlot49(); virtual void VSlot50();
    virtual CModelNode* GetRootNode();
};

extern const char* g_aFighterSkeleton0Bones[];
extern const char* g_aFighterSkeleton1Bones[];
extern const char* g_aFighterSkeleton2Bones[];
extern const char* g_aFighterSkeleton3Bones[];
extern const char* g_aFighterSkeleton4Bones[];
extern const char* g_aFighterSkeleton5Bones[];
extern const char* g_aFighterSkeleton6Bones[];
extern const char* g_aFighterSkeleton7Bones[];
extern const char* g_aFighterSkeleton8Bones[];

class CCdObject {
public:
    CCdObject();
    virtual ~CCdObject();

    unsigned char m_pad04[0x10];
    void** m_pBoneTable;
    int m_nBoneCount;
    unsigned char m_pad1c[0xc];
    const char** m_pBoneNames;

    void BindBoneNodes(CModelNode* pRootNode);
};

class CCdFighter : public CCdObject {
public:
    void* m_aBones[14];

    CCdFighter(CServerModel* pModel, int nSkeletonType);
    virtual ~CCdFighter();
};

CCdFighter::CCdFighter(CServerModel* pModel, int nSkeletonType)
    : CCdObject()
{
    memset(m_aBones, 0, sizeof(m_aBones));
    m_pBoneTable = m_aBones;

    switch (nSkeletonType) {
        case 0:
            m_nBoneCount = 11;
            m_pBoneNames = g_aFighterSkeleton0Bones;
            break;
        case 1:
            m_nBoneCount = 13;
            m_pBoneNames = g_aFighterSkeleton1Bones;
            break;
        case 2:
            m_nBoneCount = 11;
            m_pBoneNames = g_aFighterSkeleton2Bones;
            break;
        case 3:
            m_nBoneCount = 14;
            m_pBoneNames = g_aFighterSkeleton3Bones;
            break;
        case 4:
            m_nBoneCount = 12;
            m_pBoneNames = g_aFighterSkeleton4Bones;
            break;
        case 5:
            m_nBoneCount = 11;
            m_pBoneNames = g_aFighterSkeleton5Bones;
            break;
        case 6:
            m_nBoneCount = 11;
            m_pBoneNames = g_aFighterSkeleton6Bones;
            break;
        case 7:
            m_nBoneCount = 13;
            m_pBoneNames = g_aFighterSkeleton7Bones;
            break;
        case 8:
            m_nBoneCount = 10;
            m_pBoneNames = g_aFighterSkeleton8Bones;
            break;
        default:
            m_nBoneCount = 0;
            g_pExoBase->m_pExoDebug->Assert(0x113, ".\\cdfighter.cpp", "CCdFighter::CCdFighter(): Unrecognized skeleton ");
            break;
    }

    BindBoneNodes(pModel->GetRootNode());
}
