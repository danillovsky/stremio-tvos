/* tvOS: the Siri Remote's touch surface. SDL's view reads a swipe two ways at once: as arrow keys (four swipe
   recognizers, one key at the end of a swipe) and as touches (SDL_FINGER* events). The app steps the focus from the
   touches itself (core/swipe.c, main.c), with distances chosen by feel, not measured on a remote; on a real Apple TV
   a swipe could then fall short of a step, or come with no touches at all, and the focus moved only by clicking the
   surface's edges. So the recognizers stay, as the system's word that a swipe happened: they no longer send keys
   themselves nor cancel the view's touches, and a swipe they see that the touches did not turn into a step makes one
   step (remote_pad_tick). A gesture that stepped by its touches is left alone, so nothing moves twice. Called on the
   main thread after the window exists. */
#import <UIKit/UIKit.h>
#include <math.h>
#include <stdio.h>
#include <SDL2/SDL.h>
#include <SDL2/SDL_syswm.h>
#include "platform/tvos/remote.h"
#include "platform/plat.h"
#include "core/swipe.h"
#include "core/app.h"
#include "core/keys.h"
#include "screens/player.h"

#define TOUCH_FRESH_MS 600 /* a swipe with no finger event this recent: SDL sent no touches for it */

static int sysDir; /* a swipe the system recognised, not yet handled: K_LEFT .. K_DOWN, or 0 */
static Uint32 sysAt, lastTouch;

@interface SBRemoteSwipes : NSObject
@end
@implementation SBRemoteSwipes
- (void)swiped:(UISwipeGestureRecognizer *)g {
  if (g.state != UIGestureRecognizerStateEnded) /* (a swipe recognizer is discrete: it only ends) */
    return;
  switch (g.direction) {
  case UISwipeGestureRecognizerDirectionLeft:
    sysDir = K_LEFT;
    break;
  case UISwipeGestureRecognizerDirectionRight:
    sysDir = K_RIGHT;
    break;
  case UISwipeGestureRecognizerDirectionUp:
    sysDir = K_UP;
    break;
  case UISwipeGestureRecognizerDirectionDown:
    sysDir = K_DOWN;
    break;
  default:
    return;
  }
  sysAt = SDL_GetTicks();
}
@end
static SBRemoteSwipes *swipes;

/* SDL's swipe recognizers report to us, not to SDL (whose action would send an arrow key on every swipe), and leave
   the view its touches (by default a recognised swipe cancels them, cutting the touch swipe short) */
static void take_swipes(UIView *v) {
  for (UIGestureRecognizer *g in [v.gestureRecognizers copy])
    if ([g isKindOfClass:UISwipeGestureRecognizer.class]) {
      [g removeTarget:nil action:NULL];
      [g addTarget:swipes action:@selector(swiped:)];
      g.cancelsTouchesInView = NO;
      g.delaysTouchesBegan = NO;
      g.delaysTouchesEnded = NO;
    }
  for (UIView *s in v.subviews)
    take_swipes(s);
}

void tvos_remote_prepare(SDL_Window *w) {
  SDL_SysWMinfo i;
  SDL_VERSION(&i.version);
  if (!w || !SDL_GetWindowWMInfo(w, &i) || i.subsystem != SDL_SYSWM_UIKIT)
    return;
  if (!swipes)
    swipes = [SBRemoteSwipes new];
  UIWindow *win = i.info.uikit.window;
  if (win.rootViewController.view)
    take_swipes(win.rootViewController.view);
  take_swipes(win);
}

static Swipe pad; /* the Siri Remote's touch surface */
static SDL_FingerID padFinger;
static int padScrub;

