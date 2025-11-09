/*
 * Copyright (c) 2015,
 * National Instruments Corporation.
 * All rights reserved.
 */

#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include <pthread.h>
#include "DIO.h"
#include "MyRio.h"

#define LoopDuration    60  

#define BLINK_PERIOD_MS 500 

MyRio_Dio B5; 

void* ledBlinkThread(void* arg)
{
    NiFpga_Bool ledState = NiFpga_False;
    struct timespec sleepTime;
    
    sleepTime.tv_sec = 0;
    sleepTime.tv_nsec = 200000000.0;

    Dio_WriteBit(&B5, ledState);
    
    /* Thread main loop */
    while (1)
    {
        ledState = !ledState;
        
        Dio_WriteBit(&B5, ledState);

        nanosleep(&sleepTime, NULL);
    }
    
    Dio_WriteBit(&B5, NiFpga_False);
    return NULL;
}

int main(int argc, char **argv)
{
    NiFpga_Status status;
    pthread_t ledThread;

    B5.dir = DIOB_70DIR;  
    B5.out = DIOB_70OUT;  
    B5.in = DIOB_70IN;    
    B5.bit = 5;          

    status = MyRio_Open();
    //Create the LED blinking thread
    pthread_create(&ledThread, NULL, ledBlinkThread, NULL);
    pthread_join(ledThread, NULL);

    status = MyRio_Close();

    return status;
}
