/**
*
* Solution to course project # 01
* Introduction to programming course
* Faculty of Mathematics and Informatics of Sofia University
* Winter semester 2026/2027
*
* @author Aleksandar Kuchiev
* @idnumber 2MI0600715
* @compiler VC
*
* Console Snake game.
*
*/

#include <iostream>

const char SYMBOL_WALL = '#';
const char SYMBOL_EMPTY = '.';
const char SYMBOL_HEAD = 'O';
const char SYMBOL_BODY = 'o';
const char SYMBOL_APPLE = '@';
const char SYMBOL_POTION = '+';
const char SYMBOL_POISON = 'X';
const char SYMBOL_MINE = '*';

const int INITIAL_SNAKE_SIZE = 3;

const unsigned int LCG_MULTIPLIER = 1103515245u;
const unsigned int LCG_INCREMENT = 12345u;
const unsigned int LCG_MODULUS = 2147483648u;

char** allocateBoard(int rows, int cols)
{
	char** board = new char* [rows];

	for (int i = 0; i < rows; i++) {

		board[i] = new char[cols];
	}
	return board;
}

void fillBorder(char** board, int rows, int cols)
{
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (i == 0 || i == rows - 1 || j == 0 || j == cols - 1) {
				board[i][j] = SYMBOL_WALL;
			}
			else {
				board[i][j] = SYMBOL_EMPTY;
			}
		}
	}
}

void printBoard(char** board, int rows, int cols)
{
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			std::cout << board[i][j] << " ";
		}
		std::cout << "\n";
	}
}

void freeBoard(char**& board, int rows)
{
	for (int i = 0; i < rows; i++) {
		delete[] board[i];
		board[i] = nullptr;
	}
	delete[] board;
	board = nullptr;
}

unsigned int randNum(unsigned int& seed) {
	seed = (seed * LCG_MULTIPLIER + LCG_INCREMENT) % LCG_MODULUS;
	return seed;
}

void freeSpacesCounter(char** board, int rows, int cols, int& freeSpaces)
{
	freeSpaces = 0;

	for (int i = 1; i < rows - 1; i++) {
		for (int j = 1; j < cols - 1; j++) {
			if (board[i][j] == SYMBOL_EMPTY) {
				freeSpaces++;
			}
		}
	}
}

void snake(int rows, int cols, int* snakeRows, int* snakeCols, int snakeSize)
{
	int midRow = (rows / 2);
	int midCol = (cols / 2);
	if (midRow > 0 && midRow < rows - 1 && midCol > 0 && midCol < cols - 1) {
		for (int i = 0; i < snakeSize; i++) {
			snakeRows[i] = midRow;
			snakeCols[i] = midCol + i;
		}
	}
}

void placeSnakeOnBoard(char** board, int* snakeRows, int* snakeCols, int snakeSize, char head, char body) 
{
	for (int i = 0; i < snakeSize; i++) {
		if (i == 0) {
			board[snakeRows[i]][snakeCols[i]] = head;
		}
		else {
			board[snakeRows[i]][snakeCols[i]] = body;
		}
	}
}

void placeApple(char** const board, int rows, int cols, unsigned int& seed, int freeSpaces)
{
	int randRow = 0;
	int randCol = 0;

	if (freeSpaces >= 1) {
		do {
			randRow = (1 + (randNum(seed) % (rows - 2)));
			randCol = (1 + (randNum(seed) % (cols - 2)));
		} while (board[randRow][randCol] != SYMBOL_EMPTY);
		
		board[randRow][randCol] = SYMBOL_APPLE;
	}
}

void placePotion(char** const board, int rows, int cols, unsigned int& seed, int freeSpaces)
{
	int randRow = 0;
	int randCol = 0;

	if (freeSpaces >= 3) {
		do {
			randRow = (1 + (randNum(seed) % (rows - 2)));
			randCol = (1 + (randNum(seed) % (cols - 2)));
		} while (board[randRow][randCol] != SYMBOL_EMPTY);

		board[randRow][randCol] = SYMBOL_POTION;
	}
}

void placeMine(char** const board, int rows, int cols, unsigned int& seed, int freeSpaces)
{
	int randRow = 0;
	int randCol = 0;

	if (freeSpaces >= 3) {
		do {
			randRow = (1 + (randNum(seed) % (rows - 2)));
			randCol = (1 + (randNum(seed) % (cols - 2)));
		} while (board[randRow][randCol] != SYMBOL_EMPTY);

		board[randRow][randCol] = SYMBOL_MINE;
	}
}

void placePoison(char** const board, int rows, int cols, unsigned int& seed, int freeSpaces)
{
	int randRow = 0;
	int randCol = 0;

	if (freeSpaces >= 3) {
		do {
			randRow = (1 + (randNum(seed) % (rows - 2)));
			randCol = (1 + (randNum(seed) % (cols - 2)));
		} while (board[randRow][randCol] != SYMBOL_EMPTY);

		board[randRow][randCol] = SYMBOL_POISON;
	}
}

int main() {
	int rows = 0;
	int cols = 0;
	char** board = nullptr;
	int snakeSize = INITIAL_SNAKE_SIZE;
	char body = SYMBOL_BODY;
	char head = SYMBOL_HEAD;
	unsigned int seed = 0;
	int freeSpaces = 0;

	std::cin >> rows >> cols >> seed;

	int capacity = (rows - 2) * (cols - 2);
	int* snakeRows = new int[capacity];
	int* snakeCols = new int[capacity];

	board = allocateBoard(rows, cols);
	fillBorder(board, rows, cols);
	freeSpacesCounter(board, rows, cols, freeSpaces);
	snake(rows, cols, snakeRows, snakeCols, snakeSize);
	placeSnakeOnBoard(board, snakeRows, snakeCols, snakeSize, head, body);
	placeApple(board, rows, cols, seed, freeSpaces);
	freeSpacesCounter(board, rows, cols, freeSpaces);
	placePotion(board, rows, cols, seed, freeSpaces);
	freeSpacesCounter(board, rows, cols, freeSpaces);
	placePoison(board, rows, cols, seed, freeSpaces);
	freeSpacesCounter(board, rows, cols, freeSpaces);
	placeMine(board, rows, cols, seed, freeSpaces);
	printBoard(board, rows, cols);

	delete[] snakeRows;
	delete[] snakeCols;
	snakeRows = nullptr;
	snakeCols = nullptr;
	freeBoard(board, rows);
	return 0;

}