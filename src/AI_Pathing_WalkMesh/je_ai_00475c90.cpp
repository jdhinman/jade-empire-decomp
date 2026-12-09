// Function: je_ai_00475c90
// Address:  0x00475c90 (234 bytes)
// Project:  jade-empire-se (msvc-2003 /O2 /Ob2 /Oi /Oy /GS /EHsc /GR- /Zc:forScope)
// Matched:  2026-12-09T22:38:05.507Z
// Live URL: https://mirage.fyi/p/jade-empire-se/fn/je_ai_00475c90
/*
 * Notes:
 * Sub_475c90 is a planar orientation predicate used by the walkmesh/pathing code. It receives four Vector3 pointers (p1, p2, p3, p4) that in practice carry only meaningful X and Y; Z is ignored when the edges are built. The shared base point is p3: d1 points at p4, d2 at p1, d3 at p2, so d1 = p4 - p3, d2 = p1 - p3, d3 = p2 - p3, each explicitly lifted to 3D with Z = 0. Two cross products are then formed against d1 (d1 x d2 and d1 x d3) through the helper at 0x005c0c00, which returns Vector3 by value and therefore takes a hidden return pointer as its implicit first argument (plain cdecl, caller pops three dwords). The return value is the sign test dot(d1 x d2, d1 x d3) >= 0, i.e. whether p2 and p4 lie on the same side of the line p3-p1; it comes back as EAX = 1/0. Because the helper lives in another translation unit, VC7.1 materialises both results in stack temporaries and copies them instead of using NRVO; the frame is 0x48 bytes, exactly three 12-byte edge vectors plus the two returned temporaries. x87 arithmetic stays on the stack as fld/fsub/fstp pairs, and the final compare uses fcomp against a constant zero plus test ah,1 to drive the branch.
 */

struct Vector3 { float x, y, z; };

Vector3 cross(const Vector3& a, const Vector3& b);

int Orient2D(const Vector3* p1, const Vector3* p2, const Vector3* p3, const Vector3* p4)
{
    Vector3 d1, d2, d3;

    d1.x = p4->x - p3->x;
    d1.y = p4->y - p3->y;
    d1.z = 0.0f;

    d2.x = p1->x - p3->x;
    d2.y = p1->y - p3->y;
    d2.z = 0.0f;

    d3.x = p2->x - p3->x;
    d3.y = p2->y - p3->y;
    d3.z = 0.0f;

    Vector3 c1 = cross(d1, d2);
    Vector3 c2 = cross(d1, d3);

    return c1.x * c2.x + c1.y * c2.y + c1.z * c2.z >= 0.0f;
}
