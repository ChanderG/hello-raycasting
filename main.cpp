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


  SDL_SetRenderDrawColor(rend, 0xff, 0xff, 0xff, 1);

  bool done = false;
  auto x = 10;
  auto y1 = 100;
  auto y2 = 400;

  auto rect = SDL_Rect{0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};

  while (not done) {
    // redraw background
    SDL_SetRenderDrawColor(rend, 0x00, 0x00, 0x00, 1);
    SDL_RenderFillRect(rend, &rect);

    SDL_SetRenderDrawColor(rend, 0xff, 0xff, 0xff, 1);
    SDL_RenderDrawLine(rend, x, y1, x, y2);
    // update screen
    SDL_RenderPresent(rend);

    SDL_Event e;
    while(SDL_PollEvent(&e)) {
      if (e.type == SDL_KEYDOWN) {
        switch( e.key.keysym.sym ){
          case SDLK_ESCAPE:
              done = true; break;
          case SDLK_LEFT:
	      x -= 10; break;
          case SDLK_RIGHT:
	      x += 10; break;
          case SDLK_UP:
	      y2 -= 10; break;
          case SDLK_DOWN:
	      y1 += 10; break;
        }
      }
    }
  }

  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
