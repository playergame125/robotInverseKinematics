#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "object.h"
#include <iostream>

//global position of the mouse
float mouseX=0;
float mouseY=0;
SDL_FRect targetMouse{mouseX,mouseY,20,20};
motor motor1,motor2;
int indici[6] = {
    0, 1, 2,  // primo triangolo
    1, 2, 3   // secondo triangolo
};
void calculateMotor(motor *mt){
    //vertice 1=alto sinistra
    mt->vertici[0].position.x=400;
    mt->vertici[0].position.y=400;
    mt->vertici[0].color.r=255;
    mt->vertici[0].color.g=0;
    mt->vertici[0].color.b=0;
    mt->vertici[0].color.a=255;

    //vertici 2=alto destra
    mt->vertici[1].position.x=mt->vertici[0].position.x+mt->size;
    mt->vertici[1].position.y=mt->vertici[0].position.y;
    mt->vertici[1].color.r=255;
    mt->vertici[1].color.g=0;
    mt->vertici[1].color.b=0;
    mt->vertici[1].color.a=255;

    //vertici 3=basso sinistra
    mt->vertici[2].position.x=mt->vertici[0].position.x;
    mt->vertici[2].position.y=mt->vertici[0].position.y+mt->size;
    mt->vertici[2].color.r=255;
    mt->vertici[2].color.g=0;
    mt->vertici[2].color.b=0;
    mt->vertici[2].color.a=255;

    //vertici 4=basso destra
    mt->vertici[3].position.x=mt->vertici[1].position.x;
    mt->vertici[3].position.y=mt->vertici[1].position.y+mt->size;
    mt->vertici[3].color.r=255;
    mt->vertici[3].color.g=0;
    mt->vertici[3].color.b=0;
    mt->vertici[3].color.a=255;
    mt->pivotPoint[0]=mt->vertici[0].position.x+(mt->size/2);
    mt->pivotPoint[1]=mt->vertici[0].position.y+(mt->size/2);
    printf("pivot point:x=%i-y=%i \n",mt->pivotPoint[0],mt->pivotPoint[1]);



     printf("punto 1:x=%f-y=%f \n",mt->vertici[0].position.x,mt->vertici[0].position.y);
     printf("punto 2:x=%f-y=%f \n",mt->vertici[1].position.x,mt->vertici[1].position.y);
     printf("punto 3:x=%f-y=%f \n",mt->vertici[2].position.x,mt->vertici[2].position.y);
     printf("punto 4:x=%f-y=%f \n",mt->vertici[3].position.x,mt->vertici[3].position.y);
    
}


void init(){
    calculateMotor(&motor1);
    
}

void calculate(){
    SDL_GetMouseState(&mouseX,&mouseY);
    targetMouse.x=mouseX;
    targetMouse.y=mouseY;
}
void render(SDL_Renderer *renderer){
    SDL_SetRenderDrawColor(renderer,255,255,255,255);
    SDL_RenderClear(renderer);
    // take in input the mouse position and draw the color
    SDL_SetRenderDrawColor(renderer,0,0,255,255);
    
    SDL_RenderFillRect(renderer,&targetMouse);
    //
    SDL_RenderGeometry(renderer,NULL,motor1.vertici,4,indici,6);
    SDL_SetRenderDrawColor(renderer,0,255,0,255);
    SDL_RenderLine(renderer,motor1.pivotPoint[0],motor1.pivotPoint[1],mouseX,mouseY);
    SDL_RenderPresent(renderer);
}

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS);
SDL_Log("Video driver: %s", SDL_GetCurrentVideoDriver());

    SDL_Window* win = SDL_CreateWindow("Test", 800, 600, 0);
    SDL_Renderer* ren = SDL_CreateRenderer(win, NULL);

    bool running = true;  // <-- bool standard C++
    SDL_Event e;
	float mouse_x,mouse_y;
    init();

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_EVENT_QUIT) running = false;
        }
        calculate();
        render(ren);
     }

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
