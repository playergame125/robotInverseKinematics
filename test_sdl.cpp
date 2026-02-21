#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);
SDL_Log("Video driver: %s", SDL_GetCurrentVideoDriver());

    SDL_Window* win = SDL_CreateWindow("Test", 800, 600, 0);
    SDL_Renderer* ren = SDL_CreateRenderer(win, NULL);

    bool running = true;  // <-- bool standard C++
    SDL_Event e;
	float mouse_x,mouse_y;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) running = false;
        }
SDL_GetMouseState(&mouse_x, &mouse_y);
        SDL_SetRenderDrawColor(ren, 30, 30, 80, 255);
        SDL_RenderClear(ren);

        SDL_SetRenderDrawColor(ren, 255, 100, 0, 255);
        SDL_FRect rect = {mouse_x, mouse_y, 200, 150};
        SDL_RenderFillRect(ren, &rect);

        SDL_RenderPresent(ren);
    }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
