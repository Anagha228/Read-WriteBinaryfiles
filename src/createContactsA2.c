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
    int empId, empList[2000], i=0;
    int x = 1;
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

    while ( fread (&contact2, sizeof (struct contact), 1, fileHandle) ==1){
        //printf("in while\n");
        //printf("Reading contact at position: %ld\n", ftell(fileHandle));

        // Debug: Print stored positions
        // printf("empIdPosn: %ld, firstNamePosn: %ld, lastNamePosn: %ld, emailPosn: %ld\n",
        //         contact2.empIdPosn, contact2.firstNamePosn, contact2.lastNamePosn, 
        //         contact2.emailPosn);
        //Emp ID
        fseek (fileHandle, contact2.empIdPosn, SEEK_SET);
        //myCurPos = ftell(fileHandle);
        //printf("done EmpId CurrPos %ld  EmpID Pos %ld\n",myCurPos, contact1.empIdPosn);
        fread (&empId, sizeof(int), 1, fileHandle);
        //printf(" emp id 2222 %d\n", empId);
        empList[i]= empId;
        fseek(fileHandle, contact2.next, SEEK_SET);
        //printf("done fread1 position %ld Employee ID %d\n",contact1.firstNamePosn, empId);
        i++;
    }
    // for(int j= 0; j<2000; j++){
    //     if(empList[j]==0){
    //         break;
    //     }else{
    //         //printf("%d, ", empList[j]);
    //     }
    // }
    // //printf("\n");

    fclose(fileHandle);

    fileHandle = fopen (fileName, "ab");
    if (fileHandle == NULL) {
        printf("Error: Could not open file %s\n", fileName);
        return;
    }

    curPos = ftell(fileHandle);
    startOfNewRec = curPos;
    //printf("Current Position of the File %ld\n", curPos);

    Fname = malloc (sizeof (char)* 50);
    Lname = malloc (sizeof (char)* 50);
    cEmail = malloc (sizeof (char)* 50);
    
    if (!Fname || !Lname || !cEmail) {
        printf("Memory allocation failed\n");
        fclose(fileHandle);
        return;
    }

    while (x==1){
        printf("Employee Id: ");
        scanf("%d", &empId);
        while (getchar() != '\n'); // Consume the leftover newline from scanf
        
        for(int j= 0; j<2000; j++){
            if(empList[j]==0){
                break;
            }else{
                if(empId==empList[j]){
                    printf("Employee Id is duplicate please enter a valid Id\n");
                    x = 1;
                    break;
                }else{
                    x = 0;
                }
            }
        }
    }   
    

    printf("First Name: ");
    //scanf("%49s", Fname);
    fgets(FnameGets, sizeof(FnameGets), stdin);
    FnameGets[strcspn(FnameGets, "\n")] = '\0'; 
    //printf("%s\n\n", Fname);
    strcpy(Fname, FnameGets);

    printf("Last Name: ");
    //scanf("%49s", Lname);
    fgets(LnameGets, sizeof(LnameGets), stdin);
    LnameGets[strcspn(LnameGets, "\n")] = '\0';
    strcpy(Lname, LnameGets);

    printf("Email: ");
    //scanf("%49s", cEmail);
    fgets(cEmailGets, sizeof(cEmailGets), stdin);
    cEmailGets[strcspn(cEmailGets, "\n")] = '\0';
    strcpy(cEmail, cEmailGets);



    // printf("\nEmployee Id: %d\n", empId);
    // printf("First name: %s\n", Fname);
    // printf("Last name: %s\n", Lname);
    // printf("Email: %s\n", cEmail);
    //fseek(fileHandle, 0, SEEK_END);

    //curPos = ftell(fileHandle);
    //printf("Size of Contact %ld\n",sizeof(contact1));

    lenEmpId = sizeof(empId);
    lenFName = strlen(Fname) + 1;
    lenLName = strlen(Lname) + 1;
    lenCEmail = strlen(cEmail) + 1;

    contact1.empIdPosn = curPos + sizeof(contact1);
    contact1.firstNamePosn = contact1.empIdPosn + lenEmpId;
    contact1.lastNamePosn = contact1.firstNamePosn + lenFName;
    contact1.emailPosn = contact1.lastNamePosn + lenLName;
    contact1.next = contact1.emailPosn + lenCEmail;

    // printf("Employee ID CurPos %ld LenEmpID %d Empid %d\n",contact1.empIdPosn,lenEmpId, empId );
    // printf("First Name CurPos %ld LenFName %d FName %s\n",contact1.firstNamePosn,lenFName, Fname );
    // printf("Last Name CurPos %ld LenLName %d LName %s\n",contact1.lastNamePosn,lenLName, Lname );
    // printf("Email CurPos %ld LencEmail %d cEmail %s\n",contact1.emailPosn,lenCEmail, cEmail );
    // printf("Contact1.next %ld \n",contact1.next );
    

    // printf("my Current Position below Write Contact1 %ld\n", ftell(fileHandle) );
    fwrite(&contact1, sizeof(struct contact), 1, fileHandle);

    //printf("my Current Position below Write EmpID %ld\n", ftell(fileHandle) );
    fwrite(&empId, sizeof(int), 1, fileHandle);
    //printf("my Current Position below Write FirstName %ld\n", ftell(fileHandle) );
    fwrite(Fname, sizeof(char), lenFName, fileHandle);
    //printf("my Current Position below Write LastName %ld\n", ftell(fileHandle) );
    fwrite(Lname, sizeof(char), lenLName, fileHandle);
    //printf("my Current Position below Write EmailId %ld\n", ftell(fileHandle) );
    fwrite(cEmail, sizeof(char), lenCEmail, fileHandle);
    

    
    fclose(fileHandle);
    free(Fname);
    free(Lname);
    free(cEmail);
   
}