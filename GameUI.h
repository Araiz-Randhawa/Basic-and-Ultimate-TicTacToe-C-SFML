#ifndef GAMEUI_H
#define GAMEUI_H

#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <SFML/System.hpp>
#include "TicTacToe.h"
#include "Ultimate_TicTacToe.h"
#include <string>
using namespace std;

// ============================================================
//  Screen / game-mode identifiers
// ============================================================
enum class Screen
{
    MAIN_MENU,
    BOARD_SIZE_SELECT,
    TIC_TAC_TOE,
    ULTIMATE_TTT
};

// ============================================================
//  GameUI - renders everything with SFML 3.x
// ============================================================
class GameUI
{
private:
    // ── Window ──────────────────────────────────────────────
    sf::RenderWindow window;    sf::View view;
    // ── Font ────────────────────────────────────────────────
    sf::Font font;

    // ── Current screen ──────────────────────────────────────
    Screen currentScreen;

    // ── Game objects ────────────────────────────────────────
    TicTacToe*        basicGame;
    UltimateTicTacToe ultimateGame;

    // ── Scores ──────────────────────────────────────────────
    int scoreX;
    int scoreO;

    // ── Status message ──────────────────────────────────────
    string statusMessage;

    // ── Color palette (neon dark theme) ─────────────────────
    sf::Color bgColor;
    sf::Color gridColor;
    sf::Color xColor;
    sf::Color oColor;
    sf::Color textColor;
    sf::Color highlightColor;
    sf::Color wonXColor;
    sf::Color wonOColor;
    sf::Color buttonColor;
    sf::Color buttonHoverColor;

    // ── Geometry for basic game ──────────────────────────────
    float basicBoardLeft;
    float basicBoardTop;
    float basicBoardSize;
    float basicCellSize;

    // ── Geometry for ultimate game ───────────────────────────
    float ultiLeft;
    float ultiTop;
    float ultiSmallBoardSize;
    float ultiSmallCellSize;
    float ultiPadding;

    // ── Font loading ────────────────────────────────────────
    bool loadFont();

    // ── Rendering helpers – basic game ───────────────────────
    void drawBasicBoard();
    void drawXSymbol(float cx, float cy, float size);
    void drawOSymbol(float cx, float cy, float size);

    // ── Rendering helpers – ultimate game ───────────────────
    void drawUltimateBoard();
    void drawSmallBoard(int boardIdx, float bx, float by, float bSize);
    void drawNextBoardPanel();
    void drawGameStatusPanel();

    // ── UI Widgets ──────────────────────────────────────────
    void drawMainMenu();
    void drawBoardSizeSelect();
    void drawScoreboard();
    void drawStatusBar(const string& msg);
    bool isButtonHovered(float x, float y, float w, float h);
    void drawButton(const string& label,
                    float x, float y, float w, float h,
                    sf::Color color);

    // ── Input handling ──────────────────────────────────────
    void handleBasicClick(int mouseX, int mouseY);
    void handleUltimateClick(int mouseX, int mouseY);

    // ── Game state transitions ───────────────────────────────
    void restartBasicGame();
    void startNewBasicGame();
    void startNewUltimateGame();

    // ── Utility ─────────────────────────────────────────────
    sf::Text makeText(const string& str, unsigned int size,
                      sf::Color color, float x, float y);
    void centerText(sf::Text& text,
                    float areaLeft, float areaTop,
                    float areaW,    float areaH);
    sf::Vector2f mapMouseToWorld(sf::Vector2i pixelPos);

public:
    GameUI();
    ~GameUI();
    void run();
};

#endif // GAMEUI_H