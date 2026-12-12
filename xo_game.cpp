/*
 * Team Members:
 *   - Abdelrahman Elsayed Abdelsalam Abdelsalam (@abdelrahman26695)
 *   - Hazem Ali Atef (@hazemali1107)
 *   - Khaled Magdy Mohamed (@KhaledMagdy-1)
 *   - Karim Mahmoud Elawady Hamed (@karimelawadi)
 *   - Shorouk Ahmed Anis (@shorouk808)
 *   - Raghad Yousry Saad Ahmed (@Raghadyousry137)
 */

#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;


// ===== Block 1: Board =====
class Board {
private:
    char cells[9];

public:
    Board() {
        reset();
    }

    void reset() {
        for (int i = 0; i < 9; i++) cells[i] = ' ';
    }

    bool isEmpty(int pos) {
        return pos >= 1 && pos <= 9 && cells[pos - 1] == ' ';
    }

    bool place(int pos, char mark) {
        if (!isEmpty(pos)) return false;
        cells[pos - 1] = mark;
        return true;
    }

    bool checkWin(char m) {
        int lines[8][3] = { {0,1,2}, {3,4,5}, {6,7,8},
                            {0,3,6}, {1,4,7}, {2,5,8},
                            {0,4,8}, {2,4,6} };
        for (int i = 0; i < 8; i++) {
            if (cells[lines[i][0]] == m &&
                cells[lines[i][1]] == m &&
                cells[lines[i][2]] == m)
                return true;
        }
        return false;
    }

    bool isFull() {
        for (int i = 0; i < 9; i++)
            if (cells[i] == ' ') return false;
        return true;
    }

    void display() {
        cout << "\n";
        for (int i = 0; i < 9; i++) {
            if (cells[i] == ' ') cout << " " << i + 1 << " ";
            else                 cout << " " << cells[i] << " ";

            if (i % 3 != 2) cout << "|";
            else if (i != 8) cout << "\n---+---+---\n";
        }
        cout << "\n\n";
    }
};


// ===== Block 2: Helper Functions =====
int readInt(int low, int high) {
    int n;
    while (true) {
        cin >> n;
        if (cin.eof()) exit(0);
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            n = low - 1;
        }
        if (n >= low && n <= high) return n;
        cout << "Invalid, try again (" << low << "-" << high << "): ";
    }
}

int findWinningMove(Board board, char mark) {
    for (int pos = 1; pos <= 9; pos++) {
        if (board.isEmpty(pos)) {
            Board temp = board;
            temp.place(pos, mark);
            if (temp.checkWin(mark)) return pos;
        }
    }
    return 0;
}

int randomEmptyCell(Board board) {
    int empty[9];
    int count = 0;
    for (int pos = 1; pos <= 9; pos++) {
        if (board.isEmpty(pos)) {
            empty[count] = pos;
            count++;
        }
    }
    if (count == 0) return 0;
    return empty[rand() % count];
}

// ===== Block 3: Players =====
class Player {
protected:
    char mark;
    string name;

public:
    void setup(char m, string n) {
        mark = m;
        name = n;
    }
    char getMark() { return mark; }
    string getName() { return name; }

    virtual int chooseMove(Board board) = 0;
};

class HumanPlayer : public Player {
public:
    int chooseMove(Board board) {
        cout << name << " (" << mark << ") choose 1-9: ";
        int pos = readInt(1, 9);
        while (!board.isEmpty(pos)) {
            cout << "This cell is taken, choose again: ";
            pos = readInt(1, 9);
        }
        return pos;
    }
};


// ===== Block 4: Strategies =====
class Strategy {
public:
    virtual int pickMove(Board board, char mark) = 0;
};

class RandomStrategy : public Strategy {       // Easy
public:
    int pickMove(Board board, char mark) {
        return randomEmptyCell(board);
    }
};

class MediumStrategy : public Strategy {       // Medium
public:
    int pickMove(Board board, char mark) {
        char opp = (mark == 'X') ? 'O' : 'X';

        int pos = findWinningMove(board, mark);
        if (pos == 0) pos = findWinningMove(board, opp);
        if (pos == 0) pos = randomEmptyCell(board);
        return pos;
    }
};

