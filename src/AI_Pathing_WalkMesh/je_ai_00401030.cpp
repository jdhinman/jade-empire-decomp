// Function: je_ai_00401030
// Address:  0x00401030 (11 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-01T17:12:46.194Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00401030
/*
 * Notes:
 * WalkMeshMetaHolder constructor in AI_Pathing_WalkMesh.cpp stores a process-wide metadata pointer into the object's first dword. ABI is thiscall with this in ECX and no stack arguments; the constructor returns this in EAX, which is why the store uses [eax] rather than [ecx]. The source global is a relocated pointer, not an immediate vtable address (contrast the 7-byte vptr stamp at 0x004010a0). Callers that placement-construct this holder must keep the global initialized first; writing a different pointer here retargets every later walk-mesh metadata lookup that reads offset +0. No bounds check is present.
 */

extern void* g_pWalkMeshMeta;

struct WalkMeshMetaHolder {
    void* m_pMeta;
    WalkMeshMetaHolder();
};

WalkMeshMetaHolder::WalkMeshMetaHolder()
{
    m_pMeta = g_pWalkMeshMeta;
}
