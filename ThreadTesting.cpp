#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
using namespace std;

const int GLOBALHEIGHT = 10;
const int GLOBALWIDTH = 10;
bool snakeMatrix[GLOBALWIDTH][GLOBALHEIGHT];
// auto initialized at flase because for some reason
// everything global works like it should

void updateSnake(int x, int y, bool state) {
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
	}
};

struct Snake {
	Node* head;
	string touch;
	bool dead;

	Snake() {
		this->head = new Node(0, 0);
		this->head->direction = 'e';
		this->dead = false;
		updateSnake(0, 0, true);
	}

	void grow() {
		Node* current = this->head;

		while (current->link != nullptr) {
			current = current->link;
		}

		Node* part;

		switch (current->direction) {
		case 'n':
			part = new Node(current->x, current->y - 1);
			break;
		case's':
			part = new Node(current->x, current->y + 1);
			break;
		case'e':
			part = new Node(current->x - 1, current->y);
			break;
		case'w':
			part = new Node(current->x + 1, current->y);
			break;
		}

		updateSnake(part->x, part->y, true);
		current->link = part;
	}

	void move() {
		Node* current = this->head;
		updateSnake(current->x, current->y, false);

		while (current != nullptr) {
			switch (current->direction) {
			case 'n':
				current->y++;
				break;
			case's':
				current->y--;
				break;
			case'e':
				current->x++;
				break;
			case'w':
				current->x--;
				break;
			}

			updateSnake(current->x, current->y, true);
			current = current->link;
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
		}

		return count;
	}
};

struct Fruit {
	int x;
	int y;
	bool state;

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

		for (int i = 0; i < GLOBALWIDTH; i++) {
			for (int j = 0; j < GLOBALHEIGHT; j++) {
				if (snakeMatrix[i][j]) {
					boardMatrix[i][j] = 'O';
				}
				else if (fruit.x == i && fruit.y == j) {
					boardMatrix[i][j] = '*';
				}
				else {
					boardMatrix[i][j] = '#';
				}
			}
		}
	}

	void update() {
		// update just updates the game matrix to the current  states
		for (int i = 0; i < GLOBALWIDTH; i++) {
			for (int j = 0; j < GLOBALHEIGHT; j++) {
				if (snakeMatrix[i][j]) {
					boardMatrix[i][j] = 'O';
				}
				else if (fruit.x == i && fruit.y == j) {
					boardMatrix[i][j] = '*';
				}
				else {
					boardMatrix[i][j] = '#';
				}
			}
		}
	}
};

struct Ui {
	int points;

	void update() {

	}
};

struct Game {
	Board board;
	Ui ui;

	void tick() {

	}

	void print() {

	}

	void act() {

	}
};

void game_logic() {

}

int main() {
	Board boardTest;

	thread gl(game_logic);

	if (gl.joinable()) {
		gl.join();
		cout << "Game logic thread has been closed." << endl;
	}

	return 0;
}