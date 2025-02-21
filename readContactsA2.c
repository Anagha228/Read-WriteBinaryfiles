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
//#include "givenA2.h"

int readContacts (char * fileName){

    char empId[4];
    char *Fname;
    char *Lname;
    char *cEmail;
    FILE * fileHandle
    fileHandle = fopen (fileName, "rb");

    char myString[100];

    // Read the content and store it inside myString
    fread ( myString, sizeof (struct contact), 1, fileHandle);
    printf("\n%s\n",myString);


    return 0;    
}