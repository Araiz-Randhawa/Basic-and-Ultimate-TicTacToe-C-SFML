#include "TicTacToe.h"
#include <stdexcept>

// ============================================================
//  Private Helpers
// ============================================================

// Allocate NxN board and fill with '.'
void TicTacToe::allocateBoard()
{
    board = new char*[N];
    for (int i = 0; i < N; i++)
    {
        board[i] = new char[N];
        for (int j = 0; j < N; j++)
            board[i][j] = '.';   // '.' = empty cell
    }
}

// Deep-copy src (size x size) into this->board
void TicTacToe::copyBoard(char** src, int size)
{
    for (int i = 0; i < size; i++)
        for (int j = 0; j < size; j++)
            board[i][j] = src[i][j];
}

// Free all dynamically allocated memory
void TicTacToe::deallocateBoard()
{
    if (board)
    {
        for (int i = 0; i < N; i++)
        {
            delete[] board[i];  // Free each row
            board[i] = nullptr;
        }
        delete[] board;         // Free row-pointer array
        board = nullptr;
    }
}

// ============================================================
//  Constructors / Destructor
// ============================================================

// Default constructor → 3x3 board
TicTacToe::TicTacToe()
    : N(3), currentPlayer('X'), movesCount(0), winner('\0'), board(nullptr)
{
    allocateBoard();
}

// Parametrized constructor → NxN board
TicTacToe::TicTacToe(int n)
    : N(n >= 3 ? n : 3),   // Enforce N >= 3
      currentPlayer('X'),
      movesCount(0),
      winner('\0'),
      board(nullptr)
{
    allocateBoard();
}

// Copy constructor (deep copy)
TicTacToe::TicTacToe(const TicTacToe& other)
    : N(other.N),
      currentPlayer(other.currentPlayer),
      movesCount(other.movesCount),
      winner(other.winner),
      board(nullptr)
{
    allocateBoard();
    copyBoard(other.board, N);
}

// Copy assignment operator (Rule of Three)
TicTacToe& TicTacToe::operator=(const TicTacToe& other)
{
    if (this != &other)
    {
        deallocateBoard();
        N             = other.N;
        currentPlayer = other.currentPlayer;
        movesCount    = other.movesCount;
        winner        = other.winner;
        allocateBoard();
        copyBoard(other.board, N);
    }
    return *this;
}

// Destructor → free all memory
TicTacToe::~TicTacToe()
{
    deallocateBoard();
}

// ============================================================
//  Getters / Setters
// ============================================================

char TicTacToe::getCell(int r, int c) const
{
    if (r < 0 || r >= N || c < 0 || c >= N)
        return '\0';
    return board[r][c];
}

void TicTacToe::setCell(int r, int c, char val)
{
    if (r >= 0 && r < N && c >= 0 && c < N)
        board[r][c] = val;
}

// ============================================================
//  Game Logic
// ============================================================

// Check if (row, col) is a valid move
bool TicTacToe::isMoveValid(int row, int col) const
{
    // Within bounds and cell must be empty
    return (row >= 0 && row < N &&
            col >= 0 && col < N &&
            board[row][col] == '.');
}

// Make a move; returns true if successful
bool TicTacToe::makeMove(int row, int col)
{
    if (!isMoveValid(row, col))
        return false;

    board[row][col] = currentPlayer;
    movesCount++;

    // Check result after this move
    winner = checkWinner();

    // Switch player only if game is still ongoing
    if (winner == '\0')
        currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';

    return true;
}

