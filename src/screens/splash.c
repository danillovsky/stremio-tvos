#include "screens/splash.h"
#include "screens/board.h"
#include "core/app.h"
#include "core/form.h"
#include "ui/gfx.h"
#include "ui/text.h"
#include "platform/plat.h"
#include "screens/login.h"
#include "screens/welcome.h"
#include "screens/phone.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* The start screen: Stremio's logo on Stremio's page, until Home is complete; then it fades into Home. All of it is
   drawn: nothing to load. */
static int on, waitHome, gone, frames, calm;
static double t0, cap, signedAt, firstDraw, lastDraw, worstGap, worstAt, animStart;
static Timer1 out;
static float frozen = -1, frozenX = -1;
#define MIN_UP 0.9 /* the entrance fits inside this, so the app starts no later than it did */
#define EXIT 0.45f /* the fade into Home; Home is live under it from its first frame */
#define WORD_PX 96
void splash_start(int waitForHome, double signedInAt) {
  int justSignedIn = signedInAt > 0;
  signedAt = signedInAt;
  on = 1;
  gone = 0;
  calm = 0;
  frames = 0;
  animStart = 0;
  firstDraw = lastDraw = worstGap = worstAt = 0;
  waitHome = waitForHome;
  t0 = justSignedIn ? app_now() - 2 : app_now();
  cap = justSignedIn ? 9.0 : 2.5; /* the restart after signing in: already up, no second entrance */
  {
    const char *f = getenv("SB_SPLASH_T");
    frozen = f ? (float)atof(f) : -1;
    f = getenv("SB_SPLASH_X");
    frozenX = f ? (float)atof(f) : -1;
  } /* development: held at this moment, for pictures of it */
}
static void splash_end(void) {
  if (gone)
    return;
  gone = 1;
  timer_start(&out, signedAt > 0 ? 0.36f : EXIT);
  app_splash_done = 1;
  fprintf(
      stderr,
      "[start] ready in %.0f ms, first frame at %.0f ms, %d frames, worst gap %.0f ms at %.0f ms of the animation\n",
      (app_now() - t0) * 1000, (animStart - t0) * 1000, frames, worstGap * 1000, worstAt * 1000);
  if (waitHome)
    app_reveal_start();
  if (signedAt > 0)
    welcome_open_now(); /* right after signing in: the guide comes straight from the loading (Home revealed under it) */
}
int splash_up(void) {
  return on;
}
int splash_covers(void) {
  return on && !gone && frozenX < 0 && form_touch();
}
int splash_signed_in(void) {
  return on && signedAt > 0;
}
/* Home complete behind the start screen. The TV's Home shows a billboard and its first rows; a phone's is a hero and
   rows of its own, drawn by phone_home.c, which the TV's measure never sees: it would wait out the whole of `cap`. A
   phone's Home is complete when its page drew pictures and none was still to come, in four frames running (its rows
   come in stages, and the page is made again between them) */
static int home_in(void) {
  return form_touch() ? calm >= 4 : board_home_ready();
}
void splash_tick(float dt) {
  if (!on || frozen >= 0)
    return;
  if (gone) {
    if (timer_tick(&out, dt) >= 1 && !out.on)
      on = 0;
    return;
  }
  double el = app_now() - t0;
  if (form_touch())
    calm = SCR == SCR_HOME && phone_pictures_in() ? calm + 1 : 0;
  if (signedAt <= 0 && el < cap && (!animStart || app_now() - animStart < MIN_UP))
    return; /* the animation plays out, counted from the frame it first appeared on */
  if (el < MIN_UP || (waitHome && el < cap && (!home_in() || (signedAt > 0 && !welcome_ready()))))
    return; /* (signed in: the guide's pictures in too) */
  splash_end();
}


/* Stremio's mark: a diamond (a square stood on its corner, its corners rounded) in a gradient from violet at the top
   to blue at the bottom, a white play triangle in it (stremio-web assets/images/logo.png). Drawn, nothing to load:
   the rounded diamond is a smaller one grown by r on every side (its four edges as bands, its corners as discs). cx,
   cy its centre, s its width corner to corner */
