#include "Ultimate_TicTacToe.h"

// ============================================================
//  Private Helpers
// ============================================================

int UltimateTicTacToe::boardIndex(int bigRow, int bigCol) const
{
    return bigRow * 3 + bigCol;  // 0..8
}

// After a small board is won/drawn, record result in metaBoard
void UltimateTicTacToe::updateMetaBoard(int boardIdx)
{
    char w = smallBoards[boardIdx].getWinner();
    if (w == 'X' || w == 'O' || w == 'D')
    {
        int r = boardIdx / 3;
        int c = boardIdx % 3;
        // Use 'D' for drawn boards so neither player claims it
        metaBoard->setCell(r, c, (w == 'D') ? 'D' : w);
        metaBoard->setMovesCount(metaBoard->getMovesCount() + 1);
    }
}

// ============================================================
//  Constructors / Destructor
// ============================================================

UltimateTicTacToe::UltimateTicTacToe()
    : currentPlayer('X'), activeBoard(-1), winner('\0')
{
    // Allocate 9 small boards (each 3x3)
    smallBoards = new TicTacToe[9];
    // Allocate single 3x3 meta-board
    metaBoard   = new TicTacToe(3);
}

// Deep copy constructor
UltimateTicTacToe::UltimateTicTacToe(const UltimateTicTacToe& other)
    : currentPlayer(other.currentPlayer),
      activeBoard  (other.activeBoard),
      winner       (other.winner)
{
    smallBoards = new TicTacToe[9];
    for (int i = 0; i < 9; i++)
        smallBoards[i] = other.smallBoards[i];  // Uses TicTacToe copy ctor

    metaBoard = new TicTacToe(*other.metaBoard);
}

// Copy assignment operator (Rule of Three)
UltimateTicTacToe& UltimateTicTacToe::operator=(const UltimateTicTacToe& other)
{
    if (this != &other)
    {
        currentPlayer = other.currentPlayer;
        activeBoard   = other.activeBoard;
        winner        = other.winner;
        for (int i = 0; i < 9; i++)
            smallBoards[i] = other.smallBoards[i];  // Uses TicTacToe operator=
        *metaBoard = *other.metaBoard;
    }
    return *this;
}

// Destructor → free all allocated memory
UltimateTicTacToe::~UltimateTicTacToe()
{
    delete[] smallBoards;   // Calls TicTacToe destructor for each
    smallBoards = nullptr;

    delete metaBoard;
    metaBoard = nullptr;
}

// ============================================================
//  Game Logic
// ============================================================

bool UltimateTicTacToe::isMoveValid(
    int bigRow, int bigCol, int smallRow, int smallCol) const
{
    // Must be within 3x3 meta grid
    if (bigRow < 0 || bigRow > 2 || bigCol < 0 || bigCol > 2) return false;

    int idx = boardIndex(bigRow, bigCol);

    // If a specific board is required, enforce it
    if (activeBoard != -1 && idx != activeBoard) return false;

    // Target small board must not be already finished
    if (smallBoards[idx].getWinner() != '\0') return false;

    // Cell in small board must be empty
    return smallBoards[idx].isMoveValid(smallRow, smallCol);
}

bool UltimateTicTacToe::makeMove(
    int bigRow, int bigCol, int smallRow, int smallCol)
{
    if (!isMoveValid(bigRow, bigCol, smallRow, smallCol))
        return false;

    int idx = boardIndex(bigRow, bigCol);

    // Sync the small board's current player with the overall game's player
    smallBoards[idx].setCurrentPlayer(currentPlayer);

    // Place piece on the small board
    smallBoards[idx].makeMove(smallRow, smallCol);

    // Sync current player (small board switches internally, we track here)
    // Check if small board is now finished
    updateMetaBoard(idx);

    // Determine next active board
    int nextBoard = boardIndex(smallRow, smallCol);

    // If target board is finished, player may choose any unfinished board
    if (smallBoards[nextBoard].getWinner() != '\0')
        activeBoard = -1;
    else
        activeBoard = nextBoard;

    // Switch overall current player
    currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';

    // Check overall winner
    winner = checkOverallWinner();

    return true;
}

char UltimateTicTacToe::checkOverallWinner()
{
    return metaBoard->checkWinner();
}

void UltimateTicTacToe::resetGame()
{
    for (int i = 0; i < 9; i++)
        smallBoards[i] = TicTacToe(3);
    *metaBoard = TicTacToe(3);
    currentPlayer = 'X';
    activeBoard   = -1;
    winner        = '\0';
}

// ============================================================
//  Stream Operators
// ============================================================

ostream& operator<<(ostream& out, const UltimateTicTacToe& g)
{
    out << "\n===== ULTIMATE TIC TAC TOE =====\n";
    out << "Current Player : " << g.currentPlayer << "\n";
    out << "Active Board   : ";
    if (g.activeBoard == -1)
        out << "Any\n";
    else
        out << "Board " << g.activeBoard << " (row "
            << g.activeBoard / 3 << ", col "
            << g.activeBoard % 3 << ")\n";

    // Print 3 rows of small boards side by side
    for (int bigRow = 0; bigRow < 3; bigRow++)
    {
        // Print 3 rows of each small board in this big-row simultaneously
        for (int smallRow = 0; smallRow < 3; smallRow++)
        {
            for (int bigCol = 0; bigCol < 3; bigCol++)
            {
                int idx = bigRow * 3 + bigCol;
                // Print one row of small board
                for (int smallCol = 0; smallCol < 3; smallCol++)
                {
                    char cell = g.smallBoards[idx].getCell(smallRow, smallCol);
                    out << " " << cell;
                    if (smallCol < 2) out << "|";
                }
                if (bigCol < 2) out << "  ||  ";   // Separator between boards
            }
            out << "\n";

            // Horizontal divider inside small board
            if (smallRow < 2)
            {
                for (int bigCol = 0; bigCol < 3; bigCol++)
                {
                    out << "---+---+---";
                    if (bigCol < 2) out << "  ||  ";
                }
                out << "\n";
            }
        }

        // Thick separator between rows of big boards
        if (bigRow < 2)
        {
            out << "============================================\n";
        }
    }

    // Print meta-board status
    out << "\n--- Meta Board (Overall Status) ---\n";
    out << *g.metaBoard;

    return out;
}

istream& operator>>(istream& in, UltimateTicTacToe& g)
{
    in >> g.currentPlayer >> g.activeBoard >> g.winner;
    for (int i = 0; i < 9; i++)
        in >> g.smallBoards[i];
    in >> *g.metaBoard;
    return in;
}

// ============================================================
//  File I/O
// ============================================================

void UltimateTicTacToe::saveGame(const string& filename) const
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cerr << "Error: Could not open file for saving.\n";
        return;
    }
    file << currentPlayer << "\n"
         << activeBoard   << "\n"
         << winner        << "\n";

    for (int i = 0; i < 9; i++)
        smallBoards[i].serialize(file);

    metaBoard->serialize(file);
    file.close();
    cout << "Ultimate game saved to " << filename << "\n";
}

bool UltimateTicTacToe::loadGame(const string& filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "No saved ultimate game found (" << filename << ").\n";
        return false;
    }
    file >> *this;
    if (file.fail())
    {
        cerr << "Error reading file data (" << filename << ").\n";
        file.close();
        resetGame();
        return false;
    }
    file.close();
    cout << "Ultimate game loaded from " << filename << "\n";
    return true;
}