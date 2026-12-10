// Function: je_game_00468250
// Address:  0x00468250 (771 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T00:28:41.234Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_00468250
/*
 * Notes:
 * Function: CAuroraArea::CAuroraArea() (BioWare Aurora area/environment scene descriptor constructor).
 * 
 * Role & Subsystem:
 * Default-constructs a CAuroraArea instance representing an area's spatial bounds, atmosphere/fog parameters, wind vector, ambient/sun colors, skybox/environment CResRefs, clip volumes, and auxiliary area sub-data.
 * 
 * Parameters & Key Struct Offsets:
 * - this (CAuroraArea*, __thiscall, returns this in EAX):
 *   +0x00 vtable pointer
 *   +0x04 Vector m_vPos; +0x10 Quaternion m_qOrient (identity w=1, x=y=z=0)
 *   +0x20 CResRef m_resArea; +0x30 int m_nField30; +0x34 CAreaSubData* m_pSubData (0xa0-byte heap allocation)
 *   +0x44 int m_nField44; +0x48 Vector m_vBoundsMin (+1e6f); +0x54 Vector m_vBoundsMax (-1e6f)
 *   +0x60 float m_fFogNear (100.0f); +0x64 float m_fFogFar (500.0f); +0x68 Vector m_vFogColor (255, 255, 255)
 *   +0x78 Vector m_vWindDir (1, 0, 0); +0x84 float m_fWindPower (2.0f); +0x88 Vector m_vAmbientColor (0.92f, 0.85f, 0.85f)
 *   +0x94..+0xa0 int flags; +0xa4 CResRef m_resSkyBox; +0xb4 CResRef m_resEnvMap
 *   +0xc4 Vector m_vSunDir; +0xd0 Vector m_vSunColor; +0xdc float m_fScale (1.0f)
 *   +0xe0..+0x130 int m_aRenderFlags[21] (all zeroed)
 *   +0x140 Vector m_vClipMax (-1e6f); +0x14c Vector m_vClipMin (+1e6f)
 *   +0x160/+0x164 float (2.0f); +0x168 int (0); +0x16c/+0x17c/+0x18c/+0x1a0 CResRef resource slots
 *   +0x19c CAreaLighting* m_pLighting (checked and deleted if non-null, then cleared to 0); +0x1b0 int (0)
 * 
 * Algorithm & Side Effects:
 * 1. Installs the CAuroraArea vtable and default-initializes embedded Vector, Quaternion, and CResRef members in layout order.
 * 2. Allocates m_pSubData (new CAreaSubData, 0xa0 bytes) protected by EH state 0 so operator delete runs if its constructor throws.
 * 3. Initializes fog color (255,255,255), fog near/far (100/500), clip volume sentinel bounds (-1e6f/+1e6f), wind direction/power, scale, 21 render flags, optional lighting cleanup, ambient color (0.92, 0.85, 0.85), and AABB sentinel bounds (+1e6f/-1e6f) via Vector::Set.
 * 
 * Compiler Codegen Details:
 * - 0x10-byte local stack frame (plus C++ EH record, total add esp, 0x1c) holding the 12-byte temporary Vector for clip-volume construction and the 4-byte new-allocation pointer.
 * - Single EH state 0 covers CAreaSubData::CAreaSubData(); individual zero-assignments reuse EDI=0 throughout, and Vector::Set on m_vBoundsMin/m_vBoundsMax reproduces the exact epilogue store schedule.
 */

struct Vector {
    float x;
    float y;
    float z;

    Vector() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }

    void Set(float fx, float fy, float fz) { x = fx; y = fy; z = fz; }
    Vector(float fx, float fy, float fz) {
        x = fx;
        y = fy;
        z = fz;
    }
};

struct Quaternion {
    float w;
    float x;
    float y;
    float z;

    Quaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct CResRef {
    char m_resRef[16];

    CResRef();
};

struct CAreaSubData {
    unsigned char m_data[0xa0];

    CAreaSubData();
};

struct CAreaLighting {
    ~CAreaLighting();
};

struct CAuroraArea {
    virtual void VFunc00();

