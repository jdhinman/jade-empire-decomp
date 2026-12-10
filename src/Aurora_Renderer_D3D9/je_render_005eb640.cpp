// Function: je_render_005eb640
// Address:  0x005eb640 (317 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T05:37:11.462Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005eb640
/*
 * Notes:
 * CSceneManager::FindNearestLight (0x005eb640, 317 bytes) searches both active scene light arrays to find the closest eligible light node to a given scene object.
 * 
 * Parameters:
 * - this (ecx): CSceneManager* containing embedded default CLightNode m_defaultLight at +0x84 and two CLightNodeList arrays m_aLightLists[2] starting at +0x408 (each 12 bytes: CLightNode** m_pElements at +0x00, int32_t m_nLength at +0x04, int32_t m_nAllocated at +0x08).
 * - pObject (CSceneObject*): target scene object whose world position is queried via virtual GetWorldPosition(&vObjPos) (vtable +0xAC).
 * 
 * Algorithm and side effects:
 * 1. Queries pObject->GetWorldPosition(&vObjPos) into a stack SVector3 and initializes pBest = 0, fBestDistSq = -1.0f, bFirst = true.
 * 2. Iterates nList = 0..1 across m_aLightLists and i = 0..m_nLength-1 within each list.
 * 3. Skips any CLightNode* pLight that fails eligibility checks: null m_pData (+0x44), IsDisabled() (vtable +0x214), pLight == &m_defaultLight (+0x84), IsAmbient() (bit 0 of m_pData byte +0x51), or IsIgnoreNearest() (bit 11 of m_pData word +0x50).
 * 4. Computes vDiff = pLight->m_vPosition (+0x78) - vObjPos and fDistSq = vDiff.LengthSq(). If bFirst is true or fDistSq < fBestDistSq, updates fBestDistSq = fDistSq, bFirst = false, pBest = pLight.
 * 5. Returns pBest (or null if no eligible light exists).
 * 
 * Codegen notes: Inline CLightNode::IsAmbient() returning a uint8_t bitfield under if (m_pData) emits mov al, [ecx+0x51]; and al, 1, while (m_nFlags50 >> 11) & 1 emits mov cx, [ecx+0x50]; shr ecx, 0xb; test cl, 1. Computing x*x + (y*y + z*z) matches the exact z^2, y^2, x^2 x87 evaluation order.
 */

typedef int int32_t;
typedef unsigned int uint32_t;
typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3 operator-(const SVector3& rhs) const {
        SVector3 res;
        res.x = x - rhs.x;
        res.y = y - rhs.y;
        res.z = z - rhs.z;
        return res;
    }

    float LengthSq() const {
        return x * x + (y * y + z * z);
    }
};

struct CLightData {
    uint8_t m_pad00[0x50];
    union {
        uint16_t m_nFlags50;
        struct {
            uint8_t m_nByte50;
            uint8_t m_bAmbient : 1;
            uint8_t m_nByte51Rest : 7;
        };
    };
};

class CLightNode {
public:
    uint8_t m_pad04[0x40];
    CLightData* m_pData;
    uint8_t m_pad48[0x30];
    SVector3 m_vPosition;

    uint8_t IsAmbient() const {
        if (m_pData) {
            return m_pData->m_bAmbient;
        }
        return 0;
    }

    uint8_t IsIgnoreNearest() const {
        return (uint8_t)((m_pData->m_nFlags50 >> 11) & 1);
    }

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
    virtual void VFunc1E8();
    virtual void VFunc1EC();
    virtual void VFunc1F0();
    virtual void VFunc1F4();
    virtual void VFunc1F8();
    virtual void VFunc1FC();
    virtual void VFunc200();
    virtual void VFunc204();
    virtual void VFunc208();
    virtual void VFunc20C();
    virtual void VFunc210();
    virtual int32_t IsDisabled();
};

class CSceneObject {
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
    virtual void VFuncA4();
    virtual void VFuncA8();
    virtual void GetWorldPosition(SVector3* pOutPos);
};

struct CLightNodeList {
    CLightNode** m_pElements;
    int32_t m_nLength;
    int32_t m_nAllocated;
};

class CSceneManager {
public:
    uint8_t m_pad00[0x84];
    CLightNode m_defaultLight;
    uint8_t m_pad108[0x300];
    CLightNodeList m_aLightLists[2];

    CLightNode* FindNearestLight(CSceneObject* pObject);
};

CLightNode* CSceneManager::FindNearestLight(CSceneObject* pObject) {
    SVector3 vObjPos;
    CLightNode* pBest = 0;
    float fBestDistSq = -1.0f;
    bool bFirst = true;

    pObject->GetWorldPosition(&vObjPos);

    for (int32_t nList = 0; nList < 2; ++nList) {
        for (int32_t i = 0; i < m_aLightLists[nList].m_nLength; ++i) {
            CLightNode* pLight = m_aLightLists[nList].m_pElements[i];
            if (!pLight->m_pData) {
                continue;
            }
            if (pLight->IsDisabled()) {
                continue;
            }
            if (pLight == &m_defaultLight) {
                continue;
            }
            if (pLight->IsAmbient()) {
                continue;
            }
            if (pLight->IsIgnoreNearest()) {
                continue;
            }

            SVector3 vDiff;
            vDiff = pLight->m_vPosition - vObjPos;
            float fDistSq = vDiff.LengthSq();
            if (bFirst || fDistSq < fBestDistSq) {
                fBestDistSq = fDistSq;
                bFirst = false;
                pBest = pLight;
            }
        }
    }

    return pBest;
}
