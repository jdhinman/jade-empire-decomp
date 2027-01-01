// Function: je_ai_00425970
// Address:  0x00425970 (44 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:51.987Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00425970
/*
 * Notes:
 * Walk-mesh facade method that forwards an integer selector and a 3-float vector to the path-follower object stored at +0x310. The vector is passed by value, so the wrapper rebuilds a contiguous 12-byte copy on the stack before the thiscall. The callee is the animation dispatch wrapper at 0x004536a0, which looks up a node by id and feeds the vector into the skeleton interface. There is no null check on the +0x310 pointer; construction must install the follower first. Changing the vector layout or passing it by pointer changes the outgoing argument block and breaks every caller that currently pushes four dwords (id, x, y, z).
 */

struct Vector3 {
    float x, y, z;
};

struct PathFollower {
    void Run(int a0, Vector3 v);
};

struct WalkMeshFacade {
    unsigned char raw[0x310];
    PathFollower* sub;
    void ForwardVec(int a0, Vector3 v);
};

void WalkMeshFacade::ForwardVec(int a0, Vector3 v)
{
    sub->Run(a0, v);
}
