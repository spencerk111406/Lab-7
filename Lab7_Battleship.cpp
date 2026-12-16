#include <iostream>
#include <iomanip>
#include <string>
#include <stdlib.h>
#include <time.h>

/****************************************
Spencer Kitchen
Computer Science Fall 2026
Lab 7 - Battleship
****************************************/

// Pre: A 10 by 10 grid exists.
// Post: Every square contains water.
void initializeGrid(char grid[][10]);
// Pre: The grid is initialized.
// Post: The grid and coordinate labels are displayed.
void displayGrid(char grid[][10]);
// Pre: Input is available or the stream has ended.
// Post: Returns a number in range, or 0 if input ends.
int readNumber(int low, int high);
// Pre: x and y are board coordinates; direction is 1-4.
// Post: Returns true if the entire ship fits on water.
bool validPlacement(char grid[][10], int x, int y, int size, int direction);
// Pre: The placement has been validated.
// Post: All squares of the ship contain #.
void placeShip(char grid[][10], int x, int y, int size, int direction);
// Pre: The grid contains only water.
// Post: Five ships are placed, or false is returned if input ends.
bool setupFleet(char grid[][10], bool computer);
// Pre: Both grids are initialized; x and y are valid untried coordinates.
// Post: Both grids record the shot; hits increases on a hit.
void fireShot(char ships[][10], char guesses[][10], int x, int y, int& hits);
// Pre: The computer still has ship squares remaining.
// Post: One new user shot is recorded, or false if input ends.
bool userFire(char ships[][10], char guesses[][10], int& hits);
// Pre: The user still has ship squares remaining.
// Post: One new computer shot is recorded and the user grid is shown.
void computerFire(char ships[][10], char guesses[][10], int& hits);
// Pre: Wins and losses are initialized.
// Post: A completed game updates the score; false indicates input ended.
bool playGame(int& wins, int& losses);

int main()
{
    int wins = 0, losses = 0;
    int again = 1;
    srand(time(NULL));
    while (again == 1)
    {
        if (!playGame(wins, losses))
            return 0;
        std::cout << "Wins: " << wins << "  Losses: " << losses << '\n';
        std::cout << "Play again? 1 = Yes, 2 = No: ";
        again = readNumber(1, 2);
    }
    return 0;
}

void initializeGrid(char grid[][10])
{
    for (int y = 0; y < 10; y++)
        for (int x = 0; x < 10; x++)
            grid[y][x] = '~';
}

void displayGrid(char grid[][10])
{
    std::cout << "   ";
    for (int x = 1; x <= 10; x++)
        std::cout << std::setw(3) << x;
    std::cout << '\n';
    for (int y = 0; y < 10; y++)
    {
        std::cout << std::setw(3) << y + 1;
        for (int x = 0; x < 10; x++)
            std::cout << std::setw(3) << grid[y][x];
        std::cout << '\n';
    }
}

int readNumber(int low, int high)
{
    int number;
    while (true)
    {
        if (std::cin >> number)
        {
            if (number >= low && number <= high)
                return number;
        }
        else
        {
            if (std::cin.eof())
                return 0;
            std::cin.clear();
        }
        std::cin.ignore(10000, '\n');
        std::cout << "Enter a number from " << low << " to " << high << ": ";
    }
}

bool validPlacement(char grid[][10], int x, int y, int size, int direction)
{
    for (int i = 0; i < size; i++)
    {
        if (x < 1 || x > 10 || y < 1 || y > 10)
            return false;
        if (grid[y - 1][x - 1] != '~')
            return false;
        if (direction == 1) x++;
        else if (direction == 2) y++;
        else if (direction == 3) x--;
        else if (direction == 4) y--;
    }
    return true;
}

void placeShip(char grid[][10], int x, int y, int size, int direction)
{
    for (int i = 0; i < size; i++)
    {
        grid[y - 1][x - 1] = '#';
        if (direction == 1) x++;
        else if (direction == 2) y++;
        else if (direction == 3) x--;
        else if (direction == 4) y--;
    }
}

