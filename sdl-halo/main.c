#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char *argv[]) {
  if (!SDL_Init(SDL_INIT_VIDEO)) return 1;
  SDL_Window *win = SDL_CreateWindow("Halo SDL3", 0, 0, SDL_WINDOW_FULLSCREEN);
  SDL_Renderer *ren = SDL_CreateRenderer(win, NULL);
  float x = 300, y = 300;
  int run = 1;
  while (run) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
      if (e.type == SDL_EVENT_QUIT) run = 0;
      if (e.type == SDL_EVENT_FINGER_DOWN || e.type == SDL_EVENT_FINGER_MOTION) {
        int w, h;
        SDL_GetRenderOutputSize(ren, &w, &h);
        x = e.tfinger.x * w;
        y = e.tfinger.y * h;
      }
    }
    SDL_SetRenderDrawColor(ren, 20, 30, 90, 255);
    SDL_RenderClear(ren);
    SDL_SetRenderDrawColor(ren, 255, 200, 0, 255);
    SDL_FRect r = { x - 60, y - 60, 120, 120 };
    SDL_RenderFillRect(ren, &r);
    SDL_RenderPresent(ren);
    SDL_Delay(16);
  }
  SDL_DestroyRenderer(ren);
  SDL_DestroyWindow(win);
  SDL_Quit();
  return 0;
}
