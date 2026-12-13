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

void freeBoard(char**& board, int rows) {
	for (int i = 0; i < rows; i++) {
		delete[] board[i];
		board[i] = nullptr;
	}
	delete[] board;
	board = nullptr;
}

int main() {
	int rows = 0;
	int cols = 0;
	char** board = nullptr;

	std::cin >> rows >> cols;

	board = allocateBoard(rows, cols);
	fillBorder(board, rows, cols);
	printBoard(board, rows, cols);
	freeBoard(board, rows);

}