/*
* Charles Kahlenberg 
* created: 2/2/26 
* last edit: 2/5/26
* an ASCII renditon of Tik-Tak-Toe
*/

// featuring a fairly intelligent AI opponent
//   the AI will block player wins and take its own wins when possible
//   aswell, the AI will prioritize placing next to its own pieces

//IMPORTS
#include <iostream>
#include <string>
#include <array>

#include <cstdlib> //used for rand()
#include <ctime> //used to get a new seed

#include <vector> //used for arrays when length isnt known!

using namespace std;
//FUNCTIONS

//takes in the current grid by reference and draws it, simple as pie
void draw(string (&arr)[5][3]);

//adds an X or an O at a given index to the grid
void addChar(int row, int col, char XorO, string(&arr)[5][3]);


//returns the ai's next choice as a coordinate
array<int, 2> AIChoice(int(&arr)[3][3]);

//checks for a win condition, returns false if there is a win, true otherwise
bool winCheck(int(&arr)[3][3]);

int main() {
	std::srand(std::time(nullptr)); //reseed rand()
	
	//VARIABLES r  c 
	string grid[5][3] = {
		{"|       |","|       |","|       |"}, //each "open" box has 7 spaces in it, replace the midpoint aka the 4th space
		{"+-------+","+-------+","+-------+"},
		{"|       |","|       |","|       |"},
		{"+-------+","+-------+","+-------+"},
		{"|       |","|       |","|       |"},
	};

	//used for the AI to know the game situation, 0 = not placed, 1 = player, 2 = computer
	int game[3][3] = {
		{0,0,0},
		{0,0,0},
		{0,0,0},
	};

	string sec;
	string choice;
	string choice2;

	char player;
	char computer;
	
	int row;
	int col;
	
	bool gameState = true; //false when the game ends!

	//print out the grid as it stands
	
	/*********   RUN   *********/
	while (true) {//loop to make sure user puts in a valid input
		cout << "Welcome to Tik-Tak-Toe! Chose whether you'll use (X)'s or (O)'s: ";
		cin >> choice;

		if (choice == "X") {
			player = 'X';
			computer = 'O';
			break;
		}
		else if (choice == "O") {
			player = 'O';
			computer = 'X';
			break;
		}
		cout << "Error: wrong input, try again!" << endl;

	}
	

	while (gameState) {
		//get row and column
		while (true) {//while loop to ensure valid input
			cout << "Choose your row and your column (top, middle, bottom) (right, middle, left): ";
			cin >> choice;
			cin >> choice2;

			if (choice == "top" or choice == "middle" or choice == "bottom") {//check for valid input
				//if tower to assign correct choice
				if (choice == "top") {
					row = 1;
				}
				else if (choice == "middle") {
					row = 2;
				}
				else {
					row = 3;
				}
			}
			else {
				cout << "Error: wrong input, try again!" << endl;
				continue;
			}

			if (choice2 == "left" or choice2 == "middle" or choice2 == "right") {//check for valid input
				//if tower to assign correct choice
				if (choice2 == "right") {
					col = 3;
				}
				else if (choice2 == "middle") {
					col = 2;
				}
				else {
					col = 1;
				}
			}
			else {
				cout << "Error: wrong input, try again!" << endl;
				continue;
			}




			if (player == 'X') {

			}
			break;
		}

		//verify that the chosen position is valid
		if (game[row - 1][col - 1] != 0) {
			cout << "Error: position already taken, try again!" << endl;
			continue;
		}

		//add to grid and print
		addChar(row, col, player, grid);

		game[row-1][col-1] = 1; //1 for player at that index

		draw(grid);

		//AI turn
		array<int, 2> AIchoice = AIChoice(game);

		//check to see if AI has any valid moves left
		if (AIchoice[0] == -1 and AIchoice[1] == -1) { gameState = false; }

		if (!(gameState)) { continue; }

		row = AIchoice[0] + 1; //+1 to convert from 0-2 to 1-3
		col = AIchoice[1] + 1;

		addChar(row, col, computer, grid);//add AI choice to grid

		cout << "Computer chose row " << row << " and column " << col << "\n";

		game[row-1][col-1] = 2; //2 for computer at that index


		//display the game 2d array for testing purposes
		for (int r = 0; r < 3; r++) {
			for (int c = 0; c < 3; c++) {
				cout << game[r][c] << " ";
			}
			cout << "\n";
		}


		//draw the grid again
		draw(grid);

		gameState = winCheck(game);

		if (!(gameState)) { continue; }

		cout << gameState << "\n";
	}

	cout << "Game Over!" << endl;

	return 0;
}

