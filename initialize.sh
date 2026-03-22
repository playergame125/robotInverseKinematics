sudo sh -c "echo 0 > /sys/class/pwm/pwmchip3/export" 2>/dev/null
sudo sh -c "echo 0 > /sys/class/pwm/pwmchip3/pwm0/enable"
sudo sh -c "echo 20000000 > /sys/class/pwm/pwmchip3/pwm0/period"
sudo sh -c "echo 1500000 > /sys/class/pwm/pwmchip3/pwm0/duty_cycle"
sudo sh -c "echo 1 > /sys/class/pwm/pwmchip3/pwm0/enable"
echo "PWM inizializzato!"
