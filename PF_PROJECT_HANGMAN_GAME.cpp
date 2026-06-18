#include <stdio.h>
#include <string.h>

//Function Prototype 
void drawGallows(int lives);

int main() {
    // 1. BASIC VARIABLES
    
    char secretWord[] = "pakistan";  
    char progress[] = "________";   
    char guess;
    int lives = 6;
    int i;
    int foundMatch;

    printf("--- Welcome to Simple C Hangman! ---\n");

    // 2. THE MAIN LOOP
    
    while (lives > 0 && strcmp(secretWord, progress) != 0) {
        
        //DRAW THE HANGMAN HERE
        
        drawGallows(lives);
        
        // Display current game status
        
        printf("\nWord: %s\n", progress);
        printf("Lives left: %d\n", lives);
        
        // 3. THE HINT FEATURE
        
        if (lives <= 3) {
            printf("HINT: It is a South Asian country!\n");
        }
        
        // Get user input
        
        printf("Enter a letter: ");
        scanf(" %c", &guess); 

        foundMatch = 0; // Reset match checker for this turn

        // 4. CHECK THE LETTER
        
        for (i = 0; secretWord[i] != '\0'; i++) {
            if (secretWord[i] == guess) {
                progress[i] = guess; // Replace '_' with the correct letter
                foundMatch = 1;      // Mark that we found a match
            }
        }

        // 5. REDUCE LIVES IF WRONG
        
        if (foundMatch == 0) {
            lives--;
            printf("\nWrong guess!\n");
        } else {
            printf("\nGood guess!\n");
        }
    }

    // 6. FINAL GAME OVER CHECK
    
    if (strcmp(secretWord, progress) == 0) {
        printf("\nCongratulations! You won! The word was: %s\n", secretWord);
    } else {
        drawGallows(0); // Draw the final complete stick figure
        printf("\nGame Over! You ran out of lives. The word was: %s\n", secretWord);
    }

    return 0;
}

//THE HANGMAN DRAWING ENGINE

void drawGallows(int lives) {
    printf("\n");
    printf("  +---+\n");
    printf("  |   |\n");
    
    // Condition 1: Draw the Head (O) if lives drop to 5 or less
    
    if (lives <= 5) {
        printf("  O   |\n");
    } else {
        printf("      |\n");
    }
    
    // Condition 2: Draw Body/Arms based on remaining lives
    
    if (lives == 4) {
        printf("  |   |\n");     // Just body
    } else if (lives == 3) {
        printf(" /|   |\n");     // Body + Left arm
    } else if (lives <= 2) {
        printf(" /|\\  |\n");    // Full upper body (Both arms)
    } else {
        printf("      |\n");     // No body yet
    }
    
    // Condition 3: Draw Legs based on remaining lives
    
    if (lives == 1) {
        printf(" /    |\n");     // Just left leg
    } else if (lives == 0) {
        printf(" / \\  |\n");    // Full body dead man
    } else {
        printf("      |\n");     // No legs yet
    }
    
    printf("=========\n");
}

