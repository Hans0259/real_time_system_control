//Lab8-2 Robert 
/*******************************
 * Create this project using myRIO template. run this project in eclpise.
 * Run the user application (lab8_us_app) program/porject in another case of
 eclipse(Create two run configurations will be a convenient way) OR, run the user application
 in an SSH terminal.
 *
 ******************************************/
/******************************************
 * freq of PWM for servo: 20ms-->50Hz, ie. Fpwm=50Hz
 * since Fpwm=Fclk/(N(X+1))   Fclk=40MHz , N--clock selector, X--the CounterMax ----personailty.pdf
 * so N(X+1)=Fclk/Fpwm=40,000,000/50=800,000
 * if N=32   (N can be 1, 2, 4, 8, 16, 32 or 64), X+1=800,000/32=25,000, which is less than 65536, the max that the counter can hold-->OK.
 * therefore, can use: N=32, X=24999 to get PWM at period of 20ms
 *
 * Since the servo's left most and the right most position are at 0.2 and 2 ms(note, that is the 1/100 and 1/10 of 20ms)
 * Assuming use non inverted PWM:
 * the counterCompare values to produce pulse width of 0.2ms and 2ms are: 250 and 2500 (or more likely: 249 or 2499) respectively.
 * If user input pulse width value in ms, the counterCompare value should be:
 * counterCompare=25000*input_ms/20 -1
 *
 * If user input the desired servo position value in Degree (0 to 180 deg),
 * the relationship between the input_deg(0 to 180 deg) and pulsewidth in ms (0.2 to 2ms) will be:  (lab determines 0.2ms, instead of 0ms,  sets servo to 0 deg)
 *  pulsewidth_ms=input_deg*1.8/180 +0.2
 *  therefore, using the desired degree,  the counterCompare value should be calculated as:
 *  counterCompare=25000*pulsewidth_ms/20 -1=25000*(input_deg*1.8/180 +0.2)/20 -1 =1250*(input_deg*1.8/180 +0.2) -1 = 12.5*input_deg+249
 *
 *========================================================================================
 *========================================================================================
 *However, the lab manual requries to use CS of 16, instead of 32. This means: N=16, so X=49999, to get  get PWM at period of 20ms.
 * therefore, Assuming use non inverted PWM:
 * the counterCompare values to produce pulse width of 0.2ms and 2ms are: 500 and 5000 (or more likely: 499 or 4999) respectively.
 * If user input pulse width value in ms, the counterCompare value should be:
 * counterCompare=50000*input_ms/20 -1
 *
 * If user input the desired servo position value in Degree (0 to 180 deg),
 * the relationship between the input_deg(0 to 180 deg) and pulsewidth in ms (0.2 to 2ms) will be:
 * pulsewidth_ms=input_deg*1.8/180 +0.2
 * therefore, using the desired degree,  the counterCompare value should be calculated as:
 * counterCompare=50000*pulsewidth_ms/20 -1=50000*(input_deg*1.8/180 +0.2)/20 -1 =2500*(input_deg*1.8/180 +0.2) -1 = 25*input_deg+499
 *
 * if assume 0-2ms corresponds to 0 to 180 deg, then: pulsewidth_ms=input_deg*2/180=input_deg/90
 * therefore, using the desired degree,  the counterCompare value should be calculated as:
 * counterCompare=50000*pulsewidth_ms/20 -1=50000*(input_deg/90)/20 -1 =2500*(input_deg/90) -1 = 250*input_deg/9-1
 ******************************************/
#include <stdio.h>
#include "MyRio.h"
#include "PWM.h"
#include <time.h>

#include <fcntl.h>   // for open() close()
#include <sys/stat.h>    //for mkfifo()
#include <sys/types.h>   //for mkfifo()
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define PWM_CS Pwm_16x  // Pwm_32x  //clock select can not simply be "32" or 16.
#define PWM_MAX 49999   //24999   //the counterMAX

#define MAX_BUF 1024

int main(int argc, char **argv)
{
    NiFpga_Status status;
    extern NiFpga_Session myrio_session;

    /* PWM Setup*/
    MyRio_Pwm pwmA0;


    float servoPos=0;   //need to be declared as float, can not be double. If declared as double, scanf can not get it by %f.

    uint8_t selectReg;

    uint16_t pwm_comp;
    //uint16_t read_comp;

    //for creating FIFO


    int Quit=0;

     key_t key = 1234;
     int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
     char *shared_mem = (char*)shmat(shmid,NULL,O);

    // Open the myRIO NiFpga Session.
    status = MyRio_Open();
    if (MyRio_IsNotSuccess(status))
    {
    	return status;
    }

    pwmA0.cnfg = PWMA_0CNFG;
    pwmA0.cs = PWMA_0CS;
    pwmA0.max = PWMA_0MAX;
    pwmA0.cmp = PWMA_0CMP;
    pwmA0.cntr = PWMA_0CNTR;

    Pwm_Configure(&pwmA0, Pwm_Invert | Pwm_Mode, Pwm_NotInverted | Pwm_Enabled);
    Pwm_ClockSelect(&pwmA0, PWM_CS);
    Pwm_CounterMaximum(&pwmA0, PWM_MAX);
    Pwm_CounterCompare(&pwmA0, 0);  //set as 0 first

    status = NiFpga_ReadU8(myrio_session, SYSSELECTA, &selectReg);
    
    selectReg = selectReg | (1 << 2);

    status = NiFpga_WriteU8(myrio_session, SYSSELECTA, selectReg);
    

    printf("waiting to read from shared memory for new desired servo position (Deg)\n");

    char last_val[100] = "";   //let it be blocked here!!!
        	 	         //without O_NONBLOCK flag, open(, O_RDONLY) will be blocked till there is something written in fifo by another program!

    //fd = open(myfifo, O_RDONLY |O_NONBLOCK );   //need the NONBLOCK flag, otherwise, will stuck here!
    //printf("opended fifo? fd: %d\n", fd);

    while (Quit == 0 ){

    	read(fd, buf, MAX_BUF);

    	if  ((strcmp(shared_mem, last_val)!=0) ){
    		strcpy(last_val, shared_mem);

    		if (strcmp(shared_mem,"q")==0) {
    			Quit = 1;
    		} else {
    			servoPos = atof(shared_mem);
    			if (servoPos<=180 && servoPos>=0) {
    				printf("\n...the received desired servoPos: %f\n ", servoPos);
    				pwm_comp=(uint16_t)(25*servoPos+499);

    				//if 0 - 2 ms corresponds to 0 - 180 Deg. -----but Asghar likes to use the 0.2ms - 2 ms.
    				//pwm_comp=(uint16_t)(27.7778*servoPos)+1;  // when pwm_comp is 0, there will not pulse, this will not set sevo to 0 deg position---need to add 1 to make a small number

    				printf("the pwm_comp,: %d\n ", pwm_comp);
    				Pwm_CounterCompare(&pwmA0, pwm_comp);

    				//check
    				//status = NiFpga_ReadU16(myrio_session, PWMA_0CMP, &read_comp);
    				//printf("the read pwm_comp,: %d\n ", read_comp);
    			}
    		}
    	}

   } //while Quit

    

 //   Pwm_Configure(&pwmA0, Pwm_Invert | Pwm_Mode, Pwm_NotInverted | Pwm_Disabled); //do not need this line
     // myrio_close() will disable PWM.
    
    
   shmdt(shared_mem);
   status = MyRio_Close();
    return status;
}
