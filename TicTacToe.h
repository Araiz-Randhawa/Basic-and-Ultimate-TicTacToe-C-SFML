#ifndef TICTACTOE_H
#define TICTACTOE_H

#include <iostream>
#include <fstream>
#include <string>
using namespace std;

// ============================================================
//  TicTacToe Class Declaration
//  Supports N x N board (N >= 3)
// ============================================================
class TicTacToe
{
private:
    char**  board;          // Dynamic 2D board array
    int     N;              // Board size
    char    currentPlayer;  // 'X' or 'O'
    int     movesCount;     // Total moves made so far
    char    winner;         // 'X', 'O', 'D' (draw), or '\0' (ongoing)

    // ── Helper: allocate NxN board ──────────────────────────
    void allocateBoard();

    // ── Helper: deep-copy another board into this one ───────
    void copyBoard(char** src, int size);

    // ── Helper: free dynamic memory ─────────────────────────
    void deallocateBoard();

public:
    // ── Constructors / Destructor ───────────────────────────
    TicTacToe();                        // Default: 3x3
    TicTacToe(int n);                   // Parametrized: NxN
    TicTacToe(const TicTacToe& other);  // Copy constructor
    TicTacToe& operator=(const TicTacToe& other); // Copy assignment
    ~TicTacToe();                       // Destructor

    // ── Getters ─────────────────────────────────────────────
    int  getN()            const { return N;             }
    char getCurrentPlayer()const { return currentPlayer; }
    char getWinner()       const { return winner;        }
    int  getMovesCount()   const { return movesCount;    }
    char getCell(int r, int c) const;

    // ── Setters (used by Ultimate / file-loading) ───────────
    void setCell(int r, int c, char val);
    void setCurrentPlayer(char p) { currentPlayer = p; }
    void setMovesCount(int m)     { movesCount    = m; }
    void setWinner(char w)        { winner        = w; }

    // ── Game Logic ──────────────────────────────────────────
    bool isMoveValid(int row, int col) const;
    bool makeMove  (int row, int col);      // Returns true if move accepted
    char checkWinner();                     // Returns winner / 'D' / '\0'
    bool isBoardFull() const;
    void resetBoard();

    // ── Stream Operators ────────────────────────────────────
    friend ostream& operator<<(ostream& out, const TicTacToe& g);
    friend istream& operator>>(istream& in,        TicTacToe& g);

    // ── File I/O ────────────────────────────────────────────
    void serialize(ostream& out) const;
    void saveGame(const string& filename = "BasicGame.txt") const;
    bool loadGame(const string& filename = "BasicGame.txt");
};

#endif // TICTACTOE_H