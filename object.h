struct motor
{
    float current_angle=0;
    SDL_Vertex vertici[4];
    int size=30;
    int maxAngle;
    int pivotPoint[2]={0,0};
    float realAngle;
    void initialize(){
        /*insert code to read from encoder the degree of servo*/
        //current_angle=valoreEncoder


    }
};
struct arm{
    motor *base;
    float posX;
    float posY;
    float sizeX;
    float sizeY;
    float length;
    SDL_Vertex vertici[4];
};