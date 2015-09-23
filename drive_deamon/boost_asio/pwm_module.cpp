/* 
 * File:   pwm_module.cpp
 * Author: lemz
 * 
 * Created on September 23, 2015, 3:13 PM
 */

#include "pwm_module.h"

pwm_module::pwm_module(motors_pinout p) : pins(p) {
    
    motors[front_left].pinout = &(p.motors[front_left]);
    motors[front_right].pinout = &(p.motors[front_right]);
    motors[rear_left].pinout = &(p.motors[rear_left]);
    motors[rear_right].pinout = &(p.motors[rear_right]);
        
}



pwm_module::pwm_module(const pwm_module& orig) {
}

pwm_module::~pwm_module() {
}

void pwm_module::poll()
{
    
    struct timeval tv;
    gettimeofday(&tv,NULL);
    
    for (int i =0; i < 4 ; i++)
    {
        bool on_off = motors[i].pwm.get_value(tv);
    
        
        bool p1,p2;
    
        p1 = on_off && motors[i].reverse;
        p2 = on_off && !motors[i].reverse;
        
        
        
        
    }
    
    usleep(1);

}


void pwm_module::loop()
{
    while (1)
    {
        this->poll();
    }
}

void pwm_module::start (void)
{
    thr = new boost::thread(boost::bind(&pwm_module::loop, this));
}