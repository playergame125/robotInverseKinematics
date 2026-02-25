struct motor
{
    float current_angle=100;
    SDL_Vertex vertici[4];
    int size=30;
    int pivotPoint[2]={0,0};
    void initialize(){
        /*insert code to read from encoder the degree of servo*/

    }
};
struct arm{
    motor *base;
    int posX;
    int posY;
    float sizeX;
    float sizeY;
};