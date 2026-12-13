#pragma once
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

typedef struct { uint8_t tg, len, uid[10]; } tag_t;
typedef struct { uint8_t count; tag_t tags[2]; } scan_t;

static bool same_uid(const tag_t *a, const tag_t *b)
{
    return a->len == b->len && !memcmp(a->uid,b->uid,a->len);
}

// UM0701-02 7.3.5, BrTy=00. Buffer starts at NbTg, without TFI or DCS.
static bool parse_type_a(const uint8_t *p, size_t n, scan_t *out)
{
    if (!n || p[0] > 2) return false;
    scan_t s = {.count = *p++};
    n--;
    for (unsigned i=0; i<s.count; i++) {
        if (n < 5) return false;
        tag_t *t=&s.tags[i];
        t->tg=p[0];
        uint8_t sak=p[3];
        t->len=p[4];
        if (t->tg < 1 || t->tg > 2 ||
            (t->len != 4 && t->len != 7 && t->len != 10) ||
            n < 5u+t->len) return false;
        memcpy(t->uid,p+5,t->len);
        p+=5+t->len;
        n-=5+t->len;
        if (sak & 0x20) { // ISO-DEP: TL includes itself.
            if (!n || !p[0] || p[0]>n) return false;
            size_t tl=p[0];
            p+=tl;
            n-=tl;
        }
    }
    if (n || (s.count==2 && (s.tags[0].tg==s.tags[1].tg ||
                              same_uid(&s.tags[0],&s.tags[1])))) return false;
    *out=s;
    return true;
}

static bool same_scan(const scan_t *a,const scan_t *b)
{
    if (a->count!=b->count) return false;
    if (!a->count) return true;
    if (a->count==1) return same_uid(a->tags,b->tags);
    return (same_uid(a->tags,b->tags) && same_uid(a->tags+1,b->tags+1)) ||
           (same_uid(a->tags,b->tags+1) && same_uid(a->tags+1,b->tags));
}

typedef struct { scan_t last; unsigned hits, misses; bool active; } filter_t;
typedef enum { NONE, ENTER, HOLD, RESUME, EXIT } event_t;

// Require two matching complete scans. Suspend on first miss, exit on third.
// NULL means a transport or parse failure, never an additional tag.
static event_t update_pair(filter_t *f,const scan_t *s)
{
    bool pair=s && s->count==2;
    bool match=pair && same_scan(&f->last,s);
    if (f->active) {
        if (match) {
            bool held=f->misses!=0;
            f->misses=0;
            return held ? RESUME : NONE;
        }
        if (pair || ++f->misses>=3) {
            *f=(filter_t){0};
            if (pair) { f->last=*s; f->hits=1; }
            return EXIT;
        }
        return f->misses==1 ? HOLD : NONE;
    }
    if (!pair) { f->hits=0; return NONE; }
    f->hits=match ? f->hits+1 : 1;
    f->last=*s;
    if (f->hits<2) return NONE;
    f->active=true;
    return ENTER;
}
