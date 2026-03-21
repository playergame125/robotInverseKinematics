
#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>
 
const std::string PWM = "/sys/class/pwm/pwmchip3/pwm0/";
 
void pwmWrite(const std::string& file, const std::string& value) {
    std::ofstream f(PWM + file);
    f << value;
}
 
// converte angolo (0-180) in duty cycle
int angleToDuty(int angle) {
    return (int)(500000.0 + (angle * (2500000.0 - 500000.0) / 180.0));
}
 
void setAngle(int angle) {
    pwmWrite("duty_cycle", std::to_string(angleToDuty(angle)));
}
  
int main() {
    // setup iniziale
    pwmWrite("period",   "20000000");
    pwmWrite("polarity", "inverse");
    pwmWrite("enable",   "1");
 
    // test: vai a 0°, 90°, 180° con pausa
    std::cout << "0 gradi\n";
    setAngle(0);
    sleep(2);
 
    std::cout << "90 gradi\n";
    setAngle(90);
    sleep(2);
 
    std::cout << "180 gradi\n";
    setAngle(180);
    sleep(2);
 
    // loop interattivo
    while (true) {
        int angle;
        std::cout << "Inserisci angolo (0-180): ";
        std::cin >> angle;
        if (angle < 0)   angle = 0;
        if (angle > 180) angle = 180;
        setAngle(angle);
    }
}
 
