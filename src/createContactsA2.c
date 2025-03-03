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

void createContacts (char * fileName){

    int lenEmpId, lenFName, lenLName, lenCEmail;
    int empId, empList[2000] ={0}, i=0;
    int x = 1;
    int isDuplicate;
    char *Fname, FnameGets[50];
    char *Lname, LnameGets[50];
    char *cEmail, cEmailGets[50];
    FILE * fileHandle;
    struct contact  contact1, contact2;
    long curPos, startOfNewRec;


    fileHandle = fopen (fileName, "r");
    if (fileHandle == NULL) {
        printf("Error: Could not open file %s\n", fileName);
        return;
    }

    // collecting all the id together in an array to check for duplicates 
    while ( fread (&contact2, sizeof (struct contact), 1, fileHandle) ==1){
        //Emp Id
        fseek (fileHandle, contact2.empIdPosn, SEEK_SET);
        fread (&empId, sizeof(int), 1, fileHandle);
        empList[i]= empId;
        fseek(fileHandle, contact2.next, SEEK_SET);
        i++;
    }

    fclose(fileHandle);

    // opening in append mode
    fileHandle = fopen (fileName, "ab");
    if (fileHandle == NULL) {
        printf("Error: Could not open file %s\n", fileName);
        return;
    }
    curPos = ftell(fileHandle);
    startOfNewRec = curPos;
    
    //dynamic allocation of name and email
    Fname = malloc (sizeof (char)* 50);
    Lname = malloc (sizeof (char)* 50);
    cEmail = malloc (sizeof (char)* 50);
    
    if (!Fname || !Lname || !cEmail) {
        printf("Memory allocation failed\n");
        fclose(fileHandle);
        return;
    }

    //collecting emp id while checking for duplicates 
    do {
        isDuplicate = 0;  // Assume the ID is unique at the start
    
        printf("Employee Id: ");
        scanf("%d", &empId);
        while (getchar() != '\n'); // Clear input buffer
    
        // Check if the ID already exists
        for (int j = 0; j < i; j++) {
            if (empId == empList[j]) {
                printf("Employee Id is duplicate, please enter a valid Id\n");
                isDuplicate = 1;  // Mark as duplicate
                break;
            }
        }
    } while (isDuplicate == 1);
    
    // collecting name and email of new contact
    printf("First Name: ");
    fgets(FnameGets, sizeof(FnameGets), stdin);
    FnameGets[strcspn(FnameGets, "\n")] = '\0'; 
    strncpy(Fname, FnameGets, 49);

    printf("Last Name: ");
    fgets(LnameGets, sizeof(LnameGets), stdin);
    LnameGets[strcspn(LnameGets, "\n")] = '\0';
    strncpy(Lname, LnameGets, 49);

    printf("Email: ");
    fgets(cEmailGets, sizeof(cEmailGets), stdin);
    cEmailGets[strcspn(cEmailGets, "\n")] = '\0';
    strncpy(cEmail, cEmailGets, 49);

    //calculating postions 
    lenEmpId = sizeof(empId);
    lenFName = strlen(Fname) + 1;
    lenLName = strlen(Lname) + 1;
    lenCEmail = strlen(cEmail) + 1;

    contact1.empIdPosn = curPos + sizeof(contact1);
    contact1.firstNamePosn = contact1.empIdPosn + lenEmpId;
    contact1.lastNamePosn = contact1.firstNamePosn + lenFName;
    contact1.emailPosn = contact1.lastNamePosn + lenLName;
    contact1.next = contact1.emailPosn + lenCEmail;

    // writing struct onto file
    fwrite(&contact1, sizeof(struct contact), 1, fileHandle);

    // writing id, name, and email onto file
    fwrite(&empId, sizeof(int), 1, fileHandle);
    fwrite(Fname, sizeof(char), lenFName, fileHandle);
    fwrite(Lname, sizeof(char), lenLName, fileHandle);
    fwrite(cEmail, sizeof(char), lenCEmail, fileHandle);
    
    fclose(fileHandle);
    free(Fname);
    free(Lname);
    free(cEmail);
   
}