/* 
 * File:   pwm_module.h
 * Author: lemz
 *
 * Created on September 23, 2015, 3:13 PM
 */

#ifndef PWM_MODULE_H
#define	PWM_MODULE_H

#include <vector>
#include <map>
#include <boost/thread.hpp>
#include <stdio.h>

#include "presets.h"

#include <sys/time.h>
#include <bcm2835.h>


struct pwm_motor 
{
    
    int pwm_promille;
    
    unsigned quant_usecs_size =100;

    bool get_value (struct timeval current_time)
    {
        if (!on)
        {
            last_updated=current_time;
            last_value =0;
		on = 1;
            return last_value;
        }
        
        unsigned int usecs = (current_time.tv_sec - last_updated.tv_sec) * 1000000 + (current_time.tv_usec - last_updated.tv_usec);
        
        if (last_value)
            ppm =+ usecs * abs(1000-pwm_promille);
        else
            ppm -= usecs * abs(pwm_promille);
 	printf ("%d\n",ppm);       
        last_value = (ppm < 0);
        last_updated = current_time;
        
        return last_value;
    }
    
     void disable (void)
    {
        this->on = 0;
    }
    
    
private:
    
    struct timeval last_updated;
    bool on = 0;
    int ppm =0 ;
    bool last_value = 0;
    
};

struct motor
{
    pwm_motor pwm;
    motor_pinout * pinout = NULL;
    bool reverse = 0;
    
};





class pwm_module {
public:
    pwm_module(motors_pinout);
    pwm_module(const pwm_module& orig);
    virtual ~pwm_module();
    
    void loop (void);
    void start (void);
    
    void init (void);
    void deinit (void);
    
    void poll(void);
    
    void set_pwm (motor_side_t,int promile);
    void set_pwm (int * promile,unsigned int count );
    
    
    motor motors [4];
    
private:
    motors_pinout pins;
    
    boost::thread* thr;

    void gpio_init(void);
    void gpio_deinit (void);
    
};

#endif	/* PWM_MODULE_H */

