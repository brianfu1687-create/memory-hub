#pragma once
#include "dual.h"

static bool dual_selftest(void)
{
    const uint8_t empty[]={0};
    const uint8_t ab[]={2,1,0,4,8,4,1,2,3,4, 2,0,0x44,0,7,4,5,6,7,8,9,10};
    const uint8_t ba[]={2,1,0,0x44,0,7,4,5,6,7,8,9,10, 2,0,4,8,4,1,2,3,4};
    const uint8_t ats[]={2,1,0,4,0x20,4,1,2,3,4,2,0x80, 2,0,4,8,4,7,6,5,4};
    const uint8_t dup[]={2,1,0,4,8,4,1,2,3,4, 2,0,4,8,4,1,2,3,4};
    scan_t x,y,z;
    if (!parse_type_a(empty,sizeof empty,&z) || z.count ||
        !parse_type_a(ab,sizeof ab,&x) || !parse_type_a(ba,sizeof ba,&y) ||
        !same_scan(&x,&y) || x.tags[1].len!=7 || x.tags[1].tg!=2 ||
        !parse_type_a(ats,sizeof ats,&z) || z.tags[1].uid[0]!=7 ||
        parse_type_a(dup,sizeof dup,&z)) return false;
    for (size_t n=0;n<sizeof ab;n++) if (parse_type_a(ab,n,&z)) return false;
    filter_t f={0};
    scan_t a={.count=1,.tags={x.tags[0]}},b={.count=1,.tags={x.tags[1]}};
    return update_pair(&f,&a)==NONE && update_pair(&f,&b)==NONE &&
           update_pair(&f,&x)==NONE && update_pair(&f,&y)==ENTER &&
           update_pair(&f,NULL)==HOLD && update_pair(&f,&x)==RESUME &&
           update_pair(&f,&b)==HOLD && update_pair(&f,&a)==NONE &&
           update_pair(&f,&b)==EXIT && !f.active;
}
