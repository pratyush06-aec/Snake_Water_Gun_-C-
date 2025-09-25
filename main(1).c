// Include standard libraries for Input/Output, Standard Library functions, Time, Character Type checks, and String manipulation.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <string.h>

/*
This is a comment for the programmer to remember the mapping of numbers to choices.
Snake= 0;
Gun= 1;
Water= 2;
*/

int main()
{
    // Seed the random number generator using the current time.
    // This ensures the computer's choice is different each time the program is run.
    srand(time(0));

    // Generate the computer's choice: a random number that is either 0, 1, or 2.
    // 'rand() % 3' gives the remainder when a random number is divided by 3.
    int computer_entered = (rand() % 3);

    // --- User Input and Validation Variables ---
    char user_input[3];  // A character array to store user's raw input. Size 3 allows for one digit, a newline, and a null terminator.
    int has_alpha = 0;   // A flag to check if the input contains letters. 0=false, 1=true.
    int has_special = 0; // A flag to check if the input contains special characters.
    int user_entered;    // An integer to store the user's choice after validation.

    // Prompt the user for their input.
    printf("Give your number: \n");

    // Read a line of text from the user's input (stdin) safely, preventing buffer overflows.
    fgets(user_input, sizeof(user_input), stdin);

    // Find the newline character '\n' that fgets reads and replace it with a null terminator '\0'.
    // This cleans the input string.
    user_input[strcspn(user_input, "\n")] = 0;

    // --- Input Validation Logic ---

    // Loop through each character of the user's input string.
    for (int i = 0; user_input[i]; i++)
    {
        // Check if the character is an alphabet letter.
        if (isalpha(user_input[i]))
        {
            // If a letter is found, set the flag and stop checking.
            has_alpha = 1;
            break;
        }
    }

    // Only check for special characters if no letters were found.
    if (!has_alpha)
    {
        // Loop through the input string again.
        for (int i = 0; user_input[i]; i++)
        {
            // Check if the character is NOT a digit.
            if (!isdigit(user_input[i]))
            {
                // If it's not a digit (and we already know it's not a letter), it must be a special character.
                has_special = 1;
                break;
            }
        }
    }

    // --- Process Input Based on Validation ---

    // If the 'has_alpha' flag was set, the input is invalid.
    if (has_alpha)
    {
        printf("Error: your choice can never have any alphabets. Be attentive next time!!!");
        exit(1); // Exit the program with an error code.
    }
    // If the 'has_special' flag was set, the input is invalid.
    else if (has_special)
    {
        printf("Error: your choice can never have any special characters. Be attentive next time!!!");
        exit(1); // Exit the program with an error code.
    }

    // If the input passed all checks (it contains only digits).
    else
    {
        // Convert the input string (e.g., "1") to an integer (e.g., 1).
        user_entered = atoi(user_input);

        if(user_entered== 0 || user_entered== 1 || user_entered== 2)
        {
            // Display the choices made by the user and the computer.
            printf("You entered %d\n", user_entered);
            printf("The computer entered %d\n", computer_entered);

            // --- Game Logic to Determine Winner ---

            // Check for a draw.
            if (computer_entered == user_entered)
            {
                printf("The game is drawn for now!!!!\n");
            }
            // If it's not a draw, check for win/loss conditions.
            else if (computer_entered != user_entered)
            {
                // Computer (Snake 0) vs. User (Gun 1) -> User Wins
                if (computer_entered == 0 && user_entered == 1)
                {
                    printf("You Won!!!\n");
                }
                // Computer (Snake 0) vs. User (Water 2) -> Computer Wins
                else if (computer_entered == 0 && user_entered == 2)
                {
                    printf("Computer Won!!!!\n");
                }
                // Computer (Gun 1) vs. User (Snake 0) -> Computer Wins
                else if (computer_entered == 1 && user_entered == 0)
                {
                    printf("Computer Won!!!\n");
                }
                // Computer (Gun 1) vs. User (Water 2) -> User Wins
                else if (computer_entered == 1 && user_entered == 2)
                {
                    printf("You Won!!!\n");
                }
                // Computer (Water 2) vs. User (Snake 0) -> User Wins
                else if (computer_entered == 2 && user_entered == 0)
                {
                    printf("You Won!!!\n");
                }
                // Computer (Water 2) vs. User (Gun 1) -> Computer Wins
                else if (computer_entered == 2 && user_entered == 1)
                {
                    printf("Computer Won!!!!\n");
                }
                // Note: A final 'else' could be added here to catch invalid numbers like 3, 4, 5...
            }
            // This 'else' is currently unreachable because the conditions above cover all possibilities.
            else
            {
                printf("You are not in the game!!!!\n");
            }
        }

        else{
            printf("Error: out of range. Read the instructions in readme section attentively. Better luck next time!!!");
            exit(1);
        }
    }

    // Return 0 to indicate the program finished successfully.
    return 0;
}