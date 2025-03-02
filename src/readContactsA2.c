/*
Student Name: Anagha Kulkarni
Student ID: 1317178
Due Date: Mar 2, 2025
Course: CIS*2500
I have exclusive control over this submission via my password.
By including this header comment, I certify that:
1) I have read and understood the policy on academic integrity.
2) I have completed Moodle's module on academic integrity.
3) I have achieved at least 80% on the academic integrity quiz
I assert that this work is my own. I have appropriate acknowledged
any and all material that I have used, be it directly quoted or
paraphrased. Furthermore, I certify that this assignment was written
by me in its entirety.
*/
#include "givenA2.h"

int readContacts (char * fileName){
    printf("in the function\n");
    char empId[5];
    char *Fname;
    char *Lname;
    char *cEmail;
    struct contact contact1;
    FILE * fileHandle;
    int lenCEmail;
    int lenLName;
    int lenFName;

    Fname = malloc (sizeof (char)* 50);
    Lname = malloc (sizeof (char)* 50);
    cEmail = malloc (sizeof (char)* 50);
    if (!Fname || !Lname || !cEmail) {
        printf("Memory allocation failed!\n");
        return -1;
    }

    fileHandle = fopen (fileName, "rb");
    
    if (fileHandle == NULL) {
        printf("Error opening file for reading!\n");
        return -1;
    }else {
    // printf("in else\n");
        while ( fread (&contact1, sizeof (struct contact), 1, fileHandle)){
            //printf("in while\n");
            //printf("Reading contact at position: %ld\n", ftell(fileHandle));

            // Debug: Print stored positions
            //printf("empIdPosn: %ld, firstNamePosn: %ld, lastNamePosn: %ld, emailPosn: %ld\n",
                    //contact1.empIdPosn, contact1.firstNamePosn, contact1.lastNamePosn, 
                    //contact1.emailPosn);
            
            fseek (fileHandle, contact1.empIdPosn, SEEK_SET);
            //printf("done fseek\n");
            fread(empId, sizeof(char), 4, fileHandle);
            empId[4] = '\0';
            //printf("done fread\n");

            fseek(fileHandle, contact1.firstNamePosn, SEEK_SET);
            //printf("done fseek2\n");
            lenFName = fread(Fname, sizeof(char), 49, fileHandle);
            Fname[lenFName] = '\0';
            //printf("done fread2\n");

            fseek(fileHandle, contact1.lastNamePosn, SEEK_SET);
            //printf("done fseek3\n");
            lenLName = fread(Lname, sizeof(char), 49, fileHandle);
            Lname[lenLName] = '\0';
            //printf("done fread3\n");

            fseek(fileHandle, contact1.emailPosn, SEEK_SET);
            //printf("done fseek last\n");
            lenCEmail = fread(cEmail, sizeof(char), 49, fileHandle);
            cEmail[lenCEmail] = '\0';
            ///printf("done fread last\n");
        }
        printf("end of while\n");
    }
    fclose(fileHandle);
    printf("\nEmployee Id: %s\n", empId);
    printf("First name: %s\n", Fname);
    printf("Last name: %s\n", Lname);
    printf("Email: %s\n", cEmail);

    return 0;    
}