// Returns 'X', 'O', 'D' (draw), or '\0' (ongoing)
char TicTacToe::checkWinner()
{
    // ── Check all rows ──────────────────────────────────────
    for (int r = 0; r < N; r++)
    {
        bool rowWin = true;
        char first  = board[r][0];
        if (first == '.' || first == 'D') { rowWin = false; }
        else
        {
            for (int c = 1; c < N; c++)
                if (board[r][c] != first) { rowWin = false; break; }
        }
        if (rowWin) return first;
    }

    // ── Check all columns ───────────────────────────────────
    for (int c = 0; c < N; c++)
    {
        bool colWin = true;
        char first  = board[0][c];
        if (first == '.' || first == 'D') { colWin = false; }
        else
        {
            for (int r = 1; r < N; r++)
                if (board[r][c] != first) { colWin = false; break; }
        }
        if (colWin) return first;
    }

    // ── Check main diagonal (top-left → bottom-right) ───────
    {
        bool diagWin = true;
        char first   = board[0][0];
        if (first == '.' || first == 'D') { diagWin = false; }
        else
        {
            for (int i = 1; i < N; i++)
                if (board[i][i] != first) { diagWin = false; break; }
        }
        if (diagWin) return first;
    }

    // ── Check anti-diagonal (top-right → bottom-left) ───────
    {
        bool antiWin = true;
        char first   = board[0][N - 1];
        if (first == '.' || first == 'D') { antiWin = false; }
        else
        {
            for (int i = 1; i < N; i++)
                if (board[i][N - 1 - i] != first) { antiWin = false; break; }
        }
        if (antiWin) return first;
    }

    // ── Draw if board is full ────────────────────────────────
    if (isBoardFull()) return 'D';

    return '\0'; // Game still ongoing
}

// Returns true if no empty cells remain
bool TicTacToe::isBoardFull() const
{
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            if (board[r][c] == '.') return false;
    return true;
}

// Reset board to empty state
void TicTacToe::resetBoard()
{
    for (int r = 0; r < N; r++)
        for (int c = 0; c < N; c++)
            board[r][c] = '.';
    currentPlayer = 'X';
    movesCount    = 0;
    winner        = '\0';
}

// ============================================================
//  Stream Operators
// ============================================================

// Print board to any ostream (cout, file, etc.)
ostream& operator<<(ostream& out, const TicTacToe& g)
{
    out << "\n  ";
    for (int c = 0; c < g.N; c++)
        out << "  " << c;
    out << "\n";

    for (int r = 0; r < g.N; r++)
    {
        out << "  " << r << " ";
        for (int c = 0; c < g.N; c++)
        {
            out << " " << g.board[r][c];
            if (c < g.N - 1) out << " |";
        }
        out << "\n";
        if (r < g.N - 1)
        {
            out << "    ";
            for (int c = 0; c < g.N; c++)
            {
                out << "---";
                if (c < g.N - 1) out << "+";
            }
            out << "\n";
        }
    }
    out << "\n";
    return out;
}

// Read board state from any istream (cin, file, etc.)
istream& operator>>(istream& in, TicTacToe& g)
{
    in >> g.N >> g.currentPlayer >> g.movesCount >> g.winner;
    g.deallocateBoard();
    g.allocateBoard();
    for (int r = 0; r < g.N; r++)
        for (int c = 0; c < g.N; c++)
            in >> g.board[r][c];
    return in;
}

// ============================================================
//  File I/O
// ============================================================

void TicTacToe::serialize(ostream& out) const
{
    out << N             << "\n"
        << currentPlayer << "\n"
        << movesCount    << "\n"
        << winner        << "\n";

    for (int r = 0; r < N; r++)
    {
        for (int c = 0; c < N; c++)
            out << board[r][c] << " ";
        out << "\n";
    }
}

void TicTacToe::saveGame(const string& filename) const
{
    ofstream file(filename);
    if (!file.is_open())
    {
        cerr << "Error: Could not open file for saving.\n";
        return;
    }
    serialize(file);
    file.close();
    cout << "Game saved to " << filename << "\n";
}

bool TicTacToe::loadGame(const string& filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "No saved game found (" << filename << ").\n";
        return false;
    }
    file >> *this;   // Use stream extraction operator
    if (file.fail())
    {
        cerr << "Error reading file data (" << filename << ").\n";
        file.close();
        *this = TicTacToe(3);
        return false;
    }
    file.close();
    cout << "Game loaded from " << filename << "\n";
    return true;
}