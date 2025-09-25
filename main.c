// Include necessary standard libraries for input/output, memory allocation, and time.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Include the main SDL2 library header for all core SDL functionality.
#include <SDL2/SDL.h>

// Define constant values for the window's width and height for easy modification.
const int WINDOW_WIDTH = 640;
const int WINDOW_HEIGHT = 480;

// Use an enumeration (enum) to define the game choices.
// This makes the code more readable than using magic numbers like 0, 1, 2.
typedef enum
{
    SNAKE = 0,
    WATER = 1,
    GUN = 2
} Choice;

// A helper function to draw a single colored square on the screen.
void draw_choice(SDL_Renderer *renderer, Choice choice, int x, int y, const char *label, SDL_Color color)
{
    // Define a rectangle's position (x, y) and dimensions (width, height).
    SDL_Rect rect = {x, y, 120, 120};
    // Set the renderer's current drawing color to the one provided.
    SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, 255); // 255 for alpha means fully opaque.
    // Draw a filled rectangle on the screen.
    SDL_RenderFillRect(renderer, &rect);

    // Note: To draw text like the 'label', you would typically need the SDL_ttf library.
    // This example simplifies things by only using colored squares.
}

// The main entry point for the program.
int main(int argc, char *argv[])
{
    // Initialize the SDL library, specifically the video subsystem.
    // This is required before you can create windows or render anything.
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        // If initialization fails, print the error and exit.
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return 1;
    }

    // Create the main application window.
    SDL_Window *win = SDL_CreateWindow("Snake Water Gun Game",       // Window title
                                      SDL_WINDOWPOS_CENTERED,         // Initial x position
                                      SDL_WINDOWPOS_CENTERED,         // Initial y position
                                      WINDOW_WIDTH, WINDOW_HEIGHT,    // Window dimensions in pixels
                                      SDL_WINDOW_SHOWN);              // Window flags (ensures the window is visible on creation)
    // Check if the window was created successfully.
    if (!win)
    {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        SDL_Quit(); // Clean up SDL before exiting.
        return 1;
    }

    // Create a renderer, which is what you use to draw things in the window.
    // SDL_RENDERER_ACCELERATED uses hardware acceleration for better performance.
    // SDL_RENDERER_PRESENTVSYNC syncs the rendering to your monitor's refresh rate to prevent screen tearing.
    SDL_Renderer *renderer = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer)
    {
        SDL_DestroyWindow(win); // Clean up the window if renderer creation fails.
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    // Seed the random number generator using the current time.
    // This ensures the computer's choices are different each time you run the game.
    srand(time(0));

    // --- Game State Variables ---
    int running = 1;      // Controls the main game loop. When set to 0, the game exits.
    SDL_Event event;      // A variable to store user input events (like clicks or closing the window).
    int user_choice = -1; // Stores the user's current choice. -1 means no choice has been made.
    int comp_choice = -1; // Stores the computer's current choice.
    int result = -1;      // Stores the outcome of the round (0=draw, 1=user win, 2=computer win).
    int round_over = 0;   // A flag to track if the current round has finished. 0=no, 1=yes.

    // This is the main game loop. It will continue to run as long as 'running' is true (1).
    while (running)
    {
        // This is the event loop. It processes all pending user inputs.
        while (SDL_PollEvent(&event))
        {
            // Check if the user has clicked the window's 'X' close button.
            if (event.type == SDL_QUIT)
                running = 0; // Set running to 0 to exit the main game loop.

            // Check if the user has clicked the mouse.
            if (event.type == SDL_MOUSEBUTTONDOWN)
            {
                // If the previous round was over, this new click should reset the game state.
                if (round_over)
                {
                    user_choice = -1;
                    comp_choice = -1;
                    result = -1;
                    round_over = 0;
                    SDL_SetWindowTitle(win, "Snake Water Gun Game"); // Reset the window title.
                }

                // Get the x and y coordinates of the mouse click.
                int mx = event.button.x;
                int my = event.button.y;
                int clicked_choice = -1; // A temporary variable for the choice made this click.

                // This is "hit detection". Check if the mouse coordinates fall within the bounds of any of the choice squares.
                if (mx >= 50 && mx <= 170 && my >= 50 && my <= 170)
                    clicked_choice = SNAKE;
                else if (mx >= 260 && mx <= 380 && my >= 50 && my <= 170)
                    clicked_choice = WATER;
                else if (mx >= 470 && mx <= 590 && my >= 50 && my <= 170)
                    clicked_choice = GUN;

                // If the user clicked a valid square and the round isn't already over, play the round.
                if (clicked_choice != -1 && !round_over)
                {
                    // Record the user's choice.
                    user_choice = clicked_choice;
                    // Generate the computer's random choice (0, 1, or 2).
                    comp_choice = rand() % 3;

                    // --- Game Logic to Determine Winner ---
                    if (user_choice == comp_choice)
                        result = 0; // It's a draw.
                    else if ((user_choice == SNAKE && comp_choice == WATER) ||
                             (user_choice == WATER && comp_choice == GUN) ||
                             (user_choice == GUN && comp_choice == SNAKE))
                        result = 1; // The user wins.
                    else
                        result = 2; // The computer wins.
                    
                    // Set the flag to indicate the round is finished.
                    round_over = 1;
                }
            }
        }

        // --- Rendering Section (happens every frame) ---

        // Clear the entire screen to a dark gray color.
        SDL_SetRenderDrawColor(renderer, 50, 50, 50, 255);
        SDL_RenderClear(renderer);

        // Draw the top row of squares for the user's choices.
        draw_choice(renderer, SNAKE, 50, 50, "Snake", (SDL_Color){0, 255, 0, 255});   // Green
        draw_choice(renderer, WATER, 260, 50, "Water", (SDL_Color){0, 0, 255, 255});  // Blue
        draw_choice(renderer, GUN, 470, 50, "Gun", (SDL_Color){255, 0, 0, 255});    // Red

        // Draw the bottom row of squares (for displaying the computer's choice).
        draw_choice(renderer, SNAKE, 50, 220, "Snake", (SDL_Color){0, 255, 0, 255});
        draw_choice(renderer, WATER, 260, 220, "Water", (SDL_Color){0, 0, 255, 255});
        draw_choice(renderer, GUN, 470, 220, "Gun", (SDL_Color){255, 0, 0, 255});

        // This block only runs after a round is complete to display the results.
        if (round_over)
        {
            // Highlight user's selection with a thicker white border, if a choice was made.
            if (user_choice != -1)
            {
                SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Opaque White
                SDL_Rect userRect = {50 + 210 * user_choice, 50, 120, 120};

                // Draw 3 nested rectangles to create a 3px thick border.
                SDL_RenderDrawRect(renderer, &userRect);
                userRect.x++; userRect.y++; userRect.w -= 2; userRect.h -= 2;
                SDL_RenderDrawRect(renderer, &userRect);
                userRect.x++; userRect.y++; userRect.w -= 2; userRect.h -= 2;
                SDL_RenderDrawRect(renderer, &userRect);
            }

            // Highlight computer's selection with a thicker yellow border, if a choice was made.
            if (comp_choice != -1)
            {
                SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255); // Opaque Yellow
                SDL_Rect compRect = {50 + 210 * comp_choice, 220, 120, 120};

                // Draw 3 nested rectangles for a thick border.
                SDL_RenderDrawRect(renderer, &compRect);
                compRect.x++; compRect.y++; compRect.w -= 2; compRect.h -= 2;
                SDL_RenderDrawRect(renderer, &compRect);
                compRect.x++; compRect.y++; compRect.w -= 2; compRect.h -= 2;
                SDL_RenderDrawRect(renderer, &compRect);
            }

            // Set the window title to show the result of the round.
            if (result != -1)
            {
                // Use the ternary operator as a compact if-else chain to select the message.
                const char *msg = (result == 0) ? "Draw!" : (result == 1) ? "You Won!!!" : "Computer Won!!!";
                SDL_SetWindowTitle(win, msg);
            }
        }

        // Update the screen with everything that has been drawn in this frame.
        SDL_RenderPresent(renderer);
    }

    // --- Cleanup Section ---
    // Destroy the renderer and the window to free up memory.
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(win);
    // Shut down all SDL subsystems.
    SDL_Quit();

    // Return 0 to indicate the program exited successfully.
    return 0;
}