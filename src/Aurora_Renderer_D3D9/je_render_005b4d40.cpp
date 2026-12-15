// Function: je_render_005b4d40
// Address:  0x005b4d40 (129 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-15T11:51:37.724Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005b4d40
/*
 * Notes:
 * Role & Subsystem: CAurPartLight::CAurPartLight (Aurora_Renderer_D3D9.cpp) constructs an Aurora Engine light scene-graph node derived from CAurPart, initializing its base part, light parameters, lighting data block, and flare/affected-object array list.
 * 
 * Parameters & Key Offsets:
 * - this (ecx): CAurPartLight instance derived from CAurPart (base size 0x3C, non-trivial ~CAurPart() destructor).
 * - pParent (void*): parent scene node forwarded to CAurPart::CAurPart(void*).
 * - +0x00: m_nType = 0x20001 (node type flags identifying a light part).
 * - +0x3C/+0x40/+0x44: m_vColor (1.0f, 1.0f, 1.0f).
 * - +0x48: m_fRadius = 0.0f; +0x4C: m_fConeAngle = 180.0f (0x43340000).
 * - +0x50: m_nLightFlags = 0; +0x54: m_nPriority = 0; +0x58: m_fIntensity = 1.0f; +0x5C: m_bDynamic = 0.
 * - +0x60..+0x74: CAurLightData (6 zero-initialized dwords).
 * - +0x78..+0x80: CExoArrayList<void*> m_list (m_nNum at +0x78, m_nArraySize at +0x7C, m_pElements at +0x80).
 * 
 * Compiler Codegen Notes:
 * The authentic Aurora CExoArrayList<T>(int nSize = 0) constructor assigns m_nArraySize = nSize, conditionally allocates new T[nSize] when nSize > 0, and sets m_nNum = 0. Under MSVC 7.1 /EHsc /O2, the potential throw in new T[nSize] triggers C++ EH frame registration (maxState = 1 unwinding ~CAurPart) before constant folding eliminates the allocation and dead EH state stores, while preserving the exact +0x7C, +0x80, +0x78 store sequence.
 */

struct CAurVector3 {
    float x;
    float y;
    float z;
};

struct CAurPart {
    int m_nType;
    unsigned char m_pad04[0x38];

    CAurPart(void* pParent);
    ~CAurPart();
};

struct CAurLightData {
    int m_nField00;
    int m_nField04;
    int m_nField08;
    int m_nField0C;
    int m_nField10;
    int m_nField14;

    CAurLightData() {
        m_nField00 = 0;
        m_nField04 = 0;
        m_nField08 = 0;
        m_nField0C = 0;
        m_nField10 = 0;
        m_nField14 = 0;
    }
};

template <class T>
class CExoArrayList {
public:
    int m_nNum;
    int m_nArraySize;
    T* m_pElements;

    CExoArrayList(int nSize = 0) {
        m_nArraySize = nSize;
        if (nSize > 0) {
            m_pElements = new T[nSize];
        } else {
            m_pElements = 0;
        }
        m_nNum = 0;
    }
};

class CAurPartLight : public CAurPart {
public:
    CAurVector3 m_vColor;        // +0x3c, +0x40, +0x44
    float m_fRadius;             // +0x48
    float m_fConeAngle;          // +0x4c
    int m_nLightFlags;           // +0x50
    int m_nPriority;             // +0x54
    float m_fIntensity;          // +0x58
    unsigned char m_bDynamic;    // +0x5c
    unsigned char m_pad5D[3];
    CAurLightData m_data;        // +0x60..+0x74
    CExoArrayList<void*> m_list; // +0x78..+0x80

    CAurPartLight(void* pParent);
};

CAurPartLight::CAurPartLight(void* pParent)
    : CAurPart(pParent)
{
    m_vColor.x = 1.0f;
    m_vColor.y = 1.0f;
    m_fIntensity = 1.0f;
    m_vColor.z = 1.0f;
    m_fRadius = 0.0f;
    m_nPriority = 0;
    m_nLightFlags = 0;
    m_bDynamic = 0;
    m_nType = 0x20001;
    m_fConeAngle = 180.0f;
}