void remote_pad_reset(void) {
  swipe_reset(&pad);
  sysDir = 0;
  padScrub = 0;
}
void lift_set_tilt(float x, float y, int on); /* ui/widgets.c: the focused card leans with the finger */
static void tilt_from(float x, float y, int on) { /* how far the finger is from where the focus last stepped */
  float dx = (x - pad.tx) / 0.10f, dy = (y - pad.ty) / 0.10f;
  lift_set_tilt(dx > 1 ? 1 : dx < -1 ? -1 : dx, dy > 1 ? 1 : dy < -1 ? -1 : dy, on);
}
int remote_pad_event(const SDL_Event *e) {
  if (e->type == SDL_KEYDOWN) {
    int k = plat_map_key(&e->key);
    if (padScrub && (k == K_OK || (k >= K_LEFT && k <= K_DOWN)))
      return 1; /* the drag owns the timeline until lift */
    if ((k >= K_LEFT && k <= K_DOWN) || k == K_OK)
      swipe_cancel(&pad); /* a click on the surface (its edge is an arrow, its middle Select): not a swipe too */
    return 0;
  }
  if (e->type == SDL_FINGERDOWN || e->type == SDL_FINGERMOTION || e->type == SDL_FINGERUP)
    lastTouch = SDL_GetTicks();
  if (e->type == SDL_FINGERDOWN) {
    if (padScrub)
      return 1;
    padFinger = e->tfinger.fingerId;
    swipe_down(&pad, e->tfinger.x, e->tfinger.y, e->tfinger.timestamp);
    tilt_from(e->tfinger.x, e->tfinger.y, 1);
    return 1;
  }
  if (e->type == SDL_FINGERMOTION || e->type == SDL_FINGERUP) {
    if (e->tfinger.fingerId == padFinger) { /* (one finger: a second is not a swipe) */
      float x = e->tfinger.x, y = e->tfinger.y;
      if (!padScrub && pad.down && !pad.dead && !pad.axis && fabsf(x - pad.x0) >= 0.05f &&
          fabsf(x - pad.x0) > fabsf(y - pad.y0) && player_remote_pad_touch(0, pad.x0)) {
        padScrub = 1;
        swipe_cancel(&pad);
        lift_set_tilt(0, 0, 0);
      }
      if (padScrub) {
        sysDir = 0;
        if (e->type == SDL_FINGERUP) {
          swipe_up(&pad, x, y, e->tfinger.timestamp);
          player_remote_pad_touch(2, x);
          padScrub = 0;
        } else
          player_remote_pad_touch(1, x);
        return 1;
      }
      if (e->type == SDL_FINGERMOTION) {
        swipe_move(&pad, e->tfinger.x, e->tfinger.y, e->tfinger.timestamp);
        tilt_from(e->tfinger.x, e->tfinger.y, 1);
      } else {
        swipe_up(&pad, e->tfinger.x, e->tfinger.y, e->tfinger.timestamp);
        lift_set_tilt(0, 0, 0); /* the finger lifted: the card settles back square */
      }
    }
    return 1;
  }
  /* (the surface is no mouse: a touch that SDL made a click of would press what the finger's place maps to) */
  return (e->type == SDL_MOUSEMOTION && e->motion.which == SDL_TOUCH_MOUSEID) ||
         ((e->type == SDL_MOUSEBUTTONDOWN || e->type == SDL_MOUSEBUTTONUP) && e->button.which == SDL_TOUCH_MOUSEID);
}
static void step(int k) {
  app_key(k, 1, 0); /* a step of the focus, as the arrow's own press and release */
  app_key(k, 0, 0);
}
void remote_pad_tick(void) {
  Uint32 now = SDL_GetTicks();
  if (sysDir) { /* the system saw a swipe: a step, unless the touches already made one (or a click ended it) */
    int k = sysDir;
    sysDir = 0;
    if (padScrub)
      return;
    int axis = k == K_LEFT || k == K_RIGHT ? 1 : 2, dir = k == K_LEFT || k == K_UP ? -1 : 1;
    int noTouches = !lastTouch || (Sint32)(sysAt - lastTouch) > TOUCH_FRESH_MS;
    if (noTouches || swipe_credit(&pad, axis, dir, now)) {
      if (player_open())
        swipe_cancel(&pad); /* the player: one press per swipe, as below */
      step(k);
      return;
    }
  }
  int dx, dy;
  if (!swipe_take(&pad, now, &dx, &dy)) /* (one step a frame, spaced by the swipe) */
    return;
  if (player_open())
    swipe_cancel(&pad); /* the player: one press per swipe (seek_by speeds up presses that come fast) */
  step(dx < 0 ? K_LEFT : dx > 0 ? K_RIGHT : dy < 0 ? K_UP : K_DOWN);
}

/* the TV's own sleep and screensaver: off while a film plays (video_apple.c, keep_awake) */
void tvos_idle_timer(int allowed) {
  UIApplication *app = UIApplication.sharedApplication;
  if (app.idleTimerDisabled == !allowed)
    return;
  app.idleTimerDisabled = !allowed;
  fprintf(stderr, "[video] the TV may sleep: %s\n", allowed ? "yes" : "no (a film plays)");
}
