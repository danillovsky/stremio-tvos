/* The app draws its controls in OpenGL. Clear UIKit views at the same locations let tvOS choose the next
   control and play its focus sound. Control actions and offscreen navigation still belong to the screen. */
#import <UIKit/UIKit.h>
#include <SDL2/SDL_syswm.h>
#include "platform/tvos/focus.h"
#include "core/app.h"
#include "core/hit.h"
#include "core/keys.h"
#include "core/store.h"
#include "screens/player.h"
#include "screens/saver.h"
#include "screens/revpanel.h"
#include "ui/gfx.h"
#include "ui/sound.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

@interface SBFocusItem : UIView {
@public
  Hit control;
  BOOL inFrame;
}
@end

@implementation SBFocusItem
- (BOOL)canBecomeFocused {
  return inFrame;
}
- (UIFocusSoundIdentifier)soundIdentifierForFocusUpdateInContext:(UIFocusUpdateContext *)context {
  if (!context.focusHeading || !strcmp(store_get("uiSound", UI_SOUND_DEFAULT), "false"))
    return UIFocusSoundIdentifierNone;
  return UIFocusSoundIdentifierDefault;
}
@end

@interface SBFocusHost : UIView
@property(nonatomic, weak) SBFocusItem *preferred;
@end

static SBFocusHost *host;
static NSMutableArray<SBFocusItem *> *items;
static Scr frameScreen;
static int frameNav;
static int pendingKey;
static Hit pendingHit;
static BOOL hasTarget;
static BOOL focusLog;

static int direction(UIFocusHeading heading) {
  if (heading & UIFocusHeadingLeft) return K_LEFT;
  if (heading & UIFocusHeadingRight) return K_RIGHT;
  if (heading & UIFocusHeadingUp) return K_UP;
  if (heading & UIFocusHeadingDown) return K_DOWN;
  return 0;
}

static int screen_available(void) {
  return app_splash_done && !app_away() && !app_overlay && !player_open() && !saver_on() &&
         !SDL_IsTextInputActive() && revpanel_page_k() <= 0.001f;
}

@implementation SBFocusHost
- (BOOL)pointInside:(CGPoint)point withEvent:(UIEvent *)event {
  /* Keep SDL's touch and press responders, including Select holds and the playback timeline. */
  return NO;
}
- (NSArray<id<UIFocusEnvironment>> *)preferredFocusEnvironments {
  return self.preferred ? @[self.preferred] : @[];
}
- (void)didUpdateFocusInContext:(UIFocusUpdateContext *)context
      withAnimationCoordinator:(UIFocusAnimationCoordinator *)coordinator {
  [super didUpdateFocusInContext:context withAnimationCoordinator:coordinator];
  int key = direction(context.focusHeading);
  SBFocusItem *next = (SBFocusItem *)context.nextFocusedItem;
  if (key && screen_available() && !self.hidden && SCR == frameScreen && topNav.active == frameNav &&
      [next isKindOfClass:SBFocusItem.class] && next.superview == self && next->inFrame) {
    pendingHit = next->control;
    hasTarget = YES;
    pendingKey = key;
  }
}
- (void)movementFailed:(NSNotification *)notification {
  UIFocusUpdateContext *context = notification.userInfo[UIFocusUpdateContextKey];
  if (tvos_focus_active() && !pendingKey) {
    pendingKey = direction(context.focusHeading);
    hasTarget = NO;
  }
}
@end

void tvos_focus_install(SDL_Window *window) {
  SDL_SysWMinfo info;
  SDL_VERSION(&info.version);
  if (!SDL_GetWindowWMInfo(window, &info) || info.subsystem != SDL_SYSWM_UIKIT)
    return;
  UIView *parent = info.info.uikit.window.rootViewController.view;
  if (!parent || host)
    return;
  host = [[SBFocusHost alloc] initWithFrame:parent.bounds];
  focusLog = getenv("SB_FOCUSLOG") != NULL;
  host.backgroundColor = UIColor.clearColor;
  host.opaque = NO;
  host.hidden = YES;
  host.autoresizingMask = UIViewAutoresizingFlexibleWidth | UIViewAutoresizingFlexibleHeight;
  [parent addSubview:host];
  items = [NSMutableArray array];
  [NSNotificationCenter.defaultCenter addObserver:host selector:@selector(movementFailed:)
                                            name:UIFocusMovementDidFailNotification object:nil];
}

