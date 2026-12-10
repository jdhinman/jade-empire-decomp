// Function: je_render_005a31b0
// Address:  0x005a31b0 (103 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-10T09:53:19.258Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_render_005a31b0
/*
 * Notes:
 * CAurTransformNode::SyncLocalTransform reads the current local translation and orientation from the node into stack temporaries and immediately reapplies them through ApplyLocalTransform. Parameters: implicit this pointer in ecx (CAurTransformNode*) and an unused 32-bit integer parameter nUnusedParam (cleaned via ret 4). The function allocates a 28-byte (0x1c) stack frame holding a 12-byte SVector3 vPosition zero-initialized to (0, 0, 0) and a 16-byte SQuaternion qOrientation initialized to (1, 0, 0, 0) with stores ordered w, z, y, x. It invokes ReadLocalTransform(&vPosition, &qOrientation) to populate both structures from internal node state, then forwards their addresses to ApplyLocalTransform(&vPosition, &qOrientation) to refresh cached transform matrices or downstream dependents. No branching or heap allocation occurs.
 */

struct SVector3 {
    float x;
    float y;
    float z;

    SVector3() { x = 0.0f; y = 0.0f; z = 0.0f; }
};

struct SQuaternion {
    float x;
    float y;
    float z;
    float w;

    SQuaternion() { w = 0.0f; z = 0.0f; y = 0.0f; x = 1.0f; }
};

struct CAurTransformNode {
    void ReadLocalTransform(SVector3* pOutPos, SQuaternion* pOutRot);
    void ApplyLocalTransform(const SVector3* pPos, const SQuaternion* pRot);
    void SyncLocalTransform(int nUnusedParam);
};

void CAurTransformNode::SyncLocalTransform(int nUnusedParam) {
    SVector3 vPosition;
    SQuaternion qOrientation;
    ReadLocalTransform(&vPosition, &qOrientation);
    ApplyLocalTransform(&vPosition, &qOrientation);
}
