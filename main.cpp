// SDL2 Hello, World!

#include <SDL2/SDL.h>
#include <cstdio>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

int main(int argc, char* args[]) {
  SDL_Window* window = NULL;
  SDL_Surface* screenSurface = NULL;
  SDL_Renderer* rend = NULL;

  if (SDL_Init(SDL_INIT_VIDEO) < 0) {
    fprintf(stderr, "could not initialize sdl2: %s\n", SDL_GetError());
    return 1;
  }

  window = SDL_CreateWindow("main",
			    SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
			    SCREEN_WIDTH, SCREEN_HEIGHT,
			    SDL_WINDOW_SHOWN
			    );
  if (window == NULL) {
    fprintf(stderr, "could not create window: %s\n", SDL_GetError());
    return 1;
  }

  rend = SDL_CreateRenderer(window, -1, 0);

  // background - not really needed
  //auto rect = SDL_Rect{10, 10, 400, 400};
  //SDL_RenderFillRect(rend, &rect);

  SDL_SetRenderDrawColor(rend, 0xff, 0xff, 0xff, 1);
  SDL_RenderDrawLine(rend, 10, 100, 10, 400);

  // update screen
  SDL_RenderPresent(rend);

  SDL_Delay(2000);

  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
