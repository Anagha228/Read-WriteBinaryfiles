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

int readContacts (char * fileName){
    
    int empId;
    char Fname[50];
    char Lname[50];
    char cEmail[50];
    struct contact contact1;
    long myCurPos;
    FILE * fileHandle;
    
    //opening file
    fileHandle = fopen (fileName, "rb");
    if (fileHandle == NULL) {
        printf("Error opening file for reading!\n");
        return -1;
    }else {
       
        printf("Printing Employee records saved on file: \n\n");
        
        while ( fread (&contact1, sizeof (struct contact), 1, fileHandle) ==1){
            //Emp ID
            fseek (fileHandle, contact1.empIdPosn, SEEK_SET);
            fread (&empId, sizeof(int), 1, fileHandle);
            
            //First Name
            fseek(fileHandle, contact1.firstNamePosn, SEEK_SET);
            fread(Fname, sizeof(char), (contact1.lastNamePosn)-(contact1.firstNamePosn), fileHandle);
            Fname[(contact1.lastNamePosn)-(contact1.firstNamePosn)] = '\0';
        
            //Last Name
            fseek(fileHandle, contact1.lastNamePosn, SEEK_SET);
            fread(Lname, sizeof(char), (contact1.emailPosn)-(contact1.lastNamePosn), fileHandle);
            Lname[(contact1.emailPosn)-(contact1.lastNamePosn)] = '\0';
           
            //Email
            fseek(fileHandle, contact1.emailPosn, SEEK_SET);
            myCurPos = ftell(fileHandle);
            fread(cEmail, sizeof(char), contact1.next-contact1.emailPosn, fileHandle);
            cEmail[contact1.next-contact1.emailPosn] = '\0';
            
            printf("************************************************************\n");
            printf("Employee Id: %d\n", empId);
            printf("First name: %s\n", Fname);
            printf("Last name: %s\n", Lname);
            printf("Email: %s\n", cEmail);
            printf("************************************************************\n\n");
            
        } 
        
    }
    fclose(fileHandle);
    

    return 0;    
}