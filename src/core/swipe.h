/* A swipe on the Siri Remote's touch surface as steps of the focus. Pure logic (no SDL): positions arrive as fractions
   of the surface (0 to 1 each way, the surface being about square), times in milliseconds. A light swipe moves one
   item; a longer one moves one more for each stretch of travel; a faster one makes that stretch shorter (the speed
   scales it), and a quick lift coasts a step or two further. The steps come out one at a time, never closer than
   SW_GAP_MS, so a fast swipe cannot flood the page. A swipe keeps to the direction it started in, unless the finger
   clearly turns without lifting (sideways along the top bar, then down into the page): then it goes on that way. */
#ifndef SB_SWIPE_H
#define SB_SWIPE_H

#define SW_GAP_MS 110 /* the least time between two steps handed out */
#define SW_MAX_QUEUE 3 /* steps waiting at most: a long fast swipe stops at about this many more than it shows */

typedef struct {
  int down, dead; /* a finger is on it; the gesture was ended by a click (nothing more comes of it until the lift) */
  int axis; /* 0 not decided yet, 1 sideways, 2 up and down */
  float x0, y0, lx, ly; /* where it began, where it was last */
  float acc; /* travel along the axis not yet turned into a step (signed: right and down are +) */
  float speed; /* pad widths per second, over the travel since the last step (or the start) */
  float mp; /* the position along the axis, and the time, where that stretch of travel began */
  unsigned mt;
  unsigned t0, lt; /* when it began, when it last moved */
  int steps; /* handed to the queue by this gesture (a cap for a whole swipe) */
  int qdir, qn; /* what waits: a step's direction (-1 left or up, +1 right or down) and how many */
  unsigned lastOut; /* when the last step went out */
  int hasOut;
  float tx, ty; /* where the finger last made headway along its axis: a turn is measured from here */
} Swipe;

void swipe_reset(Swipe *s);
void swipe_down(Swipe *s, float x, float y, unsigned ms);
void swipe_move(Swipe *s, float x, float y, unsigned ms);
void swipe_up(Swipe *s, float x, float y, unsigned ms);
/* a click (or a key) happened: this touch is not a swipe any more, and what waits is dropped */
void swipe_cancel(Swipe *s);
/* the next step that is due: 1 and its direction in *dx or *dy (-1 or +1; the other 0), or 0 */
int swipe_take(Swipe *s, unsigned ms, int *dx, int *dy);
/* the system recognised a swipe (axis 1 sideways, 2 up and down; dir -1 left or up, +1 right or down) while this
   gesture had made no step of its own. 1: the caller sends that one step, which counts as this gesture's first (the
   next needs a further stretch of travel, along the same axis); 0: the gesture already stepped, or was ended by a
   click, and nothing is sent */
int swipe_credit(Swipe *s, int axis, int dir, unsigned ms);

#endif