    Vector m_vPos;                  // +0x04
    Quaternion m_qOrient;           // +0x10
    CResRef m_resArea;              // +0x20
    int m_nField30;                 // +0x30
    CAreaSubData* m_pSubData;       // +0x34
    unsigned char m_pad38[0x0c];    // +0x38..+0x43
    int m_nField44;                 // +0x44
    Vector m_vBoundsMin;            // +0x48
    Vector m_vBoundsMax;            // +0x54
    float m_fFogNear;               // +0x60
    float m_fFogFar;                // +0x64
    Vector m_vFogColor;             // +0x68
    unsigned char m_pad74[0x04];    // +0x74
    Vector m_vWindDir;              // +0x78
    float m_fWindPower;             // +0x84
    Vector m_vAmbientColor;         // +0x88
    int m_nField94;                 // +0x94
    int m_nField98;                 // +0x98
    int m_nField9C;                 // +0x9c
    int m_nFieldA0;                 // +0xa0
    CResRef m_resSkyBox;            // +0xa4
    CResRef m_resEnvMap;            // +0xb4
    Vector m_vSunDir;               // +0xc4
    Vector m_vSunColor;             // +0xd0
    float m_fScale;                 // +0xdc
    int m_aRenderFlags[21];         // +0xe0..+0x133
    unsigned char m_pad134[0x0c];   // +0x134..+0x13f
    Vector m_vClipMax;              // +0x140
    Vector m_vClipMin;              // +0x14c
    unsigned char m_pad158[0x08];   // +0x158..+0x15f
    float m_fField160;              // +0x160
    float m_fField164;              // +0x164
    int m_nField168;                // +0x168
    CResRef m_resField16C;          // +0x16c
    CResRef m_resField17C;          // +0x17c
    CResRef m_resField18C;          // +0x18c
    CAreaLighting* m_pLighting;     // +0x19c
    CResRef m_resField1A0;          // +0x1a0
    int m_nField1B0;                // +0x1b0

    CAuroraArea();
};

CAuroraArea::CAuroraArea() {
    m_nField30 = 0;
    m_pLighting = 0;
    m_pSubData = new CAreaSubData();

    m_vFogColor.x = 255.0f;
    m_vFogColor.y = 255.0f;
    m_vFogColor.z = 255.0f;

    m_vClipMax = Vector(-1000000.0f, -1000000.0f, -1000000.0f);
    m_vWindDir.x = 1.0f;
    m_fScale = 1.0f;

    m_fFogNear = 100.0f;
    m_fFogFar = 500.0f;

    m_vWindDir.y = 0.0f;
    m_vWindDir.z = 0.0f;

    m_nField94 = 0;
    m_nField98 = 0;
    m_nFieldA0 = 0;
    m_nField9C = 0;

    m_aRenderFlags[0] = 0;
    m_aRenderFlags[1] = 0;
    m_aRenderFlags[2] = 0;
    m_aRenderFlags[3] = 0;
    m_aRenderFlags[4] = 0;
    m_aRenderFlags[5] = 0;
    m_aRenderFlags[6] = 0;
    m_aRenderFlags[7] = 0;
    m_aRenderFlags[8] = 0;
    m_aRenderFlags[9] = 0;
    m_aRenderFlags[10] = 0;
    m_aRenderFlags[11] = 0;
    m_aRenderFlags[12] = 0;
    m_aRenderFlags[13] = 0;
    m_aRenderFlags[14] = 0;
    m_aRenderFlags[15] = 0;
    m_aRenderFlags[16] = 0;
    m_aRenderFlags[17] = 0;
    m_aRenderFlags[18] = 0;
    m_aRenderFlags[19] = 0;
    m_aRenderFlags[20] = 0;

    m_vClipMin = Vector(1000000.0f, 1000000.0f, 1000000.0f);

    if (m_pLighting) {
        delete m_pLighting;
    }
    m_fField160 = 2.0f;
    m_fField164 = 2.0f;
    m_fWindPower = 2.0f;
    m_pLighting = 0;
    m_nField168 = 0;
    m_nField1B0 = 0;
    m_nField44 = 0;
    m_vAmbientColor.x = 0.92f;
    m_vAmbientColor.z = 0.85f;
    m_vAmbientColor.y = 0.85f;
    m_vBoundsMin.Set(1000000.0f, 1000000.0f, 1000000.0f);
    m_vBoundsMax.Set(-1000000.0f, -1000000.0f, -1000000.0f);
}
