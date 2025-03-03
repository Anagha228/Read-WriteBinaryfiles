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
#include "../include/givenA2.h"

int searchContacts (char * fileName, int keyId){
    int empId;
    char Fname[50];
    char Lname[50];
    char cEmail[50];
    struct contact contact1;
    //long myCurPos;
    FILE * fileHandle;

    fileHandle = fopen (fileName, "r");
    if (fileHandle == NULL) {
        printf("Error: Could not open file %s\n", fileName);
        return -1;
    }

    while ( fread (&contact1, sizeof (struct contact), 1, fileHandle) ==1){
        //printf("in while\n");
        //printf("Reading contact at position: %ld\n", ftell(fileHandle));

        // Debug: Print stored positions
        // printf("empIdPosn: %ld, firstNamePosn: %ld, lastNamePosn: %ld, emailPosn: %ld\n",
        //         contact1.empIdPosn, contact1.firstNamePosn, contact1.lastNamePosn, 
        //         contact1.emailPosn);
        //Emp ID
        fseek (fileHandle, contact1.empIdPosn, SEEK_SET);
        //myCurPos = ftell(fileHandle);
        //printf("done EmpId CurrPos %ld  EmpID Pos %ld\n",myCurPos, contact1.empIdPosn);
        fread (&empId, sizeof(int), 1, fileHandle);
        //printf(" emp id 2222 %d\n", empId);
        if (empId==keyId){
           //First Name
           //printf("FN1\n");
           fseek(fileHandle, contact1.firstNamePosn, SEEK_SET);
           //printf("FN2\n");
           //myCurPos = ftell(fileHandle);
           //printf("done First Name CurrPos %ld  LNPos %ld  FNPos Pos %ld\n",myCurPos,contact1.lastNamePosn, contact1.firstNamePosn);
           
           fread(Fname, sizeof(char), (contact1.lastNamePosn)-(contact1.firstNamePosn), fileHandle);
           //printf("FN3\n");
           Fname[(contact1.lastNamePosn)-(contact1.firstNamePosn)] = '\0';
           //printf("done fread2\n");

           //Last Name
           fseek(fileHandle, contact1.lastNamePosn, SEEK_SET);
           //myCurPos = ftell(fileHandle);
           //printf("done Last Name CurrPos %ld  EmailPos %ld  LNPos Pos %ld\n",myCurPos,contact1.emailPosn, contact1.lastNamePosn);
           
           fread(Lname, sizeof(char), (contact1.emailPosn)-(contact1.lastNamePosn), fileHandle);
           Lname[(contact1.emailPosn)-(contact1.lastNamePosn)] = '\0';
           //printf("done fread3\n");

           //Email
           fseek(fileHandle, contact1.emailPosn, SEEK_SET);
           //myCurPos = ftell(fileHandle);
           //printf("done Email CurrPos %ld  Next %ld  EmailPos %ld\n",myCurPos,contact1.next, contact1.emailPosn);
           
           fread(cEmail, sizeof(char), contact1.next-contact1.emailPosn, fileHandle);
           cEmail[contact1.next-contact1.emailPosn] = '\0';
           //printf("done fread4 last\n");

           printf("\n************************************************************\n");
           printf("Employee Id: %d\n", empId);
           printf("First name: %s\n", Fname);
           printf("Last name: %s\n", Lname);
           printf("Email: %s\n", cEmail);
           printf("************************************************************\n\n");
           return 1;
        }
        fseek(fileHandle, contact1.next, SEEK_SET);
        //printf("done fread1 position %ld Employee ID %d\n",contact1.firstNamePosn, empId);

    }
    
    fclose(fileHandle);

    return 0;
}