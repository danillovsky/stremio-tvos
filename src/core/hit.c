#include "core/hit.h"
#include "ui/gfx.h"
#include "core/form.h"
#include <math.h>
#include <string.h>
#define MAXHIT 512
static Hit hits[MAXHIT];
static int n;
#if SB_REMOTE_PAD
static Hit *lastHit;
#endif
/* rects are stored in screen space: the current offset/scale/clip apply as for drawing */
void gfx_xform_point(float *x, float *y);
void hit_begin(void) {
  n = 0;
#if SB_REMOTE_PAD
  lastHit = NULL;
#endif
}
int hit_count(void) {
  return n;
}
void hit_trim(int to) {
  if (to >= 0 && to < n)
    n = to;
}
static Hit *add(float x, float y, float w, float h, HitFn focus, HitFn act, int a, int b, int shield, int nav) {
#if SB_REMOTE_PAD
  lastHit = NULL;
#endif
  if (n >= MAXHIT)
    return NULL;
  float x0 = x, y0 = y, x1 = x + w, y1 = y + h;
  gfx_xform_point(&x0, &y0);
  gfx_xform_point(&x1, &y1);
  int peek = 0;
#if SB_WINDOWED
  /* a desktop window: what the clip hides cannot be pointed at, and a part-hidden one is only peeking */
  if (!shield) {
    const float E = 4;
    float cx, cy, cw, ch;
    if (!gfx_mirrored() && gfx_clip_get(&cx, &cy, &cw, &ch)) {
      if (x0 < cx - E || y0 < cy - E || x1 > cx + cw + E || y1 > cy + ch + E)
        peek = 1;
      if (x0 < cx)
        x0 = cx;
      if (y0 < cy)
        y0 = cy;
      if (x1 > cx + cw)
        x1 = cx + cw;
      if (y1 > cy + ch)
        y1 = cy + ch;
      if (x1 <= x0 || y1 <= y0)
        return NULL;
    }
    if (x0 < -E || y0 < -E || x1 > SB_W + E || y1 > SB_H + E)
      peek = 1;
  }
#endif
  if (!shield && form_touch()) {
    float cx, cy, cw, ch; /* a finger: only the part of it on screen (a row scrolled under the bars is not there) */
    if (gfx_clip_get(&cx, &cy, &cw, &ch)) {
      if (x0 < cx)
        x0 = cx;
      if (y0 < cy)
        y0 = cy;
      if (x1 > cx + cw)
        x1 = cx + cw;
      if (y1 > cy + ch)
        y1 = cy + ch;
      if (x1 <= x0 || y1 <= y0)
        return NULL;
    }
  }
  Hit *t = &hits[n++];
  t->x = x0;
  t->y = y0;
  t->w = x1 - x0;
  t->h = y1 - y0;
  t->focus = focus;
  t->act = act;
  t->a = a;
  t->b = b;
  t->shield = shield;
  t->nav = nav;
  t->peek = peek;
  t->hold = NULL;
#if SB_REMOTE_PAD
  t->native = 0;
  lastHit = t;
#endif
  return t;
}
void hit_peek_last(void) {
#if SB_WINDOWED || SB_POINTER
  if (n > 0)
    hits[n - 1].peek = 1;
#endif
}
void hit_add(float x, float y, float w, float h, HitFn focus, HitFn act, int a, int b) {
  add(x, y, w, h, focus, act, a, b, 0, 0);
}
void hit_add_nav(float x, float y, float w, float h, HitFn focus, HitFn act, int a, int b) {
  add(x, y, w, h, focus, act, a, b, 0, 1);
}
void hit_add_hold(float x, float y, float w, float h, HitFn focus, HitFn act, HitFn hold, int a, int b) {
  Hit *t = add(x, y, w, h, focus, act, a, b, 0, 0);
  if (t)
    t->hold = hold;
}
void hit_shield(float x, float y, float w, float h) {
  add(x, y, w, h, NULL, NULL, 0, 0, 1, 0);
}
void hit_act(float x, float y, float w, float h, HitFn act, int a, int b) {
  add(x, y, w, h, NULL, act, a, b, 0, 0);
}
const Hit *hit_at(float x, float y) {
  for (int i = n - 1; i >= 0; i--) {
    const Hit *t = &hits[i];
    if (x >= t->x && x < t->x + t->w && y >= t->y && y < t->y + t->h)
      return t;
  }
  return NULL;
}
int hit_same(const Hit *a, const Hit *b) {
  return a && b && a->focus == b->focus && a->act == b->act && a->hold == b->hold && a->a == b->a && a->b == b->b &&
         a->shield == b->shield;
}
#if SB_REMOTE_PAD
void hit_native_last(int selected) {
  if (!lastHit || !lastHit->focus)
    return;
  Hit *t = lastHit;
  float x = 0, y = 0, w = SB_W, h = SB_H;
  gfx_clip_get(&x, &y, &w, &h);
  float left = fmaxf(t->x, fmaxf(0, x)), right = fminf(t->x + t->w, fminf(SB_W, x + w));
  float top = fmaxf(t->y, fmaxf(0, y)), bottom = fminf(t->y + t->h, fminf(SB_H, y + h));
  if (right - left < 8 || bottom - top < 8)
    return;
  t->native = 1;
  t->selected = selected;
  t->nativeX = left;
  t->nativeY = top;
  t->nativeW = right - left;
  t->nativeH = bottom - top;
}
const Hit *hit_native_at(int index) {
  return index >= 0 && index < n && hits[index].native ? &hits[index] : NULL;
}
#endif
const Hit *hit_find(const Hit *like) {
  for (int i = n - 1; i >= 0; i--)
    if (hit_same(&hits[i], like))
      return &hits[i];
  return NULL;
}
