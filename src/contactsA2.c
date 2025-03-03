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

// #include "createContactsA2.c"
// #include "readContactsA2.c"
// #include "searchContactsA2.c"
#include "../include/givenA2.h"

int main(int argc, char **argv) {
    char makeContact[4] = "";  // Initialize to avoid garbage values
    int myChoiceFunc = 0, keyId, matchFound;

    do {
        // Reset makeContact 
        makeContact[0] = '\0';  

        // Prompt user for "Yes" or "No" until a valid input is received
        do {
            printf("\nDo you wish to enter a new contact (Yes or No)?: ");
            scanf("%3s", makeContact);  // Limit input to prevent overflow
        } while (strcmp(makeContact, "No") != 0 && strcmp(makeContact, "Yes") != 0);

        if (strcmp(makeContact, "Yes") == 0) {
            // Task 1: Create contacts
            createContacts(argv[1]);
            printf("Done creating contacts.\n");
        } else if (strcmp(makeContact, "No") == 0) {
            do {
                printf("\nEnter a choice:\n1 to print, 2 to search, 3 to create more, -1 to exit: ");
                scanf("%d", &myChoiceFunc);

                if (myChoiceFunc == 1) {
                    // Task 2: Read contacts
                    readContacts(argv[1]);

                } else if (myChoiceFunc == 2) {
                    // Task 3: Search contacts
                    do {
                        printf("Search for Employee Id (1-9999)? ");
                        scanf("%d", &keyId);
                    } while (keyId < 1 || keyId > 9999);

                    matchFound = searchContacts(argv[1], keyId);
                    if (matchFound == 0) {
                        printf("\nNo match found.\n");
                    }

                } else if (myChoiceFunc == 3) {
                    // Task 1: Create more contacts
                    createContacts(argv[1]);
                }

            } while (myChoiceFunc != -1);

            if (myChoiceFunc == -1) {
                return 0;
            }
        }
    } while (strcmp(makeContact, "Yes") == 0);

    return 0;
}