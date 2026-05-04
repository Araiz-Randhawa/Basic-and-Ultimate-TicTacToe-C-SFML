#ifndef ULTIMATETICTACTOE_H
#define ULTIMATETICTACTOE_H

#include "TicTacToe.h"

// ============================================================
//  UltimateTicTacToe Class Declaration
//  9 small 3x3 boards arranged in a 3x3 meta-grid
// ============================================================
class UltimateTicTacToe
{
private:
    TicTacToe*  smallBoards;    // Array of 9 small boards
    TicTacToe*  metaBoard;      // 3x3 board tracking small-board winners
    int         activeBoard;    // Index of board player must play in (-1 = any)
    char        currentPlayer;  // 'X' or 'O'
    char        winner;         // Overall winner

    // ── Helper: board index from (bigRow, bigCol) ────────────
    int  boardIndex(int bigRow, int bigCol) const;

    // ── Helper: update meta-board after small board concluded ─
    void updateMetaBoard(int boardIdx);

public:
    // ── Constructors / Destructor ───────────────────────────
    UltimateTicTacToe();
    UltimateTicTacToe(const UltimateTicTacToe& other);
    UltimateTicTacToe& operator=(const UltimateTicTacToe& other); // Copy assignment
    ~UltimateTicTacToe();

    // ── Getters ─────────────────────────────────────────────
    char          getCurrentPlayer() const { return currentPlayer; }
    char          getWinner()        const { return winner;        }
    int           getActiveBoard()   const { return activeBoard;   }
    const TicTacToe& getSmallBoard(int idx) const { return smallBoards[idx]; }
    const TicTacToe& getMetaBoard()  const { return *metaBoard;    }

    // ── Game Logic ──────────────────────────────────────────
    bool isMoveValid (int bigRow, int bigCol, int smallRow, int smallCol) const;
    bool makeMove    (int bigRow, int bigCol, int smallRow, int smallCol);
    char checkOverallWinner();
    void resetGame();

    // ── Stream Operators ────────────────────────────────────
    friend ostream& operator<<(ostream& out, const UltimateTicTacToe& g);
    friend istream& operator>>(istream& in,        UltimateTicTacToe& g);

    // ── File I/O ────────────────────────────────────────────
    void saveGame(const string& filename = "UltimateGame.txt") const;
    bool loadGame(const string& filename = "UltimateGame.txt");
};

#endif // ULTIMATETICTACTOE_H