bool setupFleet(char grid[][10], bool computer)
{
    int sizes[5] = {5, 4, 3, 3, 2};
    std::string names[5] = {"Carrier", "Battleship", "Cruiser", "Submarine", "Destroyer"};
    int x, y, direction;
    for (int ship = 0; ship < 5; ship++)
    {
        do
        {
            if (computer)
            {
                x = rand() % 10 + 1;
                y = rand() % 10 + 1;
                direction = rand() % 4 + 1;
            }
            else
            {
                displayGrid(grid);
                std::cout << "Place " << names[ship] << " (" << sizes[ship] << ")\n";
                std::cout << "X (1-10): ";
                x = readNumber(1, 10);
                if (x == 0) return false;
                std::cout << "Y (1-10): ";
                y = readNumber(1, 10);
                if (y == 0) return false;
                std::cout << "1 Right, 2 Down, 3 Left, 4 Up: ";
                direction = readNumber(1, 4);
                if (direction == 0) return false;
                if (!validPlacement(grid, x, y, sizes[ship], direction))
                    std::cout << "Invalid placement. Try again.\n";
            }
        } while (!validPlacement(grid, x, y, sizes[ship], direction));
        placeShip(grid, x, y, sizes[ship], direction);
    }
    return true;
}

void fireShot(char ships[][10], char guesses[][10], int x, int y, int& hits)
{
    char result = 'M';
    if (ships[y - 1][x - 1] == '#')
    {
        result = 'H';
        hits++;
        std::cout << "HIT!\n";
    }
    else
        std::cout << "MISS!\n";
    ships[y - 1][x - 1] = result;
    guesses[y - 1][x - 1] = result;
}

bool userFire(char ships[][10], char guesses[][10], int& hits)
{
    int x, y;
    std::cout << "Your guess grid:\n";
    displayGrid(guesses);
    do
    {
        std::cout << "Fire X (1-10): ";
        x = readNumber(1, 10);
        if (x == 0) return false;
        std::cout << "Fire Y (1-10): ";
        y = readNumber(1, 10);
        if (y == 0) return false;
        if (guesses[y - 1][x - 1] != '~')
            std::cout << "Already fired there. Try again.\n";
    } while (guesses[y - 1][x - 1] != '~');
    fireShot(ships, guesses, x, y, hits);
    displayGrid(guesses);
    return true;
}

void computerFire(char ships[][10], char guesses[][10], int& hits)
{
    int x, y;
    do
    {
        x = rand() % 10 + 1;
        y = rand() % 10 + 1;
    } while (guesses[y - 1][x - 1] != '~');
    std::cout << "Computer fires at (" << x << ", " << y << ")\n";
    fireShot(ships, guesses, x, y, hits);
    std::cout << "Your ship grid:\n";
    displayGrid(ships);
}

bool playGame(int& wins, int& losses)
{
    char userShips[10][10], userGuesses[10][10];
    char computerShips[10][10], computerGuesses[10][10];
    const int fleetSize = 17;
    int userHits = 0, computerHits = 0;
    int choice = 0;
    initializeGrid(userShips);
    initializeGrid(userGuesses);
    initializeGrid(computerShips);
    initializeGrid(computerGuesses);
    std::cout << "\nBATTLESHIP\n~ Water  # Ship  H Hit  M Miss\n";
    setupFleet(computerShips, true);
    if (!setupFleet(userShips, false)) return false;
    displayGrid(userShips);
    while (userHits < fleetSize && computerHits < fleetSize && choice != 3)
    {
        std::cout << "1 Fire, 2 View your ships, 3 Surrender: ";
        choice = readNumber(1, 3);
        if (choice == 0) return false;
        if (choice == 1)
        {
            if (!userFire(computerShips, userGuesses, userHits)) return false;
            if (userHits < fleetSize)
                computerFire(userShips, computerGuesses, computerHits);
        }
        else if (choice == 2)
            displayGrid(userShips);
    }
    if (userHits == fleetSize)
    {
        wins++;
        std::cout << "You win!\n";
    }
    else
    {
        losses++;
        std::cout << "You lose!\n";
    }
    return true;
}
