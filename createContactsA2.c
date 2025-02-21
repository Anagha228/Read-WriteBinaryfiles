/*
Student Name: Firstname Lastname
Student ID: #######
Due Date: Mon Day, Year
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

void createContacts (char * fileName){

    int lenEmpId, lenFName, lenLName, lenCEmail;
    char empId[4];
    char *Fname;
    char *Lname;
    char *cEmail;
    
    
    struct contact  contact1;
    long curPos = sizeof(contact1);

    Fname = malloc (sizeof (char)* 50);
    Lname = malloc (sizeof (char)* 50);
    cEmail = malloc (sizeof (char)* 50);
    
    printf("Employee Id: ");
    scanf("%s", empId);

    printf("First Name: ");
    scanf("%s", Fname);

    printf("Last Name: ");
    scanf("%s", Lname);

    printf("Email: ");
    scanf("%s", cEmail);


    printf("\nEmployee Id: %s\n", empId);
    printf("First name: %s\n", Fname);
    printf("Last name: %s\n", Lname);
    printf("Email: %s\n", cEmail);


    contact1.empIdPosn = curPos;
    lenEmpId = strlen(empId) * sizeof(char);
    curPos = curPos + lenEmpId;

    contact1.firstNamePosn = curPos;
    lenFName = strlen(Fname) * sizeof(char);
    curPos = curPos + lenFName;
    
    contact1.lastNamePosn = curPos;
    lenLName = strlen(Lname) * sizeof(char);
    curPos = curPos + lenLName;
    
    contact1.emailPosn = curPos;
    lenCEmail = strlen(cEmail) * sizeof(char);
    curPos = curPos + lenCEmail;
    

    contact1.next = curPos +39;


    //printf("%ld, %ld\n", curPos, contact1.next);

    FILE * fileHandle;
    fileHandle = fopen (fileName, "ab");

    if (fileHandle == NULL){
        printf("couldnt open file %s \n", fileName);
    }else {
        fwrite(&contact1, sizeof(struct contact), 1, fileHandle);

        fwrite(&empId, sizeof(char), lenEmpId, fileHandle);
        fwrite(&Fname, sizeof(char), lenFName, fileHandle);
        fwrite(&Lname, sizeof(char), lenLName, fileHandle);
        fwrite(&cEmail, sizeof(char), lenCEmail, fileHandle);
        
    }

    //printf("%ld", sizeof(contact1));
    fclose(fileHandle);
    free(Fname);
    free(Lname);
    free(cEmail);
   
}