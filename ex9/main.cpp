#include <iostream>
#include <limits>

using namespace std;

class TicTacToe {
public:
    TicTacToe() : current_player_(1), move_count_(0) {
        ResetBoard();
    }

    void Play() {
        while (true) {
            PrintBoard();
            int pos = GetValidMove();
            ApplyMove(pos);

            char mark = GetCurrentMark();
            if (HasWon(mark)) {
                PrintBoard();
                cout << "==>Player " << current_player_ << " win" << endl;
                break;
            }

            if (move_count_ == kBoardSize * kBoardSize) {
                PrintBoard();
                cout << "==>Game draw" << endl;
                break;
            }

            SwitchPlayer();
        }
    }

private:
    static constexpr int kBoardSize = 3;
    char board_[kBoardSize][kBoardSize];
    int current_player_;
    int move_count_;

    void ResetBoard() {
        char label = '1';
        for (int row = 0; row < kBoardSize; ++row) {
            for (int col = 0; col < kBoardSize; ++col) {
                board_[row][col] = label++;
            }
        }
        current_player_ = 1;
        move_count_ = 0;
    }

    char GetCurrentMark() const {
        return (current_player_ == 1) ? 'X' : 'O';
    }

    void SwitchPlayer() {
        current_player_ = (current_player_ == 1) ? 2 : 1;
    }

    void PrintBoard() const {
        cout << "\n-- Tic Tac Toe -- CSIE@CGU\n";
        cout << "Player 1 (X) - Player 2 (O)\n\n";

        for (int row = 0; row < kBoardSize; ++row) {
            cout << "  " << board_[row][0] << "  |  " << board_[row][1]
                 << "  |  " << board_[row][2] << "\n";
            if (row < kBoardSize - 1) {
                cout << "-----+-----+-----\n";
            }
        }
        cout << "\n";
    }

    bool IsCellAvailable(int pos) const {
        int idx = pos - 1;
        int row = idx / kBoardSize;
        int col = idx % kBoardSize;
        char cell = board_[row][col];
        return (cell != 'X' && cell != 'O');
    }

    int GetValidMove() const {
        int pos = 0;
        while (true) {
            cout << "Player " << current_player_ << ", 請輸入『1~9』的數字: ";
            if (!(cin >> pos)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "輸入錯誤，請重新輸入下一步\n";
                continue;
            }
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (pos < 1 || pos > 9 || !IsCellAvailable(pos)) {
                cout << "輸入錯誤，請重新輸入下一步\n";
                continue;
            }
            return pos;
        }
    }

    void ApplyMove(int pos) {
        int idx = pos - 1;
        int row = idx / kBoardSize;
        int col = idx % kBoardSize;
        board_[row][col] = GetCurrentMark();
        ++move_count_;
    }

    bool HasWon(char mark) const {
        for (int i = 0; i < kBoardSize; ++i) {
            if (board_[i][0] == mark && board_[i][1] == mark && board_[i][2] == mark) {
                return true;
            }
            if (board_[0][i] == mark && board_[1][i] == mark && board_[2][i] == mark) {
                return true;
            }
        }
        if (board_[0][0] == mark && board_[1][1] == mark && board_[2][2] == mark) {
            return true;
        }
        if (board_[0][2] == mark && board_[1][1] == mark && board_[2][0] == mark) {
            return true;
        }
        return false;
    }
};

int main() {
    TicTacToe game;
    game.Play();
    return 0;
}