int tvos_focus_active(void) {
  if (!host || host.hidden || SCR != frameScreen || topNav.active != frameNav || !screen_available())
    return 0;
  id<UIFocusItem> focused = [UIFocusSystem focusSystemForEnvironment:host].focusedItem;
  return [focused isKindOfClass:SBFocusItem.class] && ((SBFocusItem *)focused).superview == host;
}

void tvos_focus_reset(void) {
  pendingKey = 0;
  hasTarget = NO;
  host.hidden = YES;
}

int tvos_focus_dispatch(void) {
  int key = pendingKey;
  pendingKey = 0;
  if (!key || host.hidden || SCR != frameScreen || topNav.active != frameNav || !screen_available())
    return 0;
  if (hasTarget) {
    for (int i = 0; i < hit_count(); i++) {
      const Hit *hit = hit_native_at(i);
      if (hit && hit->nav == frameNav && hit_same(hit, &pendingHit)) {
        if (focusLog)
          fprintf(stderr, "[focus] UIKit move key=%d screen=%d control=%d,%d\n", key, SCR, hit->a, hit->b);
        app_native_focus(key, hit->focus, hit->a, hit->b);
        return 1;
      }
    }
    return 0;
  }
  /* UIKit cannot focus a card that's offscreen. Let the current screen move its row or carousel. */
  if (focusLog)
    fprintf(stderr, "[focus] offscreen move key=%d screen=%d\n", key, SCR);
  app_key(key, 1, 0);
  app_key(key, 0, 0);
  return 1;
}

void tvos_focus_frame(int enabled) {
  if (!host)
    return;
  if (!enabled || !screen_available()) {
    tvos_focus_reset();
    return;
  }
  int nav = topNav.active;
  BOOL changedScreen = frameScreen != SCR || frameNav != nav;
  if (changedScreen)
    pendingKey = 0;
  frameScreen = SCR;
  frameNav = nav;

  const Hit *selected = NULL;
  for (int i = 0; i < hit_count() && !selected; i++) {
    const Hit *hit = hit_native_at(i);
    if (hit && hit->nav == nav && hit->selected)
      selected = hit;
  }
  if (!selected) {
    tvos_focus_reset();
    return;
  }

  for (SBFocusItem *item in items)
    item->inFrame = NO;
  SBFocusItem *preferred = nil;
  CGFloat sx = host.bounds.size.width / SB_W, sy = host.bounds.size.height / SB_H;
  for (int i = 0; i < hit_count(); i++) {
    const Hit *hit = hit_native_at(i);
    if (!hit || hit->nav != nav)
      continue;
    SBFocusItem *view = nil;
    for (SBFocusItem *item in items) {
      if (!item->inFrame && hit_same(&item->control, hit)) {
        view = item;
        break;
      }
    }
    if (!view) {
      view = [[SBFocusItem alloc] initWithFrame:CGRectZero];
      view.backgroundColor = UIColor.clearColor;
      view.opaque = NO;
      [items addObject:view];
      [host addSubview:view];
    }
    view->control = *hit;
    view->inFrame = YES;
    CGRect frame = CGRectIntegral(CGRectMake(hit->nativeX * sx, hit->nativeY * sy,
                                            hit->nativeW * sx, hit->nativeH * sy));
    if (!CGRectEqualToRect(view.frame, frame))
      view.frame = frame;
    if (hit == selected)
      preferred = view;
  }
  for (NSInteger i = (NSInteger)items.count - 1; i >= 0; i--) {
    SBFocusItem *item = items[i];
    if (!item->inFrame) {
      [item removeFromSuperview];
      [items removeObjectAtIndex:(NSUInteger)i];
    }
  }

  BOOL restore = host.hidden || changedScreen || host.preferred != preferred;
  host.preferred = preferred;
  host.hidden = NO;
  UIFocusSystem *system = [UIFocusSystem focusSystemForEnvironment:host];
  static Uint32 requestedAt;
  Uint32 now = SDL_GetTicks();
  if (restore || (!tvos_focus_active() && now - requestedAt >= 250)) {
    requestedAt = now;
    if (system.focusedItem != preferred) {
      [system requestFocusUpdateToEnvironment:host];
      [system updateFocusIfNeeded];
    }
    if (focusLog && restore)
      fprintf(stderr, "[focus] screen=%d nav=%d targets=%lu UIKit=%d\n", SCR, nav, (unsigned long)items.count,
              tvos_focus_active());
  }
}
