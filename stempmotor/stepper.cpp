
#include <gpiod.h>
#include <iostream>
#include <unistd.h>
#include <cmath>
 
static const unsigned int PINS[4] = {11, 12, 4, 7};
 
// half-step: più stabile
static const int STEPS[8][4] = {
    {1, 0, 0, 0},
    {1, 1, 0, 0},
    {0, 1, 0, 0},
    {0, 1, 1, 0},
    {0, 0, 1, 0},
    {0, 0, 1, 1},
    {0, 0, 0, 1},
    {1, 0, 0, 1},
};
 
static const int STEPS_PER_REV = 4096;
 
struct Stepper {
    gpiod_chip* chip;
    gpiod_line_request* request;
    int currentStep = 0;
 
    Stepper() {
        chip = gpiod_chip_open("/dev/gpiochip3");
 
        gpiod_line_settings* settings = gpiod_line_settings_new();
        gpiod_line_settings_set_direction(settings, GPIOD_LINE_DIRECTION_OUTPUT);
 
        gpiod_line_config* config = gpiod_line_config_new();
        gpiod_line_config_add_line_settings(config, PINS, 4, settings);
 
        request = gpiod_chip_request_lines(chip, nullptr, config);
 
        gpiod_line_settings_free(settings);
        gpiod_line_config_free(config);
    }
 
    ~Stepper() {
        for (int i = 0; i < 4; i++)
            gpiod_line_request_set_value(request, PINS[i], GPIOD_LINE_VALUE_INACTIVE);
        gpiod_line_request_release(request);
        gpiod_chip_close(chip);
    }
 
    void step(int stepIndex) {
        gpiod_line_value values[4];
        for (int i = 0; i < 4; i++)
            values[i] = STEPS[stepIndex][i] ? GPIOD_LINE_VALUE_ACTIVE : GPIOD_LINE_VALUE_INACTIVE;
        gpiod_line_request_set_values_subset(request, 4, PINS, values);
    }
 
    void rotateDegrees(float degrees, int delayUs = 1000) {
        int totalSteps = (int)(fabs(degrees) * STEPS_PER_REV / 360.0);
        int dir = (degrees > 0) ? 1 : -1;
 
        for (int i = 0; i < totalSteps; i++) {
            currentStep = (currentStep + dir + 8) % 8;
            step(currentStep);
            usleep(delayUs);
        }
    }
};
 
int main() {
    Stepper motor;
 
    std::cout << "90 gradi orario\n";
    motor.rotateDegrees(90);
    sleep(1);
 
    std::cout << "90 gradi antiorario\n";
    motor.rotateDegrees(-90);
    sleep(1);
 
    while (true) {
        float degrees;
        std::cout << "Inserisci gradi (positivo=orario, negativo=antiorario): ";
        std::cin >> degrees;
        motor.rotateDegrees(degrees);
    }
}
 
