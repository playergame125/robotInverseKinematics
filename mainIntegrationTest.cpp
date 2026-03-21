#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "object.h"
#include <iostream>
#include <cmath>
#include <unistd.h>
#include <fstream>


//global position of the mouse
float mouseX=0;
float mouseY=0;
SDL_FRect targetMouse{mouseX,mouseY,20,20};
motor motor1,motor2;
arm arm1,arm2;
float lastAnglem1,lastAnglem2;// store the last update angle
const std::string PWM = "/sys/class/pwm/pwmchip3/pwm0/";// indica dove si trova il pwm hardware(pin 24 chip 3)
int indici[6] = {
    0, 1, 2,  // primo triangolo
    1, 2, 3   // secondo triangolo
};

// converte angolo (0-180) in duty cycle
int angleToDuty(int angle) {
    return (int)(500000.0 + (angle * (2500000.0 - 500000.0) / 180.0));
}
//
void setAngle(int angle) {
    pwmWrite("duty_cycle", std::to_string(angleToDuty(angle)));
}
//
void pwmWrite(const std::string& file, const std::string& value) {
    std::ofstream f(PWM + file);
    f << value;
}
 

void calculateMotor1(motor *mt){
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

    // printf("pivot point:x=%i-y=%i \n",mt->pivotPoint[0],mt->pivotPoint[1]);



    //  printf("punto 1:x=%f-y=%f \n",mt->vertici[0].position.x,mt->vertici[0].position.y);
    //  printf("punto 2:x=%f-y=%f \n",mt->vertici[1].position.x,mt->vertici[1].position.y);
    //  printf("punto 3:x=%f-y=%f \n",mt->vertici[2].position.x,mt->vertici[2].position.y);
    //  printf("punto 4:x=%f-y=%f \n",mt->vertici[3].position.x,mt->vertici[3].position.y);
    
}
// converte angolo (0-180) in duty cycle
int angleToDuty(int angle) {
    return (int)(500000.0 + (angle * (2500000.0 - 500000.0) / 180.0));
}

//
void updateMotor1(motor *mt){
    
}



float RadiansToDegree(float angle){
    return angle*(180 /M_PI);
}
float DegreeToRadians(float angle){
    return angle*(M_PI /180);
}

//init arm testing only
void calculateArm1(arm *rm){
    rm->sizeX=100;
    rm->sizeY=100;
    rm->length=100;
    rm->base=&motor1;
    
}
//update arm testing only
void updateArm1(arm *rm){
    rm->posX=rm->base->pivotPoint[0]+(cos(rm->base->current_angle)*rm->length);
    rm->posY=rm->base->pivotPoint[1]-(sin(rm->base->current_angle)*rm->length);
    
}

//---------------------------------------------//

//init arm testing only
void calculateArm2(arm *rm){
    rm->sizeX=100;
    rm->sizeY=100;
    rm->length=100;
    rm->base=&motor2;
    
}
//update arm testing only
void updateArm2(arm *rm){
    rm->posX=rm->base->pivotPoint[0]+(cos(rm->base->current_angle)*rm->length);
    rm->posY=rm->base->pivotPoint[1]-(sin(rm->base->current_angle)*rm->length);
    
}

void calculateMotor2(motor *mt){
    //vertice 1=alto sinistra
    mt->vertici[0].position.x=arm1.posX-(mt->size/2);
    mt->vertici[0].position.y=arm1.posY-(mt->size/2);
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
    mt->pivotPoint[0]=arm1.posX;
    mt->pivotPoint[1]=arm1.posY;
    printf("pivot point:x=%i-y=%i \n",mt->pivotPoint[0],mt->pivotPoint[1]);



     printf("punto 1:x=%f-y=%f \n",mt->vertici[0].position.x,mt->vertici[0].position.y);
     printf("punto 2:x=%f-y=%f \n",mt->vertici[1].position.x,mt->vertici[1].position.y);
     printf("punto 3:x=%f-y=%f \n",mt->vertici[2].position.x,mt->vertici[2].position.y);
     printf("punto 4:x=%f-y=%f \n",mt->vertici[3].position.x,mt->vertici[3].position.y);
    
}
//----------------------------------------//


