#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>//for shuffle function
#include <random>//for mt19937 and random_device functions
#include <iomanip>//for setw function
#include <chrono>//for chrono function

//global declarations
int rows, cols, totalCards, totalPairs, difficultyChoice;
//dynamic memory pointers
char* cards = nullptr;//Addresses the dynamically allocated array containing card symbols
bool* revealed = nullptr;//Addresses the dynamically allocated array containing card visibility states

//function prototypes
void displayTitle();
void showMainMenu();
int getMenuChoice();
void showInstructions();
void pauseScreen();
int selectDifficulty();
void configureDifficulty(int difficultyChoice);
void allocateBoard();
void releaseBoard();
void generateCards();
void displayBoard();
int getCardSelection();
void displayVictoryScreen(int attempts, int totalSeconds);
int getReplayChoice();

int main() {

    int choice;
    do {
        displayTitle();
        showMainMenu();
        choice = getMenuChoice();
        std::cout << std::string(40, '-') << "\n";

        switch (choice) {
        case 1: {
            int replayChoice;

            do {
                difficultyChoice = selectDifficulty();
                std::cout << std::string(40, '-') << "\n";

                configureDifficulty(difficultyChoice);
                allocateBoard();

                generateCards();
                displayBoard();

                int matchedPairs = 0;//counts how many pairs the player has succesfully matched
                int attempts = 0;//counts how many pair of card selections the player has made

                //using steady_clock as it is designed for measuring elapsed time and isnt affected by changes to the system clock
                auto startTime = std::chrono::steady_clock::now();//this records the starting time
                while (matchedPairs < totalPairs) {
                    int firstCard = getCardSelection();
                    revealed[firstCard] = true;
                    displayBoard();
                    int secondCard = getCardSelection();
                    revealed[secondCard] = true;
                    displayBoard();

                    //check if cards match
                    if (cards[firstCard] == cards[secondCard]) {
                        std::cout << "  MATCH FOUND!";
                        matchedPairs++;
                    }
                    else {
                        std::cout << "  NOT A MATCH!";
                        pauseScreen();
                        revealed[firstCard] = false;
                        revealed[secondCard] = false;
                    }
                    attempts++;

                    displayBoard();
                    std::cout << std::string(40, '-') << "\n";
                    std::cout << "  ATTEMPTS     : " << attempts << "\n";
                    std::cout << "  MATCHED PAIRS: " << matchedPairs << " / " << totalPairs << "\n\n";
                }
                auto endTime = std::chrono::steady_clock::now();//this records the ending time

                //calculate elapsed seconds
                auto elapsedSeconds = std::chrono::duration_cast<std::chrono::seconds>(endTime - startTime);
                //formate the timer
                int totalSeconds = elapsedSeconds.count();//using .count() to obtain whole seconds

                //calling displayVictoryScreen function
                displayVictoryScreen(attempts, totalSeconds);

                //replay loop
                replayChoice = getReplayChoice();

                //release memory after each completed game
                releaseBoard();
            } while (replayChoice == 1);
            break;
        }
        case 2: {
            showInstructions();
            break;
        }
        case 3: {
            releaseBoard();
            std::cout << "  Exiting game! Thank you for playing..." << "\n";
            break;
        }
        }
    } while (choice != 3);
    return 0;
}
//defining displayTitle function
void displayTitle() {
    std::cout << std::string(40, '=') << "\n";
    std::cout << std::string(12, ' ') << "MEMORY CHALLENGE" << std::string(12, ' ') << "\n";
    std::cout << std::string(40, '=') << "\n\n";
}
//defining showMainMenu function
void showMainMenu() {
    std::cout << "  [1] Start New Game" << "\n";
    std::cout << "  [2] How To Play" << "\n";
    std::cout << "  [3] Exit Game" << "\n\n";
    std::cout << std::string(40, '=') << "\n";
}
//defining getMenuChoice function
int getMenuChoice() {
    int choice;

    do {
        std::string input;
        std::cout << "  Enter your choice: ";
        std::getline(std::cin, input);

        //check if valid input
        std::stringstream ss(input);
        if (ss >> choice) {//extracts integer from input
            std::string extra;
            if (!(ss >> extra)) {//if no extra character is found
                if (choice >= 1 && choice <= 3) {
                    return choice;
                }
            }
        }
        std::cout << "  Invalid Input! Please enter the valid number from Menu.\n";
    } while (true);
}
//defining showInstructions function
void showInstructions() {
    std::cout << "\n" << std::string(40, '-') << "\n";
    std::cout << std::string(15, ' ') << "HOW TO PLAY" << std::string(14, ' ') << "\n";
    std::cout << std::string(40, '-') << "\n\n";
    std::cout << "  1. A board containing hidden cards will appear." << "\n";
    std::cout << "  2. Select two cards during each turn." << "\n";
    std::cout << "  3. Matching cards remain revealed." << "\n";
    std::cout << "  4. Non-matching cards become hidden again." << "\n";
    std::cout << "  5. Find all matching pairs to win!" << "\n\n";
    pauseScreen();
}
//defining pauseScreen function
void pauseScreen() {
    std::cout << "\n" << "  Press Enter to continue!...\n";
    std::cout << std::string(40, '-');
    //wait for user to press Enter
    std::string pause;
    std::getline(std::cin, pause);
}
//defining selectDifficulty function
int selectDifficulty() {
    std::cout << "\n" << std::string(40, '-') << "\n";
    std::cout << std::string(11, ' ') << "SELECT DIFFICULTY" << std::string(11, ' ') << "\n";
    std::cout << std::string(40, '-') << "\n\n";
    std::cout << "  1. Easy" << "\n";
    std::cout << "  2. Medium" << "\n";
    std::cout << "  3. Hard" << "\n\n";
    std::cout << std::string(40, '-') << "\n";

    int difficultyChoice = getMenuChoice();//for difficulty choice validation
    return difficultyChoice;
}
//defining configureDifficulty function
void configureDifficulty(int difficultyChoice) {
    switch (difficultyChoice) {
    case 1: {
        rows = 4;
        cols = 4;
        break;
    }
    case 2: {
        rows = 4;
        cols = 5;
        break;
    }
    case 3: {
        rows = 6;
        cols = 6;
        break;
    }
    }
    totalCards = rows * cols;
    totalPairs = totalCards / 2;
}
//defining allocateBoard function
void allocateBoard() {
    cards = new char[totalCards];//pointer cards addresses the character array in HEAP
    revealed = new bool[totalCards];//pointer revealed addresses the bool array in HEAP

    //initializing the cards array and revealed array
    for (int i = 0; i < totalCards; i++) {
        cards[i] = '?';
        revealed[i] = false;
    }
}
//defining releaseBoard function
void releaseBoard() {
    //free the memory from cards array
    delete[] cards;
    cards = nullptr;
    //free the memory from revealed array
    delete[] revealed;
    revealed = nullptr;
}
//defining generateCards function
void generateCards() {
    //generate pairs of cards
    int count = 0;
    char currentSymbol = 'A';
    for (int i = 0; i < totalCards; i++) {
        cards[i] = currentSymbol;
        count++;
        if (count == 2) {
            count = 0;
            currentSymbol++;
        }
    }

    //create a random number generator
    std::random_device rd;//source of seed data
    std::mt19937 g(rd());//pseudorandom number generator

    //shuffle the cards
    std::shuffle(cards, cards + totalCards, g);//begining of array: address of first element. end of array: arr + N, where N is no.of elements. alternative: std::end(arr) in modern C++. 

}
//defining displayBoard function
void displayBoard() {
    //display modes details
    if (difficultyChoice == 1) {
        std::cout << std::string(40, '-') << "\n";
        std::cout << std::string(10, ' ') << "EASY MODE . 4 x 4 BOARD" << std::string(10, ' ') << "\n";
        std::cout << std::string(40, '-') << "\n\n";
    }
    else if (difficultyChoice == 2) {
        std::cout << std::string(40, '-') << "\n";
        std::cout << std::string(10, ' ') << "MEDIUM MODE . 4 x 5 BOARD" << std::string(10, ' ') << "\n";
        std::cout << std::string(40, '-') << "\n\n";
    }
    else {
        std::cout << std::string(40, '-') << "\n";
        std::cout << std::string(10, ' ') << "HARD MODE . 6 x 6 BOARD" << std::string(10, ' ') << "\n";
        std::cout << std::string(40, '-') << "\n\n";
    }
    //converting 1D array into 2D for displaying board
    //row(i): current row displaying
    //cols: no.of columns the board have
    //col(j): current column displaying
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            int index = (i * cols) + j;

            //check revealed state of each card
            if (revealed[index] == true) {
                std::cout << std::setw(4) << cards[index] << "  ";
            }
            else {
                std::cout << std::setw(4) << index + 1 << "  ";
            }
        }
        std::cout << "\n\n";
    }
}
//defining getCardSelection function
int getCardSelection() {
    int position;

    do {
        std::string input;
        std::cout << "  Enter the position(1-" << totalCards << "): ";
        std::getline(std::cin, input);

        //check if valid input
        std::stringstream ss(input);
        if (ss >> position) {//extracts integer from input
            std::string extra;
            if (!(ss >> extra)) {//if no extra character is found
                if (position >= 1 && position <= totalCards) {
                    if (!revealed[position - 1]) {
                        return position - 1;
                    }
                }
            }
        }
        std::cout << "  Invalid Input! Please enter the valid number from Board.\n";
    } while (true);
}
//defining displayVictoryScreen function
void displayVictoryScreen(int attempts, int totalSeconds) {

    int pointsPerPair;//points per each correct matching pair
    std::cout << std::string(40, '-') << "\n\n";
    std::cout << std::string(12, ' ') << "CONGRATULATIONS!" << std::string(12, ' ') << "\n";
    std::cout << std::string(16, ' ') << "YOU WON!" << std::string(16, ' ') << "\n\n";
    std::cout << std::string(40, '-') << "\n";
    std::cout << std::string(14, ' ') << "GAME RESULTS" << std::string(14, ' ') << "\n";
    std::cout << std::string(40, '-') << "\n\n";
    std::cout << std::left << std::setw(20) << "Difficulty" << ": ";
    if (difficultyChoice == 1) {
        std::cout << "EASY" << "\n";
        pointsPerPair = 100;
    }
    else if (difficultyChoice == 2) {
        std::cout << "MEDIUM" << "\n";
        pointsPerPair = 150;
    }
    else {
        std::cout << "HARD" << "\n";
        pointsPerPair = 200;
    }
    //converting totalSeconds into minutes and seconds
    int minutes = totalSeconds / 60;
    int seconds = totalSeconds % 60;
    //implementing score system
    int baseScore = totalPairs * pointsPerPair;//maximum score for each mode
    int extraAttempts = attempts - totalPairs;//extra attempts beyound mimimum possible no.of attempts, which is equal to totalPairs
    int attemptPenalty = extraAttempts * 25;//penalty for each extra attempts
    int timePenalty = totalSeconds / 5;//-1 point penalty for every five seconds
    int finalScore = baseScore - attemptPenalty - timePenalty;//final score after both penalties deductions
    if (finalScore < 0) {//making sure finalScore never goes negative
        finalScore = 0;
    }

    std::cout << std::left << std::setw(20) << "Matched Pairs" << ": " << totalPairs << " / " << totalPairs << "\n";
    std::cout << std::left << std::setw(20) << "Total Attempts" << ": " << attempts << "\n";
    std::cout << std::left << std::setw(20) << "Completion Time" << ": " << std::setfill('0') << std::right << std::setw(2) << minutes << ":" << std::setw(2) << seconds << "\n\n";//setfill('0') specifies which character fills empty spaces, setw(2) specifies the minm width of the next output field.
    std::cout << std::setfill(' ') << std::left << std::setw(20) << "Base Score" << ": " << baseScore << "\n";
    std::cout << std::left << std::setw(20) << "Attempt Penalty" << ": " << attemptPenalty << "\n";
    std::cout << std::left << std::setw(20) << "Time Penalty" << ": " << timePenalty << "\n\n";
    std::cout << std::string(40, '-') << "\n";
    std::cout << std::left << std::string(12, ' ') << "Final Score" << ": " << finalScore << "\n";
    std::cout << std::string(40, '-') << "\n";
}
//defining getReplayChoice function
int getReplayChoice() {
    int replayChoice;

    std::cout << std::string(40, '-') << "\n";
    std::cout << std::string(13, ' ') << "GAME COMPLETED" << "\n";
    std::cout << std::string(40, '-') << "\n\n";
    std::cout << "  [1] Play Again" << "\n";
    std::cout << "  [2] Return To Main Menu" << "\n\n";
    std::cout << std::string(40, '-') << "\n";

    do {

        std::string input;
        std::cout << "  Enter your choice: ";
        std::getline(std::cin, input);

        //check if valid input
        std::stringstream ss(input);
        if (ss >> replayChoice) {//extracts integer from input
            std::string extra;
            if (!(ss >> extra)) {//if no extra character is found
                if (replayChoice >= 1 && replayChoice <= 2) {
                    return replayChoice;
                }
            }
        }
        std::cout << "  Invalid Input! Please enter the valid number from Menu.\n";
    } while (true);
}