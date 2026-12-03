// Function: je_game_004b77c0
// Address:  0x004b77c0 (82 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-28T13:42:50.411Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_game_004b77c0
/*
 * Notes:
 * Purpose: CGameEntity::sub_004b77c0 retrieves a slot container twice via virtual slot 51 (vtable offset 0xcc) and looks up two sub-objects at slot indices 0xfe (254) and 0xff (255) via CSlotContainer::GetSlotObject (vtable slot 3, offset 0xc). For each non-null sub-object returned, it invokes CSubObject::OnSlotAction (vtable slot 102, offset 0x198).
 * 
 * Vtable & ABI details: Uses standard MSVC 2003 __thiscall (this passed in ECX, 0 stack arguments, void return). The compiler preserves `this` in ESI and the first lookup result in EDI, then overwrites ESI with the second lookup result once `this` is no longer needed. Because the final conditional virtual call `second->OnSlotAction()` takes no stack arguments and returns void, `/O2 /Oy` applies tail-call optimization (`pop esi; jmp DWORD PTR [edx+0x198]`).
 * 
 * Edge cases: Both sub-object pointers are null-checked (`test reg, reg; je`) before dereferencing their vtables, so missing slots 0xfe or 0xff are safely skipped without crashing. Note that GetSlotContainer() is invoked twice rather than cached, preserving any side effects or state transitions across the first GetSlotObject(0xfe) lookup.
 */

#include "je_common.h"

class CSubObject {
public:
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
    virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual void v8() {} virtual void v9() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {} virtual void v27() {}
    virtual void v28() {} virtual void v29() {} virtual void v30() {} virtual void v31() {}
    virtual void v32() {} virtual void v33() {} virtual void v34() {} virtual void v35() {}
    virtual void v36() {} virtual void v37() {} virtual void v38() {} virtual void v39() {}
    virtual void v40() {} virtual void v41() {} virtual void v42() {} virtual void v43() {}
    virtual void v44() {} virtual void v45() {} virtual void v46() {} virtual void v47() {}
    virtual void v48() {} virtual void v49() {} virtual void v50() {} virtual void v51() {}
    virtual void v52() {} virtual void v53() {} virtual void v54() {} virtual void v55() {}
    virtual void v56() {} virtual void v57() {} virtual void v58() {} virtual void v59() {}
    virtual void v60() {} virtual void v61() {} virtual void v62() {} virtual void v63() {}
    virtual void v64() {} virtual void v65() {} virtual void v66() {} virtual void v67() {}
    virtual void v68() {} virtual void v69() {} virtual void v70() {} virtual void v71() {}
    virtual void v72() {} virtual void v73() {} virtual void v74() {} virtual void v75() {}
    virtual void v76() {} virtual void v77() {} virtual void v78() {} virtual void v79() {}
    virtual void v80() {} virtual void v81() {} virtual void v82() {} virtual void v83() {}
    virtual void v84() {} virtual void v85() {} virtual void v86() {} virtual void v87() {}
    virtual void v88() {} virtual void v89() {} virtual void v90() {} virtual void v91() {}
    virtual void v92() {} virtual void v93() {} virtual void v94() {} virtual void v95() {}
    virtual void v96() {} virtual void v97() {} virtual void v98() {} virtual void v99() {}
    virtual void v100() {} virtual void v101() {}
    virtual void OnSlotAction();
};

class CSlotContainer {
public:
    virtual void v0() {}
    virtual void v1() {}
    virtual void v2() {}
    virtual CSubObject* GetSlotObject(uint32_t slotId);
};

class CGameEntity {
public:
    virtual void v0() {} virtual void v1() {} virtual void v2() {} virtual void v3() {}
    virtual void v4() {} virtual void v5() {} virtual void v6() {} virtual void v7() {}
    virtual void v8() {} virtual void v9() {} virtual void v10() {} virtual void v11() {}
    virtual void v12() {} virtual void v13() {} virtual void v14() {} virtual void v15() {}
    virtual void v16() {} virtual void v17() {} virtual void v18() {} virtual void v19() {}
    virtual void v20() {} virtual void v21() {} virtual void v22() {} virtual void v23() {}
    virtual void v24() {} virtual void v25() {} virtual void v26() {} virtual void v27() {}
    virtual void v28() {} virtual void v29() {} virtual void v30() {} virtual void v31() {}
    virtual void v32() {} virtual void v33() {} virtual void v34() {} virtual void v35() {}
    virtual void v36() {} virtual void v37() {} virtual void v38() {} virtual void v39() {}
    virtual void v40() {} virtual void v41() {} virtual void v42() {} virtual void v43() {}
    virtual void v44() {} virtual void v45() {} virtual void v46() {} virtual void v47() {}
    virtual void v48() {} virtual void v49() {} virtual void v50() {}
    virtual CSlotContainer* GetSlotContainer();

    void sub_004b77c0();
};

void CGameEntity::sub_004b77c0()
{
    CSubObject* first = GetSlotContainer()->GetSlotObject(0xfe);
    CSubObject* second = GetSlotContainer()->GetSlotObject(0xff);
    if (first != 0) {
        first->OnSlotAction();
    }
    if (second != 0) {
        second->OnSlotAction();
    }
}
