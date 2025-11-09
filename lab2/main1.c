
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "DIO.h"
#include "MyRio.h"

#define LoopDuration    60  

#define BLINK_PERIOD_MS 500  

int main1(int argc, char **argv)
{
    NiFpga_Status status;
    NiFpga_Bool ledState = NiFpga_False;  // Current LED state (starts OFF)

    MyRio_Dio B7;  // DIO channel B7 structure

    time_t currentTime;
    time_t finalTime;
    time_t lastToggleTime;

    B7.dir = DIOB_70DIR;  // Direction register for DIO B7
    B7.out = DIOB_70OUT;  // Output register for DIO B7  
    B7.in = DIOB_70IN;    // Input register for DIO B7
    B7.bit = 7;           // Use bit 7 (pin 7) as specified

    /*
     * Open the myRIO NiFpga Session.
     * This function MUST be called before all other functions. After this call
     * is complete the myRIO target will be ready to be used.
     */
    status = MyRio_Open();
    if (MyRio_IsNotSuccess(status))
    {
        return status;
    }

    Dio_WriteBit(&B7, ledState);

    time(&currentTime);
    finalTime = currentTime + LoopDuration;
    lastToggleTime = currentTime;

    while (currentTime < finalTime)
    {
        time(&currentTime);

        if ((currentTime - lastToggleTime) >= (BLINK_PERIOD_MS / 1000.0))
        {
    
            ledState = !ledState;
            
            Dio_WriteBit(&B7, ledState);
        
            lastToggleTime = currentTime;
        }
        
        usleep(1000);  // 1ms delay
    }

    status = MyRio_Close();

    return status;
}