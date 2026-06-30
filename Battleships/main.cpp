#include <iostream>
#include <fstream>
#include <string>

using namespace std;

#pragma region Functions Declaration
/*
Functions Declaration
*/

// Setup
void Setup();

// Update Tick, returns false to stop update loop
bool Update();

// Display grid in console
void RenderGrid(bool cheat);

// Take user intput
void Input();

// Load the grid from the file
void LoadGridFromFile();

// Fill
void FillBoolGrid(bool gridBool);

#pragma endregion


#pragma region Variables Declaration
/*
Variables Declaration
*/

// init grid, 0 = empty    B = battleship
char grid[9][9];
// init visible grid, false = hidden    true = revealed
bool revealedGrid[9][9];
int remainingShips;

// Max number of attempts
int maxAttempts = 20;
// Current number of attempts
int currentAttempts = 0;

// File path to grid layout
string inputGridFilePath = "data/ae5.mdd";

string previousHit = "empty";

#pragma endregion



int main() 
{

	Setup();
	//LoadGridFromFile();
	//RenderGrid();

	//bool run = true;
	//while (run) {
	//	run = Update();
	//}

	while (Update());

	system("pause");


	return 0;
}

void LoadGridFromFile() 
{
	// Open input file
	ifstream inputGridFile;
	inputGridFile.open(inputGridFilePath);


	// Check file opened correctly
	if (!inputGridFile.is_open())
	{
		cout << "Error opening grid file";
		return;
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
}

void Setup()
{
	// Setup revealed grid
	FillBoolGrid(false);

	LoadGridFromFile();
}

void FillBoolGrid(bool gridBool) 
{
	for (int r = 0; r < 9; r++)
	{
		for (int c = 0; c < 9; c++)
		{
			revealedGrid[r][c] = gridBool;
		}
	}
}

void RenderGrid(bool cheat)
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

}

void Input() 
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
		RenderGrid(true);
		//remainingShips = 0;
		system("pause");
		return;
	}
	// ca -> Set number of current attempts to 19
	else if (input == "ca")
	{
		currentAttempts = 19;
		return;
	}
	// win -> Reveal whole grid, sety remaining targets to 0
	else if (input == "win")
	{
		FillBoolGrid(true);
		remainingShips = 0;
		return;
	}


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

bool Update()
{
	RenderGrid(false);
	Input();

	if (currentAttempts >= maxAttempts) 
	{
		RenderGrid(false);
		cout << "Ammunition Depleted" << endl;

		return false;
	}
	else if (remainingShips == 0) 
	{
		RenderGrid(false);
		cout << "All targets destroyed" << endl;

		return false;
	}

	return true;
}