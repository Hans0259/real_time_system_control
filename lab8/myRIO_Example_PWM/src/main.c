/*
 ============================================================================
 Name        : lab8-2us.c
 Author      : 
 Version     :
 Copyright   : Your copyright notice
 Description : Hello World in C, Ansi-style
 ============================================================================
 */

/*
 ============================================================================
 Name        : lab8-2_us_appl.c

 Robert : Create this project based on Hello World template, build it, transfer the binary file to MyRIO (the build binary
 is in folder: Workspace_folder/project_folder/Debug/), run this project in an SSH
 terminal, or run it in one case of eclpise.
 Run the servo control(PWM) program/porject in another case of eclipse.(Create two run
 configurations will be a convenient way).
 ============================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>  //open()
#include <unistd.h>  //close()??
#include <errno.h>  //perror
#include <string.h>   //strcmp()
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>

int main(int argc, char **argv){
	key_t key = 1234;
     int shmid = shmget(key, 1024, 0666 | IPC_CREAT);
     char *shared_mem = (char*)shmat(shmid,NULL,0);
	

	    /* Get value from user*/
		char servoPos[7];   //3 digigts for Deg. one char for decimal point, and 2 digits after decimal point

		int Quit=0;

		printf("Shared memory created.");
		while (Quit==0) {
			printf("\n\n\nEnter the desired servo position, between 0 and 180 (Deg)\nOr q to terminate\n");
			scanf("%s", servoPos);

			/* Write to the FIFO */
			//fd = open(myfifo, O_WRONLY);
			strcpy(shared_mem, servoPos);
			if (strcmp(servoPos,"q")==0) {
				Quit=1;
			}

		}

		shmdt(shared_mem);

		return EXIT_SUCCESS;
}

