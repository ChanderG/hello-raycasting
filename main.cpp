// SDL2 Hello, World!

#include <SDL2/SDL.h>
#include <iostream>
#include <cstdio>
#include <cmath>
#include <numbers>
#include <chrono>
#include <omp.h>

#define SCREEN_WIDTH 1024
#define SCREEN_HEIGHT 768

using namespace std;

#define PI std::numbers::pi

// based on the logic here: https://www.youtube.com/watch?v=bvlIYX9cgls
// we don't deal with direct hits/parallel lines
// that leads to some interesting artifacts...
bool intersect(float ax, float ay, float bx, float by, float cx, float cy, float dx, float dy, float* ix, float* iy) {
  float den = (dx - cx)*(by - ay) - (dy - cy)*(bx - ax);
  if (den == 0) {
    *ix = *iy = -1;
    return false;
  }

  float num1 = (dx - cx)*(cy - ay) - (dy - cy)*(cx - ax);
  float num2 = (bx - ax)*(cy - ay) - (by - ay)*(cx - ax);

  float alpha = num1 / den;
  float beta = num2 / den;

  if ((alpha < 0) || (alpha > 1)) {
    return false;
  }
  if ((beta < 0) || (beta > 1)) {
    return false;
  }

  *ix = ax + alpha*(bx - ax);
  *iy = ay + alpha*(by - ay);

  return true;
}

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

  const int mapx = 10;
  const int mapy = 10;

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

    auto start = chrono::high_resolution_clock::now();
    // redraw background
    SDL_SetRenderDrawColor(rend, 0x00, 0x00, 0x00, 1);
    SDL_RenderFillRect(rend, &rect);

    // draw floor
    SDL_SetRenderDrawColor(rend, 0x99, 0x99, 0x99, 1);
    SDL_RenderFillRect(rend, &floorr);

    // Raycasting time
    SDL_SetRenderDrawColor(rend, 0xff, 0xff, 0xff, 1);
    #pragma omp parallel for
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

      float prevx, prevy; // un-init, since we don't expect the first jump to hit
      float cx, cy, dx, dy;
      float ix, iy;
      bool facing_d = false;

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

	  // now figure out exact point of hit
	  // simple manual loop over the walls
	  // bottom wall
	  cx = sxi/(1.0*mapx); cy = syi/(1.0*mapy);
	  dx = (sxi + 1)/(1.0*mapx); dy = cy;
	  if (intersect(prevx, prevy, sx, sy, cx, cy, dx, dy, &ix, &iy)) {
            facing_d = true;
            goto calc;
	  }

	  // left wall
	  dx = cx; dy = (syi + 1)/(mapy*1.0);
	  if (intersect(prevx, prevy, sx, sy, cx, cy, dx, dy, &ix, &iy)) {
            facing_d = false;
            goto calc;
	  }

	  // top wall
	  cx = sxi/(mapx*1.0); cy = (syi + 1)/(mapy*1.0);
	  dx = (sxi+1)/(mapx*1.0); dy = cy;
	  if (intersect(prevx, prevy, sx, sy, cx, cy, dx, dy, &ix, &iy)) {
            facing_d = true;
            goto calc;
	  }

	  // right wall
	  cx = (sxi+1)/(mapx*1.0); cy = (syi + 1)/(mapy*1.0);
	  dx = cx; dy = syi/(mapy*1.0);
	  if (intersect(prevx, prevy, sx, sy, cx, cy, dx, dy, &ix, &iy)) {
            facing_d = false;
	  }

calc:
          float dist = sqrt(pow(ix-px, 2) + pow(iy-py, 2));
          // countering fish eye effect
          dist =  dist * sin((ray_angle-(dir-90))*PI/180);
	  float wallh = SCREEN_HEIGHT/(10*dist);
	  float c_scale = 1;
	  if (facing_d) {
            c_scale = 0.7;
	  }
          #pragma omp critical
	  {
	    // chose color
	    switch(map[syi][sxi]) {
              case 1: SDL_SetRenderDrawColor(rend, 0xff*c_scale, 0xff*c_scale, 0xff*c_scale, 1); break;
              case 2: SDL_SetRenderDrawColor(rend, 0xff*c_scale, 0x00*c_scale, 0xff*c_scale, 1); break;
	    }
	    SDL_RenderDrawLine(rend, i, SCREEN_HEIGHT/2-wallh/2, i, SCREEN_HEIGHT/2+wallh/2);
	  }
          break;
	}

	// no hit
	prevx = sx;
	prevy = sy;
	// update the ray by delta
	sx += delta*cos(ray_angle*PI/180);
	sy -= delta*sin(ray_angle*PI/180);
      }
    }

    auto end = chrono::high_resolution_clock::now();
    cout << "Time: " << (end - start) / 1us << endl;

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
