// SDL2 Hello, World!

#include <SDL2/SDL.h>
#include <iostream>
#include <cstdio>
#include <cmath>
#include <numbers>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480

using namespace std;

#define PI std::numbers::pi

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
  bool done = false;

  // player location as fraction of map dimensions
  float px = 0.5;
  float py = 0.5;

  float speed = 0.1;

  int mapx, mapy;
  mapx = 10;
  mapy = 10;

  int map[mapy][mapx] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 2, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 2, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 2, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  };

  // start angle - in degrees
  int dir = 90;
  // field of view
  int fov = 66;

  // background
  auto rect = SDL_Rect{0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
  auto floorr = SDL_Rect{0, SCREEN_HEIGHT/2, SCREEN_WIDTH, SCREEN_HEIGHT/2};

  while (not done) {
    // redraw background
    SDL_SetRenderDrawColor(rend, 0x00, 0x00, 0x00, 1);
    SDL_RenderFillRect(rend, &rect);

    // draw floor
    SDL_SetRenderDrawColor(rend, 0x99, 0x99, 0x99, 1);
    SDL_RenderFillRect(rend, &floorr);

    // Raycasting time
    SDL_SetRenderDrawColor(rend, 0xff, 0xff, 0xff, 1);
    for (int i = 0; i < SCREEN_WIDTH; i++) {
      // find logic for col i
      //cout << "Col " << i << endl;
      float rel_angle = fov/2 * (i - SCREEN_WIDTH/2)/(SCREEN_WIDTH/2.0);
      float ray_angle = dir - rel_angle;

      // step delta
      auto delta = 0.01;
      // starting point of the ray
      float sx, sy;
      sx = px; sy = py;
      while(true){
	//cout << "Current: " << sx << " " << sy << endl;
        // check if there is collison at sx, sy
	int sxi = int(sx*mapx);
	int syi = int(sy*mapy);

	// todo: check end of map conditions and break here
	if ((sxi >= mapx) || (syi >= mapy)) {
          break;
	}

	if (map[syi][sxi] != 0) {
          // ray hit

          float dist = sqrt(pow(sx-px, 2) + pow(sy-py, 2));
          // countering fish eye effect
          dist =  dist * sin((ray_angle-(dir-90))*PI/180);
	  float wallh = SCREEN_HEIGHT/(10*dist);
	  // chose color
	  switch(map[syi][sxi]) {
            case 1: SDL_SetRenderDrawColor(rend, 0xff, 0xff, 0xff, 1); break;
            case 2: SDL_SetRenderDrawColor(rend, 0xff, 0x00, 0xff, 1); break;
	  }
	  SDL_RenderDrawLine(rend, i, SCREEN_HEIGHT/2-wallh/2, i, SCREEN_HEIGHT/2+wallh/2);
          break;
	}

	// no hit
	// update the ray by delta
	sx += delta*cos(ray_angle*PI/180);
	sy -= delta*sin(ray_angle*PI/180);
      }
    }

    SDL_RenderPresent(rend);

    SDL_Event e;
    while(SDL_PollEvent(&e)) {
      if (e.type == SDL_KEYDOWN) {
        switch( e.key.keysym.sym ){
          case SDLK_ESCAPE:
              done = true; break;
          case SDLK_LEFT:
	      dir += 10; break;
          case SDLK_RIGHT:
	      dir -= 10; break;
          case SDLK_UP:
	      px += speed*cos(dir*PI/180); 
	      py -= speed*sin(dir*PI/180); 
	      break;
          case SDLK_DOWN:
	      px -= speed*cos(dir*PI/180);
	      py += speed*sin(dir*PI/180);
	      break;
        }
      }
    }
  }

  SDL_DestroyWindow(window);
  SDL_Quit();
  return 0;
}