class MinimaxStrategy : public Strategy {      // Hard
private:

    int score(Board board, char mark, char opp) {
        if (board.checkWin(opp)) return -1;
        if (board.isFull()) return 0;

        int best = -2;
        for (int pos = 1; pos <= 9; pos++) {
            if (board.isEmpty(pos)) {
                Board temp = board;
                temp.place(pos, mark);
                int s = -score(temp, opp, mark);
                if (s > best) best = s;
            }
        }
        return best;
    }

public:
    int pickMove(Board board, char mark) {
        char opp = (mark == 'X') ? 'O' : 'X';

        int win = findWinningMove(board, mark);
        if (win != 0) return win;

        int bestPos = 0;
        int best = -2;
        for (int pos = 1; pos <= 9; pos++) {
            if (board.isEmpty(pos)) {
                Board temp = board;
                temp.place(pos, mark);
                int s = -score(temp, opp, mark);
                if (s > best) {
                    best = s;
                    bestPos = pos;
                }
            }
        }
        return bestPos;
    }
};


// ===== Block 5: ComputerPlayer =====
class ComputerPlayer : public Player {
private:
    Strategy* strategy;

public:
    void setStrategy(Strategy* s) { strategy = s; }

    int chooseMove(Board board) {
        int pos = strategy->pickMove(board, mark);
        cout << name << " chose " << pos << "\n";
        return pos;
    }
};


// ===== Block 6: Game =====
class Game {
private:
    Board board;
    HumanPlayer human1, human2;
    ComputerPlayer computer;
    RandomStrategy easy;
    MediumStrategy medium;
    MinimaxStrategy hard;

    Player* second;
    Player* first;
    int wins1, wins2, draws;

    void resetScore() {
        wins1 = 0;
        wins2 = 0;
        draws = 0;
    }

    void setup() {
        cout << "\n1) Player vs Player\n2) Player vs Computer\nChoose: ";
        int mode = readInt(1, 2);

        cout << "\nPlayer 1 mark:\n1) X\n2) O\nChoose: ";
        char mark1 = 'X', mark2 = 'O';
        if (readInt(1, 2) == 2) {
            mark1 = 'O';
            mark2 = 'X';
        }
        human1.setup(mark1, "Player 1");

        if (mode == 1) {
            human2.setup(mark2, "Player 2");
            second = &human2;
        } else {
            cout << "\nDifficulty:\n1) Easy\n2) Medium\n3) Hard\nChoose: ";
            int level = readInt(1, 3);
            if (level == 1) computer.setStrategy(&easy);
            if (level == 2) computer.setStrategy(&medium);
            if (level == 3) computer.setStrategy(&hard);
            computer.setup(mark2, "Computer");
            second = &computer;
        }

        cout << "\nWho starts?\n1) " << human1.getName()
             << "\n2) " << second->getName() << "\nChoose: ";
        if (readInt(1, 2) == 1) first = &human1;
        else                    first = second;

        resetScore();
    }

    void playRound() {
        board.reset();
        Player* current = first;

        while (true) {
            board.display();
            int pos = current->chooseMove(board);
            board.place(pos, current->getMark());

            if (board.checkWin(current->getMark())) {
                board.display();
                cout << current->getName() << " WINS!\n";
                if (current == &human1) wins1++;
                else                    wins2++;
                return;
            }
            if (board.isFull()) {
                board.display();
                cout << "Draw!\n";
                draws++;
                return;
            }


            if (current == &human1) current = second;
            else                    current = &human1;
        }
    }

public:
    void run() {
        setup();
        while (true) {
            playRound();
            cout << "Score -> " << human1.getName() << ": " << wins1
                 << " | " << second->getName() << ": " << wins2
                 << " | Draws: " << draws << "\n";

            cout << "\n1) New round\n2) Reset score\n3) Change settings\n0) Exit\nChoose: ";
            int choice = readInt(0, 3);
            if (choice == 0) break;
            if (choice == 2) resetScore();
            if (choice == 3) setup();
        }
        cout << "Bye!\n";
    }
};


// ===== main =====
int main() {
    srand(time(0));
    Game game;
    game.run();
    return 0;
}