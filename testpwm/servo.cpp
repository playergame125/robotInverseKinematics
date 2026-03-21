#include <fstream>
#include <iostream>
#include <string>
#include <unistd.h>
 
const std::string PWM = "/sys/class/pwm/pwmchip3/pwm0/";
 
void pwmWrite(const std::string& file, const std::string& value) {
    std::ofstream f(PWM + file);
    f << value;
}
 
// converte angolo (0-160) in duty cycle
int angleToDuty(int angle) {
    // 0°   → 500000
    // 160° → 2500000
    return 500000 + (angle * (2500000 - 500000) / 160);
}
 
void setAngle(int angle) {
    pwmWrite("duty_cycle", std::to_string(angleToDuty(angle)));
}
 
int main() {
    // setup iniziale
    pwmWrite("period",     "20000000");
    pwmWrite("polarity",   "inverse");
    pwmWrite("enable",     "1");
 
    // test: vai a 0°, 80°, 160° con pausa
    std::cout << "0 gradi\n";
    setAngle(0);
    sleep(2);
 
    std::cout << "80 gradi\n";
    setAngle(80);
    sleep(2);
 
    std::cout << "160 gradi\n";
    setAngle(180);
    sleep(2);
 
    // loop interattivo
    while (true) {
        int angle;
        std::cout << "Inserisci angolo (0-160): ";
        std::cin >> angle;
        if (angle < 0) angle = 0;
        if (angle > 180) angle = 180;
        setAngle(angle);
    }
}
