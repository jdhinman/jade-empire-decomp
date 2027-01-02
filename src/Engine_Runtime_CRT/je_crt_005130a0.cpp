// Function: je_crt_005130a0
// Address:  0x005130a0 (135 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2027-01-02T09:58:35.202Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_crt_005130a0
/*
 * Notes:
 * Dispatcher with this in ECX and no stack arguments. It does nothing unless the field at +0x5c and the flag at +0x100 are both nonzero. The byte at +0x85 then selects one of five member calls (0x00512d20, 0x00511ca0, 0x00512ce0, 0x00511f20, 0x00511ff0 in listing order) for values 1 to 6, and the flag at +0x100 is cleared afterwards. Any other value leaves the flag set, so the dispatcher can run again later. Five bodies serve six jump table entries. The table contents are not visible in the packet, so the grouping of values 1 and 6 is an assumption to check against the binary before relying on it. Names are inferred placeholders.
 */

class CProjectile {
public:
    char m_pad00[0x5c];
    void* m_pModel;              // +0x5c
    char m_pad60[0x25];
    unsigned char m_nPathType;   // +0x85
    char m_pad86[0x7a];
    int m_bNeedsPath;            // +0x100

    void InitStraightPath();
    void InitArcPath();
    void InitHomingPath();
    void InitSpiralPath();
    void InitBouncePath();
    void InitPath();
};

void CProjectile::InitPath() {
    if (!m_pModel || !m_bNeedsPath) {
        return;
    }

    switch (m_nPathType) {
    case 1:
    case 6:
        InitStraightPath();
        break;
    case 2:
        InitArcPath();
        break;
    case 3:
        InitHomingPath();
        break;
    case 4:
        InitSpiralPath();
        break;
    case 5:
        InitBouncePath();
        break;
    default:
        return;
    }
    m_bNeedsPath = 0;
}
