/// MG: Comments are added throughout, all starting with "MG:" so you can search to find them.
///		I've asked you to fix something in this program. Search for "TODO:" to find it

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

/// MG: Nice, regions are helpful for organising, good idea!
#pragma region Functions Declaration
/*
Functions Declaration
*/

// Setup
int Setup(string inputGridFilePath, char grid[9][9], int remainingShips, bool revealedGrid[9][9]);

// Update Tick, returns false to stop update loop
bool Update(int &currentAttempts, int maxAttempts, int &remainingShips, char grid[9][9], bool revealedGrid[9][9], string &previousHit);

// Display grid in console
void RenderGrid(bool cheat, char grid[9][9], bool revealedGrid[9][9]);

// Take user intput
void Input(int maxAttempts, int& currentAttempts, string& previousHit, int& remainingShips, char grid[9][9], bool revealedGrid[9][9]);

// Load the grid from the file
int LoadGridFromFile(string inputGridFilePath, char grid[9][9], int remainingShips);

// Fill
void FillBoolGrid(bool gridFillValue, bool revealedGrid[9][9]);

#pragma endregion


#pragma region Variables Declaration
/*
Variables Declaration
*/

/// MG: This here is a significant problem. In languages like C++, it is almost always a bad idea to use Global Variables.
///		These are variables that are not within a Scope. 
///		Scopes include Namespaces, Functions, Classes, Conditional Statements and so on. Anything that is within curly brackets { } is a scope.

///		C++ is very powerful, but that makes it very easy to misuse or do something with unexxpected consequences. Global variables are one of the easiest ways
///		to break your code without realising, or knowing what the issue is. A simple example is this: I can set remainingShips to be -100 inside Render. Should Render even be able to see remainingShips?

///		For this exercise, anything you need to be available to other functions, you will need to create in main, and pass through as function arguments. 
///		If something isn't used in a function it shouldn't be accessible there.

/// TODO: I want you to fix this file to not use global variables at all. 
///		  If it needs to go into a function, pass it in. 
///		  If it needs to come out of a function, return it.
///		  (It will be useful to remember that changing a value in an array passed into a function will persist after a function finishes - it does not need returning)


#pragma endregion


int main() 
{
	// init grid, 0 = empty    B = battleship
	char grid[9][9];
	// init visible grid, false = hidden    true = revealed
	bool revealedGrid[9][9];
	int remainingShips = 0;

	// Max number of attempts
	int maxAttempts = 20;
	// Current number of attempts
	int currentAttempts = 0;

	// File path to grid layout
	string inputGridFilePath = "data/ae5.mdd";

	string previousHit = "empty";

	remainingShips = Setup(inputGridFilePath, grid, remainingShips, revealedGrid);

	//LoadGridFromFile();
	//RenderGrid();

	//bool run = true;
	//while (run) {
	//	run = Update();
	//}

	while (Update(currentAttempts, maxAttempts, remainingShips, grid, revealedGrid, previousHit));

	system("pause");


	return 0;
}


/// MG: Good! Nice use of the while loop to track to the end of the file!
int LoadGridFromFile(string inputGridFilePath, char grid[9][9], int remainingShips)
{
	// Open input file
	ifstream inputGridFile;
	inputGridFile.open(inputGridFilePath);


	// Check file opened correctly
	if (!inputGridFile.is_open())
	{
		cout << "Error opening grid file";
		return remainingShips;
	}

	// Counter for each line
	int counter = 0;

	string line;

	// Read Files Data
	while (!inputGridFile.eof()) 
	{
		inputGridFile >> line;
		for (int i = 0; i < 9; i++) 
		{
			// Transfer line to grid
			grid[counter][i] = line.c_str()[i];
			if (line.c_str()[i] == 'B')
			{
				remainingShips++;
			}
		}

		// Increment counter
		counter++;
	}

	inputGridFile.close();

	return remainingShips;
}

int Setup(string inputGridFilePath, char grid[9][9], int remainingShips, bool revealedGrid[9][9])
{
	// Setup revealed grid
	FillBoolGrid(false, revealedGrid);

	remainingShips = LoadGridFromFile(inputGridFilePath, grid, remainingShips);

	return remainingShips;
}

