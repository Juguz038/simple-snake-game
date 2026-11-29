#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <conio.h>
using namespace std;

const int GLOBALHEIGHT = 10;
const int GLOBALWIDTH = 30;
bool snakeMatrix[GLOBALWIDTH][GLOBALHEIGHT];
// auto initialized at flase because for some reason
// everything global works like it should

void updateSnake(int x, int y, bool state) {
	if (x < 0 || x >= GLOBALWIDTH || y < 0 || y >= GLOBALHEIGHT) {
		return;
	}
	snakeMatrix[x][y] = state;
}

struct Node {
	int x;
	int y;
	char direction;
	Node* link;

	Node(int x, int y) {
		this->x = x;
		this->y = y;
		this->link = nullptr;
		this->direction = 'e';
		//if you dont initialize direction here
		//the compiler screams at you (Scary)
	}
};

struct Snake {
	Node* head;
	string touch;
	bool dead;
	int tailX = 0;
	int tailY = 0;
	char tailDir = 'e';

	Snake() {
		this->head = new Node(0, 0);
		this->head->direction = 'e';
		this->dead = false;
		updateSnake(0, 0, true);
	}

	void grow() {
		Node* tail = head;
		while (tail->link != nullptr){
			tail = tail->link;
		}

		tail->link = new Node(tailX, tailY);
		updateSnake(tailX, tailY, true);
	}

	void move() {
		//every part needs to update
		for (Node* lp = head; lp != nullptr; lp = lp->link) {
			updateSnake(lp->x, lp->y, false);
		}

		int px = head->x;
		int py = head->y;

		switch (head->direction) {
		case 'n': 
			head->y--; 
			break;
		case 's': 
			head->y++; 
			break;
		case 'e': 
			head->x++; 
			break;
		case 'w': 
			head->x--; 
			break;
		}

		//each segment moves into the previous segment part of the board
		//this so they can follow the head and their previous parts

		for (Node* curr = head->link; curr != nullptr; curr = curr->link) {
			int tx = curr->x;
			int ty = curr->y;
			curr->x = px;
			curr->y = py;
			px = tx;
			py = ty;
		}

		tailX = px;
		tailY = py;

		for (Node* lp = head; lp != nullptr; lp = lp->link) {
			updateSnake(lp->x, lp->y, true);
		}
	}

	void kill() {
		this->dead = true;
	}

	int lenght() {
		Node* current = this->head;
		int count = 0;

		while (current != nullptr) {
			count++;
			current = current->link;
		}

		return count;
	}

	bool checkCollition() {
		if (this->head->x < 0 || this->head->x >= GLOBALWIDTH) {
			return true;
		}
		else if (this->head->y < 0 || this->head->y >= GLOBALHEIGHT) {
			return true;
		}

		if (this->lenght() == 1) {
			return false;
		}

		Node* current = this->head;
		current = current->link;

		while (current != nullptr) {
			if (this->head->x == current->x && this->head->y == current->y) {
				return true;
			}
			current = current->link;
		}

		return false;
	}
};

struct Fruit {
	int x;
	int y;
	bool state; //true is alive

	Fruit() {
		this->spawn();
	}

	void spawn() {
		srand(time(0));
		this->x = rand() % GLOBALWIDTH;
		this->y = rand() % GLOBALHEIGHT;

		this->state = true;
	}

	void die() {
		this->x = -1;
		this->y = -1;
		this->state = false;
	}

	void acts() {

	}
};

struct Board {
	char boardMatrix[GLOBALWIDTH][GLOBALHEIGHT];
	Snake snake;
	Fruit fruit;

	Board() {
		fruit.spawn();

		// for some reason in the next fruit, fruit is reversed, idk

		for (int i = 0; i < GLOBALHEIGHT; i++) {
			for (int j = 0; j < GLOBALWIDTH; j++) {
				if (snakeMatrix[j][i]) {
					boardMatrix[j][i] = 'O';
				}
				else if (fruit.x == j && fruit.y == i) {
					boardMatrix[j][i] = '*';
				}
				else {
					boardMatrix[j][i] = '#';
				}
			}
		}
	}

	void update() {
		// update just updates the game matrix to the current  states
		for (int i = 0; i < GLOBALHEIGHT; i++) {
			for (int j = 0; j < GLOBALWIDTH; j++) {
				if (snakeMatrix[j][i]) {
					boardMatrix[j][i] = 'O';
				}
				else if (fruit.x == j && fruit.y == i) {
					boardMatrix[j][i] = '*';
				}
				else {
					boardMatrix[j][i] = ' ';
				}
			}
		}
	}

	void print() {
		for (int i = 0; i < GLOBALWIDTH+2; i++) cout << "#";
		cout << endl;
		for (int i = 0; i < GLOBALHEIGHT; i++) {
			cout << "#";
			for (int j = 0; j < GLOBALWIDTH; j++) {
				cout << boardMatrix[j][i];
			}
			cout << "#";
			cout << endl;
		}
		for (int i = 0; i < GLOBALWIDTH+2; i++) cout << "#";
		cout << endl;
	}

	void debugPrint() {
		for (int i = 0; i < GLOBALHEIGHT; i++) {
			for (int j = 0; j < GLOBALWIDTH; j++) {
				cout << snakeMatrix[j][i];
			}
			cout << endl;
		}
	}
};

struct Ui {
	int points;

	Ui() {
		this->points = 0;
	}

	void update() {
		this->points++;
	}

	void print() {
		cout << "Points: " << points << endl;
	}
};

struct Game {
	Board board;
	Ui ui;
	bool isGoing{ true };

	void takeInput() {
		if (_kbhit()) {
			switch (_getch()) {
			case 'w':
				this->board.snake.head->direction = 'n';
				break;
			case 'a':
				this->board.snake.head->direction = 'w';
				break;
			case 's':
				this->board.snake.head->direction = 's';
				break;
			case 'd':
				this->board.snake.head->direction = 'e';
				break;
			}
		}
	}

	void tick() {
		if (board.snake.dead) {
			this->isGoing = false; 
		}

		this->takeInput();
		board.snake.move();

		if (board.snake.checkCollition()) {
			board.snake.kill();
		}

		if (!board.fruit.state) board.fruit.spawn();

		if (board.snake.head->x == board.fruit.x && board.snake.head->y == board.fruit.y) {
			board.snake.grow();
			board.fruit.die();
			ui.update();
		}

		board.update();
		//board.debugPrint();
		board.print();
		ui.print();
		//cout << "snake (" << board.snake.head->x+1 << ", " << board.snake.head->y+1 << ")" << endl;
		//cout << "fruit (" << board.fruit.x+1 << ", " << board.fruit.y+1 << ")" << endl;
		cout << endl;
	}

	void print() {
		board.print();
	}
};

void game_logic() {
	Game game;
	while (game.isGoing) {
		cout << "\033[2J\033[1;1H";
		game.tick();
		this_thread::sleep_for(chrono::milliseconds(300));
	}
	cout << "\033[2J\033[1;1H";
	cout << "GAME OVER." << endl << endl;
}

int main() {
	thread gl(game_logic);

	if (gl.joinable()) {
		gl.join();
		cout << "Game logic thread has been closed." << endl;
	}

	return 0;
}