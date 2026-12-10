// Function: je_render_005ac9b0
// Address:  0x005ac9b0 (101 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T08:36:59.937Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005ac9b0
/*
 * Notes:
 * CAurColorNode::CAurColorNode constructs a derived Aurora D3D9 scene graph node taking a parent pointer argument, inlining the base CAurSceneNode constructor before initializing derived color and visibility state. The base constructor installs the base vtable, zeroes the 3D position vector (+0x08..+0x10), initializes the orientation quaternion (+0x14..+0x20) to identity (w=1.0f, x=y=z=0.0f), zeroes dirty/flags/child/auxiliary fields (+0x28..+0x40), assigns m_pParent (+0x04) and m_fScale (+0x24 = 1.0f), and increments the global scene node counter g_nSceneNodeCount. The derived constructor then installs the CAurColorNode vtable, initializes the RGB color floats at +0x44, +0x4c, and +0x48 to 1.0f (0x3f800000), sets m_bVisible (+0x50) to 1, and returns this in eax.
 */

extern int g_nSceneNodeCount;

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
};

struct SQuaternion {
    float w;
    float x;
    float y;
    float z;

    SQuaternion() {
        z = 0.0f;
        y = 0.0f;
        x = 0.0f;
        w = 1.0f;
    }
};

struct SNodeChildList {
    int m_nCount;
    int m_nCapacity;

    SNodeChildList() {
        m_nCapacity = 0;
        m_nCount = 0;
    }
};

struct CAurSceneNode {
    void* m_pParent;
    SVector3 m_vPosition;
    SQuaternion m_qOrientation;
    float m_fScale;
    unsigned char m_bDirty;
    unsigned char m_pad29[3];
    SNodeChildList m_cChildren;
    int m_nField34;
    int m_nField38;
    int m_nField3C;
    int m_nField40;

    virtual ~CAurSceneNode();

    CAurSceneNode(void* pParent) {
        m_pParent = pParent;
        m_bDirty = 0;
        m_nField34 = 0;
        m_nField38 = 0;
        m_nField3C = 0;
        m_nField40 = 0;
        m_fScale = 1.0f;
        ++g_nSceneNodeCount;
    }
};

struct CAurColorNode : public CAurSceneNode {
    float m_fColorR;
    float m_fColorG;
    float m_fColorB;
    unsigned char m_bVisible;
    unsigned char m_pad51[3];

    virtual ~CAurColorNode();
    CAurColorNode(void* pParent);
};

CAurColorNode::CAurColorNode(void* pParent)
    : CAurSceneNode(pParent)
{
    m_fColorR = 1.0f;
    m_fColorB = 1.0f;
    m_fColorG = 1.0f;
    m_bVisible = 1;
}