/// MG: make sure your names make sense, or use comments. What is "gridBool" for? Think of a better name!
void FillBoolGrid(bool gridFillValue, bool revealedGrid[9][9])
{
	for (int r = 0; r < 9; r++)
	{
		for (int c = 0; c < 9; c++)
		{
			revealedGrid[r][c] = gridFillValue;
		}
	}
}

/// MG: Good, and nice to see the cheat implementation via a passed parameter!
void RenderGrid(bool cheat, char grid [9][9], bool revealedGrid[9][9])
{
	// Clear Console
	system("cls");

	// First Row
	// I_0_1_2_3_4_5_6_7_8_9	_ = Space	I = First Column
	cout << "  A B C D E F G H I" << endl;

	// Other Rows
	for (int r = 0; r < 9; r++)
	{
		cout << r + 1;
		for (int c = 0; c < 9; c++)
		{
			char renderChar = '~';
			if (revealedGrid[r][c] == true || cheat)
			{
				renderChar = grid[r][c];
			}
			cout << " " << renderChar;
		}
		cout << endl;
	}

	/// MG: Whoops! (See comment above about GLobal Variables!)
	///  	remainingShips = -100;
}

void Input(int maxAttempts, int &currentAttempts, string &previousHit, int &remainingShips, char grid[9][9], bool revealedGrid[9][9])
{
	string input;
	
	cout << "Remaining Ammo: " << maxAttempts - currentAttempts << endl;
	if (previousHit != "empty")
	{
		cout << previousHit << endl;
	}
	cout << "Target Grid Square: ";

	getline(cin, input);

	cout << endl;

	// cheat -> Cheat to see the grid
	if (input == "cheat")
	{
		// Re-Render the Grid (true to render cheat grid)
		RenderGrid(true, grid, revealedGrid);
		//remainingShips = 0;
		system("pause");
		return;
	}

	/// MG: Nice extra testing cheats!

	// ca -> Set number of current attempts to 19
	else if (input == "ca")
	{
		currentAttempts = 19;
		return;
	}
	// win -> Reveal whole grid, sety remaining targets to 0
	else if (input == "win")
	{
		FillBoolGrid(true, revealedGrid);
		remainingShips = 0;
		return;
	}

	/// MG: This is a fine solution for now, but think about how you might need to adapt this if I asked for a 15x15 grid!
	if (input.length() > 2)
	{
		cout << "Unkown Grid Coordinate";
		return;
	}

	// Letter (Lower case)
	char letter = tolower(input.c_str()[0]);
	// Number (-1)
	int number = atoi(input.substr(1).c_str()) - 1;

	if (letter >= 'a' && letter <= 'i' && number != 9)
	{
		int row = number;
		int column = (letter - 'a');
		if (revealedGrid[row][column] == true)
		{
			previousHit = "Location already fired at";
			return;
		}
		revealedGrid[row][column] = true;
		currentAttempts++;

		if (grid[row][column] == 'B')
		{
			previousHit = "Hit";
			remainingShips--;
			return;
		}

		previousHit = "Miss";
		return;
	}

	cout << "Unkown Grid Coordinate";
}

bool Update(int& currentAttempts, int maxAttempts, int& remainingShips, char grid[9][9], bool revealedGrid[9][9], string& previousHit)
{
	RenderGrid(false, grid, revealedGrid);
	Input(maxAttempts, currentAttempts, previousHit, remainingShips, grid, revealedGrid);

	if (currentAttempts >= maxAttempts) 
	{
		RenderGrid(false, grid, revealedGrid);
		cout << "Ammunition Depleted" << endl;

		return false;
	}
	else if (remainingShips == 0) 
	{
		RenderGrid(false, grid, revealedGrid);
		cout << "All targets destroyed" << endl;

		return false;
	}

	return true;
}


/* MG: 
	This is a solid effort overall, marred only by the global variable issue. 
	You've executed on the task well, and done a solid job producing sensible functions and algorithms.

	Good work!
*/
