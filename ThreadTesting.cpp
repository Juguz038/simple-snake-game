#include <iostream>
#include <thread>
#include <chrono>
#include <cstdlib>
using namespace std;

// ok right now i need to work on the input movement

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

		Node* part = new Node(-1,-1);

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
			current = current->link;
		}

		return count;
	}

	bool checkCollition() {
		//idk why -3 change it later
		if (this->head->x < 0 || this->head->x >= GLOBALWIDTH-3) {
			return true;
		}
		else if (this->head->y < 0 || this->head->y >= GLOBALHEIGHT-3) {
			return true;
		}

		if (this->lenght() == 1) {
			return false;
		}

		Node* current = this->head;
		current = current->link;

		while (current != nullptr) {
			if (this->head->x == current->x || this->head->y == current->y) {
				return true;
			}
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
		for (int i = 0; i < GLOBALWIDTH; i++) {
			for (int j = 0; j < GLOBALHEIGHT; j++) {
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

	void print() {
		for (int i = 0; i < GLOBALHEIGHT; i++) {
			for (int j = 0; j < GLOBALWIDTH; j++) {
				cout << boardMatrix[j][i];
			}
			cout << endl;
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
	bool isGoing{ true };

	void tick() {
		if (board.snake.dead) this->isGoing = false;
		if (!board.fruit.state) board.fruit.spawn();
		if (board.snake.checkCollition()) board.snake.kill();
	
		if (board.snake.head->x == board.fruit.x && board.snake.head->y == board.fruit.y) {
			cout << "collision" << endl;
			board.snake.grow();
			board.fruit.die();
		}

		board.snake.move();
		board.update();
		board.print();
		cout << "snake (" << board.snake.head->x+1 << ", " << board.snake.head->y+1 << ")" << endl;
		cout << "fruit (" << board.fruit.x+1 << ", " << board.fruit.y+1 << ")" << endl;
		cout << endl;
	}

	void print() {
		board.print();
	}

};

void game_logic() {
	Game game;
	while (game.isGoing) {
		game.tick();
		this_thread::sleep_for(chrono::seconds(2));
	}
}

int main() {
	thread gl(game_logic);

	if (gl.joinable()) {
		gl.join();
		cout << "Game logic thread has been closed." << endl;
	}

	return 0;
}