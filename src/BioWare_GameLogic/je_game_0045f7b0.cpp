// Function: je_game_0045f7b0
// Address:  0x0045f7b0 (819 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-16T04:56:33.905Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_0045f7b0
/*
 * Notes:
 * Engine subsystem & purpose: CObjectList::FindObjectsInRadius (VA 0x0045f7b0, 819 bytes, Game_Core_Objects.cpp) scans all static and dynamic CGameObject entries in an area/world object list and collects the object IDs of every object within fRadius of vCenter into CObjectList::m_pResultBuffer, returning the count of matching objects. Called by je_game_00460920 for spatial queries (area-of-effect spells, proximity triggers, AI target acquisition).
 * 
 * Calling convention & ABI: __thiscall with CObjectList* this in ECX (saved to EBX and spilled to [esp+0x04]), 5 stack parameters (ret 0x14): const Vector3& vCenter ([esp+0x24] -> EDI), float fRadius ([esp+0x18], squared once into fRadiusSq at [esp+0x1c]), uint32_t** ppOutIds ([esp+0x1c]), int bOnlyAlive ([esp+0x30]), and int b2D ([esp+0x34]). Returns uint32_t count in EAX. Local frame is 0x10 bytes.
 * 
 * Struct layouts & vtable calls: CObjectList holds CGameObject** m_pObjects (+0x00), uint32_t m_nStaticCount (+0x04), uint32_t m_nDynamicCount (+0x08), and uint32_t* m_pResultBuffer (+0x14). CGameObject stores m_nObjectId at +0x08 and exposes virtual methods IsPositionable() at vtable+0x5c, GetPosData() (Android symbol: CGameObject::GetPositional()) at vtable+0x74 returning CPositionalData* (header at +0x00, float x/y/z at +0x04/+0x08/+0x0c), and IsAlive() at vtable+0x94. Inlined CGameObject::GetPosition() checks GetPosData() and fires CExoDebug::Assert (je_res_006531f0) at line 0xe3 of cgameobject.h before calling GetPosData() a second time.
 * 
 * Edge cases & invariants: Returns 0 immediately if ppOutIds is NULL, otherwise writes *ppOutIds = m_pResultBuffer. Skips objects whose m_nObjectId matches g_nObjectIgnoreFlag or that fail IsAlive() when bOnlyAlive != 0. If any remaining object is not positionable (!IsPositionable()), aborts the scan and returns 0.
 * 
 * MSVC .NET 2003 (/O2 /Ob2 /Oi /Oy /GS /EHsc) codegen rationale: Binding the CPositionalData references returned by the 4 (2D) or 6 (3D) inlined GetPosition() calls in X,X,Y,Y(,Z,Z) order preserves the exact virtual-call order and three 3D spill slots ([esp+0x24], [esp+0x2c], [esp+0x18]). In the 2D branch, computing fDistSq = dx*dx followed by fDistSq += dy*dy forces MSVC to schedule X*X before Y*Y while still tail-merging the final fmulp/faddp into the 3D epilogue; in the 3D branch, ((dz*dz + dx*dx) + dy*dy) yields the exact Z-then-X-then-Y x87 evaluation order.
 */

#include "je_common.h"

extern uint32_t g_nObjectIgnoreFlag;

struct CExoDebug {
    void Assert(int nLine, const char* szFile, const char* szMsg);
};

struct CExoBase {
    uint8_t m_pad00[0x08];
    CExoDebug* m_pDebug;
};

extern CExoBase* g_pExoBase;

struct CPositionalData {
    uint32_t m_nHeader;
    float x;
    float y;
    float z;
};

