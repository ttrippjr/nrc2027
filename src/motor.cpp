#include "motor.h"

void Motor::motor_setup(){
    /**
     * @brief Moves and releases the motor in order for the motor to actually be able to move later on.
     */
    m_motor->run(FORWARD);
    m_motor->run(RELEASE);
}

void Motor::begin(Adafruit_MotorShield &AFMS, int port){
    /**
     * @brief Instantiates the Motor object and makes sure the motor can be interacted with and work properly
     * @param AFMS Reference to a pre-existing Adafruit_MotorShield object in order to recieve the pointer to a Adafruit_DCMotor Object
     * @param port Port on the MotorShield that the Motor Object will communicate with
     */
    m_motor = AFMS.getMotor(port);
    
    motor_setup();
    Serial.println("motor initeted!");

    setSpeed(0);
}

void Motor::setSpeed(uint16_t speed){
    m_motor->setSpeed(speed);
}

void Motor::forward(){
    /**
     * @brief Makes the motor go forward
     */
    m_motor->run(FORWARD);
}
void Motor::backward(){
    /**
     * @brief Makes the motor go backward
     */
    m_motor->run(BACKWARD);
}
void Motor::stop(){
    /**
     * @brief Makes the motor stop
     */
    m_motor->run(RELEASE);
}