#define MARK_TOP RGB(0x7b, 0x5b, 0xf5)
#define MARK_BOT RGB(0x1b, 0x4f, 0xe3)
static void quad4(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3, uint32_t c0,
                  uint32_t c1, uint32_t c2, uint32_t c3) {
  float px[4] = { x0, x1, x2, x3 }, py[4] = { y0, y1, y2, y3 };
  uint32_t c[4] = { c0, c1, c2, c3 };
  gfx_quad_pts(px, py, c);
}
void stremio_mark_draw(float cx, float cy, float s, float a) {
  float h = s / 2, r = s * 0.11f, d = h - r * 1.41421356f; /* the inner diamond's half-diagonal */
  uint32_t top = col_alpha(MARK_TOP, a), bot = col_alpha(MARK_BOT, a), mid = col_mix(top, bot, 0.5f);
  float o = r * 0.70710678f; /* r along an edge's normal, in x and y */
  /* the corners of the inner diamond: top, right, bottom, left */
  float tx = cx, ty = cy - d, rx = cx + d, ry = cy, bx = cx, by = cy + d, lx = cx - d, ly = cy;
  quad4(tx, ty, rx, ry, bx, by, lx, ly, top, mid, bot, mid);
  quad4(tx, ty, tx + o, ty - o, rx + o, ry - o, rx, ry, top, top, mid, mid); /* top right edge */
  quad4(rx, ry, rx + o, ry + o, bx + o, by + o, bx, by, mid, mid, bot, bot); /* bottom right */
  quad4(bx, by, bx - o, by + o, lx - o, ly + o, lx, ly, bot, bot, mid, mid); /* bottom left */
  quad4(lx, ly, lx - o, ly - o, tx - o, ty - o, tx, ty, mid, mid, top, top); /* top left */
  gfx_circle(tx, ty, r, top);
  gfx_circle(rx, ry, r, mid);
  gfx_circle(bx, by, r, bot);
  gfx_circle(lx, ly, r, mid);
  /* the play triangle, pointing right, its centre a little right of the diamond's */
  float ph = s * 0.30f, pw = ph * 0.87f, px0 = cx - pw * 0.40f;
  uint32_t w = WHITE_A((int)(255 * a));
  quad4(px0, cy - ph / 2, px0 + pw, cy, px0 + pw, cy, px0, cy + ph / 2, w, w, w, w);
}
/* the mark and the word STREMIO after it, as in Stremio's logo; x, y its top left, px the word's size */
#define WORD_TRACK 0.14f /* the word's letter spacing, in em */
static float mark_size(int px) {
  return px * 1.55f;
}
float splash_wordmark_width(int px) {
  return mark_size(px) + px * 0.55f + text_width("STREMIO", px, 800, WORD_TRACK * px);
}
float splash_wordmark_draw(float x, float y, int px, uint32_t c) {
  float m = mark_size(px), cy = y + m / 2;
  stremio_mark_draw(x + m / 2, cy, m, ((c >> 24) & 255) / 255.0f);
  float wx = x + m + px * 0.55f;
  const SbLine *l = text_line("STREMIO", px, 800, WORD_TRACK * px, 0);
  float ty = l ? cy - l->baseline + px * 0.36f : cy - px / 2.0f;
  text_draw("STREMIO", wx, ty, px, 800, c, WORD_TRACK * px, 0, ALIGN_LEFT);
  return splash_wordmark_width(px);
}

/* the size of the word: the TV's, and on a phone or a tablet the largest that leaves a margin of an eighth of the
   canvas on each side. The width is measured, not guessed: a font's widths do not scale exactly with its size */
static int word_px(void) {
  if (!form_touch())
    return WORD_PX;
  static float forW = -1;
  static int px;
  if (forW == SB_W)
    return px;
  forW = SB_W;
  float room = SB_W * 0.75f;
  px = WORD_PX;
  while (px > 24 && splash_wordmark_width(px) > room)
    px -= px > 60 ? 4 : 1;
  return px;
}

void splash_draw(void) {
  if (!on)
    return;
  {
    double n = app_now();
    if (!gone)
      frames++;
    if (!firstDraw)
      firstDraw = n;
    if (!animStart && frames >= 2 && (n - lastDraw < 0.04 || n - firstDraw > 0.45)) {
      animStart = n;
    } /* the clock waits for smooth frames (Home is built on this thread over the first few, 150-400 ms on
         the TV): otherwise the opening would be lost in that */
    if (lastDraw > 0 && !gone && animStart && animStart != n && n - lastDraw > worstGap) {
      worstGap = n - lastDraw;
      worstAt = lastDraw - animStart;
    }
    lastDraw = n;
  } /* (for the [start] line: the animation's own frames) */
  float x = frozenX >= 0 ? frozenX : gone ? timer_x(&out) : 0; /* 0..1 of the way out */
  if (signedAt > 0) {
    gfx_opacity_push(1 - ease_apply(EASE_CSS_EASE, x));
    gfx_rect(0, 0, SB_W, SB_H, PAGE);
    login_backdrop_draw();
    login_loading_draw(signedAt, 1);
    gfx_opacity_pop();
    return;
  } /* right after signing in: the same loading carries on, no mark */
  float t = frozen >= 0 ? frozen : animStart > 0 ? (float)(app_now() - animStart) : 0;
  /* Stremio's start: its logo in the middle of its page, fading and settling in (0 to 0.5 s), held until Home is
     complete, then the whole screen fades into Home, the logo growing a little as it goes */
  float in = ease_apply(EASE_OUT, t / 0.5f), outk = ease_apply(EASE_CSS_EASE, x);
  int px = word_px();
  float W = splash_wordmark_width(px), m = mark_size(px);
  gfx_opacity_push(1 - outk);
  gfx_rect(0, 0, SB_W, SB_H, PAGE);
  app_page_draw();
  float z = (0.94f + 0.06f * in) * (1 + 0.08f * outk);
  gfx_scale_push(z, z, SB_W / 2, SB_H / 2);
  splash_wordmark_draw(SB_W / 2 - W / 2, SB_H / 2 - m / 2, px, WHITE_A((int)(255 * in)));
  gfx_scale_pop();
  gfx_opacity_pop();
}
