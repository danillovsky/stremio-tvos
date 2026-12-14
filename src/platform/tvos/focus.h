#ifndef SB_TVOS_FOCUS_H
#define SB_TVOS_FOCUS_H
#include <SDL2/SDL.h>

void tvos_focus_install(SDL_Window *window);
void tvos_focus_frame(int enabled);
int tvos_focus_active(void);
int tvos_focus_dispatch(void); /* apply UIKit's pending move on the app loop */
void tvos_focus_reset(void);
#endif
