#include <SDL2/SDL.h>
#include <SDL2/SDL_gamecontroller.h>
#include <SDL2/SDL_stdinc.h>
#include <boost/asio.hpp>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <string>



namespace asio = boost::asio;

static uint8_t encode_axis(Sint16 value)
{
    return static_cast<uint8_t>(value / 4096) & 0x0F;
}


int main() {

    const std::string port_name = "/dev/ttyACM0"; // Use "COM3" on Windows
    const unsigned int baud_rate = 115200;
        asio::io_context io;
        asio::serial_port serial(io);
    try {

        // Open and configure the serial port (8N1, no flow control)
        serial.open(port_name);
        serial.set_option(asio::serial_port_base::baud_rate(baud_rate));
        serial.set_option(asio::serial_port_base::character_size(8));
        serial.set_option(asio::serial_port_base::parity(asio::serial_port_base::parity::none));
        serial.set_option(asio::serial_port_base::stop_bits(asio::serial_port_base::stop_bits::one));
        serial.set_option(asio::serial_port_base::flow_control(asio::serial_port_base::flow_control::none));
    } catch (const boost::system::system_error& e) {
        std::cerr << "Serial error: " << e.what() << '\n';
        return 1;
    }
    // Enable extended HIDAPI reports for PS4 over Bluetooth (rumble, gyro, LED)
    SDL_SetHint(SDL_HINT_NO_SIGNAL_HANDLERS, "1");
    SDL_SetHint(SDL_HINT_JOYSTICK_HIDAPI_PS4_RUMBLE, "1");

    if (SDL_Init(SDL_INIT_GAMECONTROLLER | SDL_INIT_SENSOR) < 0) {
        std::printf("SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }

    SDL_GameController* pad = nullptr;
    for (int i = 0; i < SDL_NumJoysticks(); ++i) {
        if (SDL_IsGameController(i)) {
            pad = SDL_GameControllerOpen(i);
            if (pad) {
                std::printf("Opened: %s\n", SDL_GameControllerName(pad));
                break;
            }
        }
    }

    if (!pad) {
        std::printf("No compatible controller found.\n");
        SDL_Quit();
        return 1;
    }

    // Enable gyroscope & accelerometer (SDL 2.0.14+)
    if (SDL_GameControllerHasSensor(pad, SDL_SENSOR_GYRO)) {
        SDL_GameControllerSetSensorEnabled(pad, SDL_SENSOR_GYRO, SDL_TRUE);
    }
    if (SDL_GameControllerHasSensor(pad, SDL_SENSOR_ACCEL)) {
        SDL_GameControllerSetSensorEnabled(pad, SDL_SENSOR_ACCEL, SDL_TRUE);
    }

    // Set lightbar color (R, G, B)
    SDL_GameControllerSetLED(pad, 0, 128, 255);

    bool running = true;
    SDL_Event e;
    const int DEADZONE = 8000;

    while (running) {
        while (SDL_PollEvent(&e)) {
            switch (e.type) {
                case SDL_QUIT:
                    running = false;
                    break;

                case SDL_CONTROLLERBUTTONDOWN:
                    // Cross = A, Circle = B, Square = X, Triangle = Y
                    std::printf("Button down: %s\n",
                        SDL_GameControllerGetStringForButton(
                            static_cast<SDL_GameControllerButton>(e.cbutton.button)));
                    if (e.cbutton.button == SDL_CONTROLLER_BUTTON_START) {
                        running = false; // Press Options to exit
                    }
                    break;

                case SDL_CONTROLLERAXISMOTION:
                {
                    const Sint16 x = SDL_GameControllerGetAxis(
                        pad, SDL_CONTROLLER_AXIS_LEFTX);
                    const Sint16 y = SDL_GameControllerGetAxis(
                        pad, SDL_CONTROLLER_AXIS_LEFTY);

                    if (std::abs(x) > DEADZONE) {
                        if (x > 0) {
                            std::printf("move left\n");
                        } else {
                            std::printf("move right\n");
                        }
                    }
                    if (std::abs(y) > DEADZONE) {
                        if (y > 0) {
                            std::printf("move down\n");
                        } else {
                            std::printf("move up\n");
                        }
                    }

                    const uint8_t payload = static_cast<uint8_t>((encode_axis(x) << 4) | encode_axis(y));

                    boost::system::error_code ec;
                    do {
                        asio::write(serial, asio::buffer(&payload, sizeof(payload)), ec);
                    } while (ec == asio::error::interrupted);

                    if (ec) {
                        std::cerr << "Serial write error: " << ec.message() << '\n';
                        running = false;
                        break;
                    }

                    std::printf("Joystick payload: 0x%02X\n",
                        static_cast<unsigned>(payload)); 
                }
        }
        }
        SDL_Delay(10);
    }

    SDL_GameControllerClose(pad);
    SDL_Quit();
    return 0;
}