bool winCheck(int(&arr)[3][3]) {
	//takes in the game array and checks for a win condition
	for (int r = 0; r < 3; ++r) {            // arr is 3x3
		for (int c = 0; c < 3; ++c) {
			//check rows, cols, and diagonals for a win
			if ((arr[r][0] == 2 && arr[r][1] == 2 && arr[r][2] == 2) || //row
				(arr[0][c] == 2 && arr[1][c] == 2 && arr[2][c] == 2) || //col
				(r == c && arr[0][0] == 2 && arr[1][1] == 2 && arr[2][2] == 2) || //main diagonal
				(r + c == 2 && arr[0][2] == 2 && arr[1][1] == 2 && arr[2][0] == 2)) { //anti diagonal
				return false;
				}

			if ((arr[r][0] == 1 && arr[r][1] == 1 && arr[r][2] == 1) || //row
				(arr[0][c] == 1 && arr[1][c] == 1 && arr[2][c] == 1) || //col
				(r == c && arr[0][0] == 1 && arr[1][1] == 1 && arr[2][2] == 1) || //main diagonal
				(r + c == 2 && arr[0][2] == 1 && arr[1][1] == 1 && arr[2][0] == 1)) { //anti diagonal
				return false;
				}
		}
	}
	return true; //no win found
}

//takes in the current game (game array) and determines the next move
//looks for possible player wins and computer wins and prioritizes placing there, 
//then priotitizes placing next to an already placed computer x or o, 
//and if nothing else places at a random, valid, point
array<int, 2> AIChoice(int(&arr)[3][3]) {
    array<int, 2> coordinate = { -1, -1 };


		// THIS WAS WRITTEN WITH AI
		//check for possible player wins and block them, also check for possible computer wins and place there, this is done in the same loop to save time, if a player win and computer win are both possible, the computer win will be prioritized
		for (int r = 0; r < 3; ++r) {            // arr is 3x3
			for (int c = 0; c < 3; ++c) {

				if (arr[r][c] == 0) { //only check empty spots
					//check if placing here would win for the computer
					arr[r][c] = 2; //temporarily place computer piece here

					//check rows, cols, and diagonals for a win
					if ((arr[r][0] == 2 && arr[r][1] == 2 && arr[r][2] == 2) || //row
						(arr[0][c] == 2 && arr[1][c] == 2 && arr[2][c] == 2) || //col
						(r == c && arr[0][0] == 2 && arr[1][1] == 2 && arr[2][2] == 2) || //main diagonal
						(r + c == 2 && arr[0][2] == 2 && arr[1][1] == 2 && arr[2][0] == 2)) { //anti diagonal
						return coordinate = { r, c }; //place here to win
					}

					arr[r][c] = 1; //temporarily place player piece here to check for player win
					if ((arr[r][0] == 1 && arr[r][1] == 1 && arr[r][2] == 1) || //row
						(arr[0][c] == 1 && arr[1][c] == 1 && arr[2][c] == 1) || //col
						(r == c && arr[0][0] == 1 && arr[1][1] == 1 && arr[2][2] == 1) || //main diagonal
						(r + c == 2 && arr[0][2] == 1 && arr[1][1] == 1 && arr[2][0] == 1)) { //anti diagonal
						arr[r][c] = -1; //reset this spot before returning, -1 means "blocked"
						return coordinate = { r, c }; //place here to block player win
					}
					arr[r][c] = 0; //reset this spot before moving on
				}
			}
		}
		//THIS WAS WRITTEN WITH AI
		//if no winning moves are found, priotize placing next to an already placed computer piece
		for (int r = 0; r < 3; ++r) {            // arr is 3x3
			for (int c = 0; c < 3; ++c) {
				if (arr[r][c] == 2) { //found a computer piece
					//check all 4 directions for an empty spot
					if (r > 0 && arr[r - 1][c] == 0) { //up
						coordinate[0] = r - 1;
						coordinate[1] = c;
						return coordinate;
					}
					if (r < 2 && arr[r + 1][c] == 0) { //down
						coordinate[0] = r + 1;
						coordinate[1] = c;
						return coordinate;
					}
					if (c > 0 && arr[r][c - 1] == 0) { //left
						coordinate[0] = r;
						coordinate[1] = c - 1;
						return coordinate;
					}
					if (c < 2 && arr[r][c + 1] == 0) { //right
						coordinate[0] = r;
						coordinate[1] = c + 1;
						return coordinate;
					}
				}
			}
		}


		// simple random choice AI if all else fails

    // collect available spots as vector of pairs
    vector<vector<int>> availible;
    for (int r = 0; r < 3; ++r) {            // arr is 3x3
        for (int c = 0; c < 3; ++c) {
            if (arr[r][c] == 0) {
                availible.push_back({ r, c });
            }
        }
    }

		if (availible.empty()) { return coordinate;} // nothing to choose will return -1,-1

    // pick a random valid index
    size_t index = std::rand() % availible.size();

    // extract into std::array<int,2>
    coordinate[0] = availible[index][0];
    coordinate[1] = availible[index][1];

    return coordinate;
}

void addChar(int row,int col,char XorO, string (&arr)[5][3]) {
	string sec = arr[row][col];

	row = (int)(row * 1.67); //multiply by 1.67 so that the index skips over the "inbetween" lines

	arr[row - 1][col - 1][(sec.length() / 2)] = XorO;
}

void draw(string(&arr)[5][3]) {
	cout << "\n";
	for (int r = 0; r < 5; r++) {//row first
		for (int c = 0; c < 3; c++) {//col second
			cout << arr[r][c];
		}
		cout << "\n";
	}
	cout << "\n";
}