//---------------------------------------//
float clamp(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}
//fatto da claude da verificare se funziona bene
void solveIK(float targetX, float targetY) {
    const float MIN_ANGLE = 20.0f * (M_PI / 180.0f);
    const float MAX_ANGLE = 160.0f * (M_PI / 180.0f);
    float l1 = arm1.length;
    float l2 = arm2.length;

    float dx = targetX - motor1.pivotPoint[0];
    float dy = -(targetY - motor1.pivotPoint[1]);

    float dist = sqrt(dx*dx + dy*dy);
    float maxDist = l1 + l2;
    if (dist > maxDist) dist = maxDist;

    float cosTheta2 = (dist*dist - l1*l1 - l2*l2) / (2 * l1 * l2);
    cosTheta2 = fmax(-1.0f, fmin(1.0f, cosTheta2));

    // usa sempre elbow up, theta2 sempre negativo
    float theta2 = -acos(cosTheta2);

    float k1 = l1 + l2 * cos(theta2);
    float k2 = l2 * sin(theta2);
    float theta1 = atan2(dy, dx) - atan2(k2, k1);

    while (theta1 < 0) theta1 += 2 * M_PI;
    while (theta1 > 2 * M_PI) theta1 -= 2 * M_PI;

    theta1 = fmax(MIN_ANGLE, fmin(MAX_ANGLE, theta1));

    motor1.current_angle = theta1;
    motor2.current_angle = theta1 + theta2;
}
//---------------------------------------//

void initServo(){
    pwmWrite("period",   "20000000");
    pwmWrite("polarity", "inverse");
    pwmWrite("enable",   "1");
}

//returns radiant value from 4 points
float calculateAngle(int x1,int x2,int y1,int y2){
    return atan2(y1-y2,x1-x2);
}

void init(){
    calculateMotor1(&motor1);
    calculateArm1(&arm1);
    calculateMotor2(&motor2);
    calculateArm2(&arm2);
    initServo();
}


void calculate(){
    SDL_GetMouseState(&mouseX,&mouseY);
    targetMouse.x=mouseX;
    targetMouse.y=mouseY;
    //calculate motor angle to mouse test only
    //motor1.current_angle=calculateAngle(arm1.base->pivotPoint[0],mouseX,arm1.base->pivotPoint[1],mouseY);
    //calculate motor angle to mouse test only
    //motor2.current_angle=calculateAngle(arm2.base->pivotPoint[0],mouseX,arm2.base->pivotPoint[1],mouseY);
    solveIK(mouseX, mouseY);

    

    updateArm1(&arm1);
    //calculate second motor position
    calculateMotor2(&motor2);
    //calculate second arm position
    updateArm2(&arm2);
    
    setAngle(DegreeToRadians(arm1.base->current_angle));


    
    std::cout<< "degree:"<<arm1.base->current_angle<<" |radiant="<<RadiansToDegree(arm1.base->current_angle)<<std::endl;
    std::cout<< "sin:"<<sin(RadiansToDegree(arm1.base->current_angle))<<" |cos="<<cos(RadiansToDegree(arm1.base->current_angle))<<std::endl;
    std::cout<< "posX:"<<arm1.posX<<"PivotX:"<<arm1.base->pivotPoint[0] <<" |posY="<<arm1.posY <<"PivotY:"<<arm1.base->pivotPoint[1]<<std::endl;
}
//get the current angle of every motor
void GetReality(){
    //read the real angle of the motors;
    //motor1.realAngle=
    //-----------//
    //motor2.realAngle=
    //----------//
    
}

void render(SDL_Renderer *renderer){
    SDL_SetRenderDrawColor(renderer,255,255,255,255);
    SDL_RenderClear(renderer);
    // take in input the mouse position and draw the color
    SDL_SetRenderDrawColor(renderer,0,0,255,255);
    
    SDL_RenderFillRect(renderer,&targetMouse);
    //
    SDL_RenderGeometry(renderer,NULL,motor1.vertici,4,indici,6);
    SDL_RenderGeometry(renderer,NULL,motor2.vertici,4,indici,6);
    SDL_SetRenderDrawColor(renderer,0,255,0,255);
    //
    //SDL_RenderLine(renderer,motor1.pivotPoint[0],motor1.pivotPoint[1],mouseX,mouseY);
    //render arm1
    SDL_RenderLine(renderer,arm1.base->pivotPoint[0],arm1.base->pivotPoint[1],arm1.posX,arm1.posY);
    //render arm2
    SDL_RenderLine(renderer,arm2.base->pivotPoint[0],arm2.base->pivotPoint[1],arm2.posX,arm2.posY);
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
