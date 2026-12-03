// Function: je_crt_0051f300
// Address:  0x0051f300 (53 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope /Z7)
// Matched:  2026-11-27T05:01:00.985Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_0051f300
/*
 * Notes:
 * Unpacks five embedded sub-structures from an EngineCompositeRecord container (+0x28C, +0x100, +0x1C4, +0x324, and +0x3E8) and forwards them alongside recordId to virtual slot 30 (vtable +0x78). Note the non-monotonic argument order (+0x28C precedes +0x100..+0x3E8 in the virtual signature) and absence of a null check on record; callers must pass a valid composite allocation.
 */

#include "je_common.h"

struct EngineCompositeRecord {
    uint8_t pad000[0x100];
    uint8_t block100[0xC4];
    uint8_t block1C4[0xC8];
    uint8_t block28C[0x98];
    uint8_t block324[0xC4];
    uint8_t block3E8[0x40];
};

struct EngineCompositeSerializer {
    virtual void vfn0();  virtual void vfn1();  virtual void vfn2();  virtual void vfn3();
    virtual void vfn4();  virtual void vfn5();  virtual void vfn6();  virtual void vfn7();
    virtual void vfn8();  virtual void vfn9();  virtual void vfn10(); virtual void vfn11();
    virtual void vfn12(); virtual void vfn13(); virtual void vfn14(); virtual void vfn15();
    virtual void vfn16(); virtual void vfn17(); virtual void vfn18(); virtual void vfn19();
    virtual void vfn20(); virtual void vfn21(); virtual void vfn22(); virtual void vfn23();
    virtual void vfn24(); virtual void vfn25(); virtual void vfn26(); virtual void vfn27();
    virtual void vfn28(); virtual void vfn29();
    virtual int DispatchSubBlocks(int recordId, void* b28C, void* b100, void* b1C4, void* b324, void* b3E8);

    int sub_0051f300(int recordId, EngineCompositeRecord* record);
};

int EngineCompositeSerializer::sub_0051f300(int recordId, EngineCompositeRecord* record) {
    return DispatchSubBlocks(
        recordId,
        record->block28C,
        record->block100,
        record->block1C4,
        record->block324,
        record->block3E8
    );
}
