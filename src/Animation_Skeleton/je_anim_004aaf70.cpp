// Function: je_anim_004aaf70
// Address:  0x004aaf70 (12 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-08T22:22:55.212Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_anim_004aaf70
/*
 * Notes:
 * Purpose: reconstruct the tiny Animation_Skeleton.cpp setter whose machine-level effect is to copy one 32-bit dword. Inputs: ECX supplies the object pointer under __thiscall; the sole stack argument is a pointer to a readable int-sized value; one dword is loaded from address pSrc. Outputs: no return value; exactly one aligned or unaligned dword inside the receiving object at byte offset +0x8 is replaced by the loaded value; other object fields and source memory are untouched. Invariants: pSrc must point to at least four readable bytes, the destination object must have a writable dword at +0x8, and source and destination may overlap because the source is read before the destination write. Edge cases: no null checks are performed inside this function; null, invalid, or insufficiently readable pSrc faults on the source read, and null this would fault on the destination store. The function is not recursive, has no calls, no locals, no exception frame, no floating-point state, no volatile qualifier inferred, and no synchronization; concurrent access needs external ordering. Callee stack cleanup is ret 0x4. Engine role: this appears to be a small internal skeleton/animation state update helper; exact member and source type names cannot be recovered from this instruction sequence alone, but byte width, object offset, calling convention, argument count, and side effects are established. Callers should use the real owning class layout and ensure the copied 32-bit value has the appropriate project type, such as int, unsigned int, float, pointer, or enum if separate evidence identifies it. Hosted verification matched all four instructions in full TU with fakematch_clean and no diff.
 */

class CAnimationSkeletonFragment
{
public:
    void SetField8(int* pSrc);

private:
    char m_pad[8];
    int  m_field8;
};

void CAnimationSkeletonFragment::SetField8(int* pSrc)
{
    m_field8 = *pSrc;
}
