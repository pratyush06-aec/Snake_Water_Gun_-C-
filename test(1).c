#include <assert.h>
#include <stdio.h>
#include <time.h>

// Helper function to determine round result.
// Returns: 0 = draw, 1 = user win, 2 = computer win, -1 = invalid user input.
int get_result(int computer_entered, int user_entered)
{
    // If user's choice is out of allowed range, return -1.
    if (user_entered < 0 || user_entered > 2)
        return -1;

    // If both choices are same, it's a draw.
    if (computer_entered == user_entered)
        return 0;

    // User wins cases:
    // Snake (0) vs Gun (1), Gun (1) vs Water (2), Water (2) vs Snake (0)
    if ((computer_entered == 0 && user_entered == 1) ||
        (computer_entered == 1 && user_entered == 2) ||
        (computer_entered == 2 && user_entered == 0))
        return 1;

    // Computer wins cases:
    // Snake (0) vs Water (2), Gun (1) vs Snake (0), Water (2) vs Gun (1)
    if ((computer_entered == 0 && user_entered == 2) ||
        (computer_entered == 1 && user_entered == 0) ||
        (computer_entered == 2 && user_entered == 1))
        return 2;

    // This should not occur with valid input.
    return -1;
}

int main()
{
    // Vars for timing test case execution.
    clock_t start, end; // Holds processor clock ticks before/after test run.
    double time_taken;  // Total elapsed test time in seconds.

    // Mark the starting time.
    start = clock();

    // --- Test Cases for All Game Results ---

    // Draw: User and computer pick the same.
    assert(get_result(0, 0) == 0);
    assert(get_result(1, 1) == 0);
    assert(get_result(2, 2) == 0);

    // User wins scenarios.
    assert(get_result(0, 1) == 1); // Snake vs Gun
    assert(get_result(1, 2) == 1); // Gun vs Water
    assert(get_result(2, 0) == 1); // Water vs Snake

    // Computer wins scenarios.
    assert(get_result(0, 2) == 2); // Snake vs Water
    assert(get_result(1, 0) == 2); // Gun vs Snake
    assert(get_result(2, 1) == 2); // Water vs Gun

    // Out-of-range user input.
    assert(get_result(0, 3) == -1);
    assert(get_result(1, -1) == -1);

    // Mark the ending time.
    end = clock();

    // Calculate elapsed time in seconds.
    time_taken = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Display success message and execution time.
    printf("All Snake-Water-Gun logic test cases passed in %f seconds\n", time_taken);
    return 0;
}
