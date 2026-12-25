this system controls a basic pan-tilt bracket. the way it functions is 2 servos control horizontal and vertical movement

this 3d movement can be used for many applications such as: a security camera, camer gyro, laser pointer, etc

Both servo PWM outputs start at a 50 Hz period with a 2 ms high pulse:
- TIM2_CH1 on PA0 (horizontal)
- TIM3_CH2 on PA7 (vertical)

the user comunicates with the system over a usart terminal. By using the WASD keys you can control the pitch and yaw of the device.
pressing the blue button on PC13 toggles an automatic horizontal scanning pattern
from 500 us to 2000 us and back, Press the button again to stop scanning. The button interrupt only changes the scan state; the
horizontal task performs the PWM updates.

comunication is done in a seperate task while pitch and yaw both have there own tasks.