struct CGameObject {
    virtual void VFunc00() = 0;
    virtual void VFunc04() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc0C() = 0;
    virtual void VFunc10() = 0;
    virtual void VFunc14() = 0;
    virtual void VFunc18() = 0;
    virtual void VFunc1C() = 0;
    virtual void VFunc20() = 0;
    virtual void VFunc24() = 0;
    virtual void VFunc28() = 0;
    virtual void VFunc2C() = 0;
    virtual void VFunc30() = 0;
    virtual void VFunc34() = 0;
    virtual void VFunc38() = 0;
    virtual void VFunc3C() = 0;
    virtual void VFunc40() = 0;
    virtual void VFunc44() = 0;
    virtual void VFunc48() = 0;
    virtual void VFunc4C() = 0;
    virtual void VFunc50() = 0;
    virtual void VFunc54() = 0;
    virtual void VFunc58() = 0;
    virtual int IsPositionable() = 0;
    virtual void VFunc60() = 0;
    virtual void VFunc64() = 0;
    virtual void VFunc68() = 0;
    virtual void VFunc6C() = 0;
    virtual void VFunc70() = 0;
    virtual CPositionalData* GetPosData() = 0;
    virtual void VFunc78() = 0;
    virtual void VFunc7C() = 0;
    virtual void VFunc80() = 0;
    virtual void VFunc84() = 0;
    virtual void VFunc88() = 0;
    virtual void VFunc8C() = 0;
    virtual void VFunc90() = 0;
    virtual int IsAlive() = 0;

    uint8_t m_pad04[0x04];
    uint32_t m_nObjectId;

    __forceinline const CPositionalData& GetPosition() {
        if (!GetPosData()) {
            g_pExoBase->m_pDebug->Assert(
                0xe3,
                "c:\\backup\\bioware\\jadepc\\warriors\\cgameobject.h",
                "CGameObject::GetPosition() Object does not have positional data");
        }
        CPositionalData* pRes = GetPosData();
        return *pRes;
    }
};

struct CObjectList {
    CGameObject** m_pObjects;
    uint32_t m_nStaticCount;
    uint32_t m_nDynamicCount;
    uint8_t m_pad0C[0x08];
    uint32_t* m_pResultBuffer;

    uint32_t FindObjectsInRadius(const Vector3& vCenter, float fRadius, uint32_t** ppOutIds, int bOnlyAlive, int b2D);
};

uint32_t CObjectList::FindObjectsInRadius(const Vector3& vCenter, float fRadius, uint32_t** ppOutIds, int bOnlyAlive, int b2D) {
    uint32_t nFound = 0;
    float fRadiusSq = fRadius * fRadius;
    if (!ppOutIds) {
        return 0;
    }
    *ppOutIds = m_pResultBuffer;

    for (uint32_t i = 0; i < m_nStaticCount + m_nDynamicCount; ++i) {
        CGameObject* pObj = m_pObjects[i];
        if (pObj->m_nObjectId & g_nObjectIgnoreFlag) {
            continue;
        }
        if (bOnlyAlive && !pObj->IsAlive()) {
            continue;
        }
        if (!pObj->IsPositionable()) {
            return 0;
        }

        float fDistSq;
        if (b2D) {
            const CPositionalData& posX1 = pObj->GetPosition();
            const CPositionalData& posX2 = pObj->GetPosition();
            const CPositionalData& posY1 = pObj->GetPosition();
            const CPositionalData& posY2 = pObj->GetPosition();
            fDistSq = (vCenter.x - posX1.x) * (vCenter.x - posX2.x);
            fDistSq += (vCenter.y - posY1.y) * (vCenter.y - posY2.y);
        } else {
            const CPositionalData& posX1 = pObj->GetPosition();
            const CPositionalData& posX2 = pObj->GetPosition();
            const CPositionalData& posY1 = pObj->GetPosition();
            const CPositionalData& posY2 = pObj->GetPosition();
            const CPositionalData& posZ1 = pObj->GetPosition();
            const CPositionalData& posZ2 = pObj->GetPosition();
            fDistSq = ((vCenter.z - posZ1.z) * (vCenter.z - posZ2.z) + (vCenter.x - posX1.x) * (vCenter.x - posX2.x)) + (vCenter.y - posY1.y) * (vCenter.y - posY2.y);
        }

        if (fDistSq < fRadiusSq) {
            m_pResultBuffer[nFound] = pObj->m_nObjectId;
            ++nFound;
        }
    }

    return nFound;
}
