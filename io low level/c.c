#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <semaphore.h>
#include "messages.h"
#include <stdbool.h>

// Global variables that must be outside the main program
sem_t *data_ready, *cmd_ready;  // these are the semaphores for control

// function prototypes for string management and the user menu
void clrnonprt(char a[508]);
int dispmenu(void); // display and return choice

// Main program displays a menu for user operation.
int main() {
    int cmd_rdy_val, data_rdy_val;
    int menuchoice = 0;
    char *line = NULL;
    size_t len = 0;
    int fd;
    struct stat file_info;
    off_t file_size;
    Buf *buffer;

    // Set up the semaphores
    if ((data_ready = sem_open(SEM_DATA_RDY, O_CREAT, 0666, 0)) == SEM_FAILED) {
        perror("Error opening data_ready semaphore\n");
        exit(1);
    }
    if ((cmd_ready = sem_open(SEM_CMD_RDY, O_CREAT, 0666, 0)) == SEM_FAILED) {
        perror("Error opening cmd_ready semaphore\n");
        exit(1);
    }

    // Set up the mmio file
    if ((fd = open(MMIOFILE, O_RDWR | O_CREAT | O_TRUNC, (mode_t)0666)) == -1) {
        perror("File opening failed.");
        return EXIT_FAILURE;
    }

    if (fstat(fd, &file_info) == -1) {
        close(fd);
        perror("fstat failed.");
        return EXIT_FAILURE;
    }

    file_size = file_info.st_size;
    if (file_size < MMIOSIZE) {
        if (ftruncate(fd, MMIOSIZE) == -1) {
            close(fd);
            perror("ftruncate failed.");
            return EXIT_FAILURE;
        }
    }

    buffer = (Buf *)mmap(NULL, MSGSIZE * 2, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
    if (buffer == MAP_FAILED) {
        close(fd);
        perror("mmap");
        return -1;
    }

    do {
        menuchoice = dispmenu();

        switch (menuchoice) {
        case 1: // Send a text message
            if (sem_getvalue(data_ready, &data_rdy_val) == 0) {
                if (data_rdy_val == 0) {
                    printf("Enter msg to send:\n\t");
                    getline(&line, &len, stdin);
                    strncpy(buffer[1]->message.txtmsg, line, len);
                    clrnonprt(buffer[1]->message.txtmsg);
                    buffer[1]->msgtype = CHR_ARRAY;
                    buffer[1]->msgsize = strlen(buffer[1]->message.txtmsg);
                    free(line);
                    sem_post(data_ready);
                } else {
                    printf("\tUnread data in buffer, can't write\n\n");
                }
            } else {
                printf("\nUnable to get semaphore value, data_ready\n\n");
            }
            break;
        case 2: // Send an array of integers
            printf("Send an array of integers not implemented in device.\n");
            break;
        case 3: // Send an array of floats
            printf("Send an array of floats not implemented in device.\n");
            break;
        case 4: // Read data from the producer
            if (sem_getvalue(cmd_ready, &cmd_rdy_val) == 0) {
                if (cmd_rdy_val == 1) {
                    switch (buffer[0]->msgtype) {
                    case CHR_ARRAY:
                        printf("The message received is:\n%s\n", buffer[0]->message.txtmsg);
                        break;
                    case INT_ARRAY:
                        printf("Integer array received: ");
                        int int_sum = 0;
                        for (int i = 0; i < buffer[0]->msgsize; i++) {
                            printf("%d ", buffer[0]->message.nums[i]);
                            int_sum += buffer[0]->message.nums[i];
                        }
                        printf("\nAverage: %.2f\n", (float)int_sum / buffer[0]->msgsize);
                        break;
                    case FLT_ARRAY:
                        printf("Float array received: ");
                        float float_sum = 0.0;
                        for (int i = 0; i < buffer[0]->msgsize; i++) {
                            printf("%.2f ", buffer[0]->message.floats[i]);
                            float_sum += buffer[0]->message.floats[i];
                        }
                        printf("\nAverage: %.2f\n", float_sum / buffer[0]->msgsize);
                        break;
                    }
                    sem_wait(cmd_ready);
                } else {
                    printf("\tNo command for the device\n");
                }
            }
            break;
        case 5:
            break;
        default:
            printf("Erroneous value returned from menu\n");
        }
    } while (menuchoice != 5);

    printf("Exiting program now\n");

    munmap(buffer, MSGSIZE);
    close(fd);
    sem_close(data_ready);
    sem_close(cmd_ready);
    sem_unlink(SEM_CMD_RDY);
    sem_unlink(SEM_DATA_RDY);

    return 0;
}

// Clear the ending non-printable of a string to NULL
void clrnonprt(char a[508]) {
    int i;
    bool nochange = true;
    for (i = strlen(a); i >= 0 && nochange; i--)
        if (nochange = a[i] < 32) a[i] = 0;
}

// Display the menu and return the choice
int dispmenu(void) {
    int choice = 0;
    char *line = NULL;
    size_t len = 0;
    while (choice < 1 || choice > 5) {
        printf("\n\nPlease choose from the following options.\n\n"
               "\t1 - Send a text message\n"
               "\t2 - Send an array of integers\n"
               "\t3 - Send an array of floats\n"
               "\t4 - Read data from other process\n"
               "\t5 - Exit the program\n\n"
               "\t\tChoice? ");
        getline(&line, &len, stdin);
        sscanf(line, "%d", &choice);
    }
    free(line);
    return choice;
}

