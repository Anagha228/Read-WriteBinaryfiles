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
// #include "createContactsA2.c"
// #include "readContactsA2.c"
// #include "searchContactsA2.c"

int main (int argc, char **argv){
    char makeContact[4];
    int myChoiceFunc=0;

    printf("Do you wish to enter a new contact (Yes or No)?: ");
    scanf("%s", makeContact);
    if (strcmp(makeContact, "Yes") == 0 ){
        // task 1
        createContacts (argv[1]);
    }//else if (strcmp(makeContact, "No") == 0){
        printf("\nEnter a choice:\n 1 to print, 2 to search, 3 to create more, -1 to exit: ");
        scanf("%d", &myChoiceFunc); 

        if (myChoiceFunc == 1 ){
            // task 2
            readContacts (argv[1]);
        }else if (myChoiceFunc == 2){
            // task 3
            // searchContacts (char * fileName, int keyId);
        }else if (myChoiceFunc == 3){
            // task 1
            createContacts (argv[1]);
        }else if (myChoiceFunc == -1){
            return 0;
        }
    //}
    //readContacts (argv[1]);
    return 0;
}
