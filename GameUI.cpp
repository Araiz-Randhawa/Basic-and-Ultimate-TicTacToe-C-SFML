#include "GameUI.h"
#include <algorithm>
#include <sstream>
#include <iostream>
#include <cmath>

using namespace std;

// ============================================================
//  Font Loading
// ============================================================
bool GameUI::loadFont() {
    if (font.openFromFile("fonts/arial.ttf")) return true;
    if (font.openFromFile("arial.ttf")) return true;
    if (font.openFromFile("C:/Windows/Fonts/arial.ttf")) return true;
    return false;
}

// ============================================================
//  Constructor
// ============================================================
GameUI::GameUI()
    : window(sf::VideoMode({1280u, 720u}), "Tic Tac Toe & Ultimate Tic Tac Toe"),
      currentScreen(Screen::MAIN_MENU), basicGame(nullptr), scoreX(0), scoreO(0),
      statusMessage("Player X's turn") 
{
    window.setFramerateLimit(60);
    window.setVerticalSyncEnabled(true);
    view = sf::View(sf::FloatRect(sf::Vector2f{0.f, 0.f}, sf::Vector2f{1280.f, 720.f}));
    window.setView(view);
    loadFont();

    bgColor          = sf::Color(8,   12,  25,  255);
    gridColor        = sf::Color(70,  90,  140, 255);
    xColor           = sf::Color(80,  180, 255, 255);
    oColor           = sf::Color(255, 80,  140, 255);
    textColor        = sf::Color(220, 220, 255, 255);
    highlightColor   = sf::Color(80,  180, 255, 80);
    wonXColor        = sf::Color(80,  180, 255, 200);
    wonOColor        = sf::Color(255, 80,  140, 200);
    buttonColor      = sf::Color(40,  50,  90,  255);
    buttonHoverColor = sf::Color(60,  80,  150, 255);

    basicBoardSize = 360.f; basicCellSize = 120.f;
    basicBoardLeft = 330.f; basicBoardTop = 140.f;
    ultiLeft = 450.f; ultiTop = 110.f;
    ultiSmallBoardSize = 148.f; ultiSmallCellSize = 49.f; ultiPadding = 6.f;

    basicGame = new TicTacToe(3);
}

GameUI::~GameUI() { delete basicGame; }

// ============================================================
//  Utility Functions
// ============================================================
sf::Text GameUI::makeText(const string& str, unsigned int size, sf::Color color, float x, float y) {
    sf::Text t(font, str, size);
    t.setFillColor(color);
    t.setPosition({x, y});
    return t;
}

void GameUI::centerText(sf::Text& text, float areaLeft, float areaTop, float areaW, float areaH) {
    sf::FloatRect bounds = text.getLocalBounds();
    float tx = areaLeft + (areaW - bounds.size.x) / 2.f - bounds.position.x;
    float ty = areaTop  + (areaH - bounds.size.y) / 2.f - bounds.position.y;
    text.setPosition({tx, ty});
}

sf::Vector2f GameUI::mapMouseToWorld(sf::Vector2i pixelPos) {
    return window.mapPixelToCoords(pixelPos, view);
}

bool GameUI::isButtonHovered(float x, float y, float w, float h) {
    sf::Vector2f mouse = mapMouseToWorld(sf::Mouse::getPosition(window));
    return (mouse.x >= x && mouse.x <= x + w && mouse.y >= y && mouse.y <= y + h);
}

void GameUI::drawButton(const string& label, float x, float y, float w, float h, sf::Color color) {
    bool hover = isButtonHovered(x, y, w, h);

    sf::RectangleShape shadow({w, h});
    shadow.setPosition({x + 3.f, y + 3.f});
    shadow.setFillColor(sf::Color(0, 0, 0, 90));
    window.draw(shadow);

    sf::RectangleShape btn({w, h});
    btn.setPosition({x, y});
    btn.setFillColor(hover ? sf::Color(
        min(255, color.r + 24),
        min(255, color.g + 24),
        min(255, color.b + 24),
        color.a) : color);
    btn.setOutlineColor(hover ? sf::Color(140, 170, 235, 220) : sf::Color(100, 120, 200, 200));
    btn.setOutlineThickness(2.f);
    window.draw(btn);

    sf::Text t = makeText(label, 16, textColor, 0, 0);
    centerText(t, x, y, w, h);
    window.draw(t);
}

void GameUI::drawXSymbol(float cx, float cy, float size) {
    float half = size * 0.3f; float diag = half * 2.82f;
    sf::RectangleShape l1({diag, 4.f});
    l1.setOrigin({diag/2.f, 2.f}); l1.setPosition({cx, cy}); l1.setRotation(sf::degrees(45)); l1.setFillColor(xColor);
    sf::RectangleShape l2({diag, 4.f});
    l2.setOrigin({diag/2.f, 2.f}); l2.setPosition({cx, cy}); l2.setRotation(sf::degrees(-45)); l2.setFillColor(xColor);
    window.draw(l1); window.draw(l2);
}

void GameUI::drawOSymbol(float cx, float cy, float size) {
    float r = size * 0.3f;
    sf::CircleShape c(r); c.setOrigin({r, r}); c.setPosition({cx, cy});
    c.setFillColor(sf::Color::Transparent); c.setOutlineColor(oColor); c.setOutlineThickness(4.f);
    window.draw(c);
}

// ============================================================
//  Screen Drawing
// ============================================================
void GameUI::drawMainMenu() {
    sf::RectangleShape backdrop({1280.f, 720.f});
    backdrop.setFillColor(sf::Color(12, 18, 35, 255));
    window.draw(backdrop);

    sf::CircleShape aura(500.f);
    aura.setOrigin({500.f, 500.f});
    aura.setPosition({640.f, 360.f});
    aura.setFillColor(sf::Color(40, 80, 180, 36));
    window.draw(aura);

    sf::Text title = makeText("TIC TAC TOE  &  ULTIMATE TIC TAC TOE", 36, textColor, 0, 25);
    centerText(title, 0, 0, 1280, 100);
    window.draw(title);

    sf::RectangleShape banner({700.f, 120.f});
    banner.setPosition({290.f, 110.f});
    banner.setFillColor(sf::Color(25, 35, 65, 190));
    banner.setOutlineColor(sf::Color(70, 110, 180, 180));
    banner.setOutlineThickness(1.5f);
    window.draw(banner);

    float btnW = 340.f; float bx = 640.f - 170.f;
    drawButton("NEW TIC TAC TOE", bx, 180, btnW, 55, buttonColor);
    drawButton("LOAD SAVED BASIC GAME", bx, 250, btnW, 55, buttonColor);
    drawButton("NEW ULTIMATE TIC TAC TOE", bx, 320, btnW, 55, buttonColor);
    drawButton("LOAD SAVED ULTIMATE GAME", bx, 390, btnW, 55, buttonColor);
    drawButton("QUIT GAME", bx, 470, btnW, 55, sf::Color(80, 30, 30, 255));
}

// ── Board size selection screen ──
void GameUI::drawBoardSizeSelect() {
    sf::RectangleShape panel({860.f, 440.f});
    panel.setPosition({210.f, 140.f});
    panel.setFillColor(sf::Color(20, 30, 55, 220));
    panel.setOutlineColor(sf::Color(80, 120, 180, 180));
    panel.setOutlineThickness(1.8f);
    window.draw(panel);

    // Title
    sf::Text title = makeText("SELECT BOARD SIZE", 34, textColor, 0, 25);
    centerText(title, 0, 0, 1280, 100);
    window.draw(title);

    // Subtitle
    sf::Text subtitle = makeText("Choose the size of your Tic Tac Toe board", 18,
                                  sf::Color(160, 160, 200, 255), 0, 80);
    centerText(subtitle, 0, 60, 1280, 60);
    window.draw(subtitle);

    // Size buttons (3x3 through 7x7)
    float btnW = 280.f;
    float bx = 640.f - btnW / 2.f;
    float startY = 180.f;
    float gap = 65.f;

    for (int n = 3; n <= 7; n++) {
        string label = to_string(n) + " x " + to_string(n) + " Board";
        drawButton(label, bx, startY + (n - 3) * gap, btnW, 50, buttonColor);
    }

    // Back button
    drawButton("BACK TO MENU", bx, startY + 5 * gap + 10, btnW, 50, sf::Color(80, 30, 30, 255));
}

void GameUI::drawBasicBoard() {
    sf::RectangleShape panel({basicBoardSize + 120.f, basicBoardSize + 160.f});
    panel.setPosition({basicBoardLeft - 20.f, basicBoardTop - 70.f});
    panel.setFillColor(sf::Color(18, 24, 42, 220));
    panel.setOutlineColor(sf::Color(80, 110, 170, 170));
    panel.setOutlineThickness(2.f);
    window.draw(panel);

    // ── Title ──
    sf::Text title = makeText("TIC TAC TOE", 30, textColor, 0, 0);
    centerText(title, basicBoardLeft, basicBoardTop - 70, basicBoardSize, 50);
    window.draw(title);

    // ── Board background ──
    sf::RectangleShape bg({basicBoardSize, basicBoardSize});
    bg.setPosition({basicBoardLeft, basicBoardTop});
    bg.setFillColor(sf::Color(18, 26, 52, 235));
    bg.setOutlineThickness(3.f);
    bg.setOutlineColor(gridColor);
    window.draw(bg);

    // ── Grid lines ──
    int N = basicGame->getN();
    float cellSize = basicBoardSize / N;
    for (int i = 1; i < N; i++) {
        sf::RectangleShape vLine({2.f, basicBoardSize});
        vLine.setPosition({basicBoardLeft + i * cellSize, basicBoardTop});
        vLine.setFillColor(gridColor);
        window.draw(vLine);

        sf::RectangleShape hLine({basicBoardSize, 2.f});
        hLine.setPosition({basicBoardLeft, basicBoardTop + i * cellSize});
        hLine.setFillColor(gridColor);
        window.draw(hLine);
    }

    // ── Pieces ──
    for (int r = 0; r < N; r++) {
        for (int c = 0; c < N; c++) {
            char cell = basicGame->getCell(r, c);
            float cx = basicBoardLeft + c * cellSize + cellSize / 2.f;
            float cy = basicBoardTop + r * cellSize + cellSize / 2.f;
            if (cell == 'X') drawXSymbol(cx, cy, cellSize);
            else if (cell == 'O') drawOSymbol(cx, cy, cellSize);
        }
    }

    // ── Scoreboard, status, buttons ──
    drawScoreboard();
    drawStatusBar(statusMessage);
    
    float btnY = basicBoardTop + basicBoardSize + 75.f;
    drawButton("RESTART", basicBoardLeft, btnY, 100, 40, buttonColor);
    drawButton("NEW GAME", basicBoardLeft + 110, btnY, 100, 40, buttonColor);
    drawButton("MENU", basicBoardLeft + 220, btnY, 100, 40, buttonColor);
    drawButton("SAVE", basicBoardLeft + 330, btnY, 100, 40, buttonColor);
}

// ── Ultimate mode info panels ──
void GameUI::drawNextBoardPanel() {
    float px = 30.f, py = 130.f, pw = 390.f, ph = 90.f;
    sf::RectangleShape panel({pw, ph});
    panel.setPosition({px, py});
    panel.setFillColor(sf::Color(25, 35, 65, 230));
    panel.setOutlineColor(gridColor);
    panel.setOutlineThickness(1.5f);
    window.draw(panel);

    string msg;
    int ab = ultimateGame.getActiveBoard();
    if (ultimateGame.getWinner() != '\0') {
        char w = ultimateGame.getWinner();
        msg = (w == 'D') ? "Game Over - It's a Draw!" : string("Game Over - Player ") + w + " Wins!";
    } else if (ab == -1) {
        msg = "Play in ANY open board";
    } else {
        msg = "Must play in Board " + to_string(ab)
            + " (row " + to_string(ab / 3)
            + ", col " + to_string(ab % 3) + ")";
    }

    sf::Text label = makeText("NEXT MOVE", 16, xColor, px + 15, py + 10);
    window.draw(label);
    sf::Text info = makeText(msg, 15, textColor, px + 15, py + 42);
    window.draw(info);
}

void GameUI::drawGameStatusPanel() {
    float px = 30.f, py = 240.f, pw = 390.f, ph = 110.f;
    sf::RectangleShape panel({pw, ph});
    panel.setPosition({px, py});
    panel.setFillColor(sf::Color(25, 35, 65, 230));
    panel.setOutlineColor(gridColor);
    panel.setOutlineThickness(1.5f);
    window.draw(panel);

    // Current player
    string playerMsg = string("Current Player: ") + ultimateGame.getCurrentPlayer();
    sf::Color pColor = (ultimateGame.getCurrentPlayer() == 'X') ? xColor : oColor;
    sf::Text playerText = makeText(playerMsg, 18, pColor, px + 15, py + 12);
    window.draw(playerText);

    // Scores
    sf::Text xScoreText = makeText("Player X:  " + to_string(scoreX), 16, xColor, px + 15, py + 48);
    window.draw(xScoreText);
    sf::Text oScoreText = makeText("Player O:  " + to_string(scoreO), 16, oColor, px + 15, py + 75);
    window.draw(oScoreText);
}

void GameUI::drawUltimateBoard() {
    sf::RectangleShape backPanel({820.f, 500.f});
    backPanel.setPosition({ultiLeft - 20.f, ultiTop - 20.f});
    backPanel.setFillColor(sf::Color(18, 26, 45, 220));
    backPanel.setOutlineColor(sf::Color(70, 100, 165, 170));
    backPanel.setOutlineThickness(2.f);
    window.draw(backPanel);

    // ── Title ──
    sf::Text title = makeText("ULTIMATE TIC TAC TOE", 30, textColor, 0, 15);
    centerText(title, 0, 0, 1280, 80);
    window.draw(title);

    // ── Info panels on left ──
    drawNextBoardPanel();
    drawGameStatusPanel();

    // ── Draw the 9 small boards ──
    float step = ultiSmallBoardSize + ultiPadding;
    for (int i = 0; i < 9; i++) {
        float bx = ultiLeft + (i % 3) * step;
        float by = ultiTop + (i / 3) * step;
        drawSmallBoard(i, bx, by, ultiSmallBoardSize);
    }

    // ── Buttons on the right side of the board ──
    float btnX = ultiLeft + 3 * step + 20.f;
    float btnY = ultiTop + 40.f;
    drawButton("RESTART", btnX, btnY, 110, 40, buttonColor);
    drawButton("MENU", btnX, btnY + 55.f, 110, 40, buttonColor);
    drawButton("SAVE", btnX, btnY + 110.f, 110, 40, buttonColor);
}

void GameUI::drawSmallBoard(int idx, float bx, float by, float bSize) {
    const TicTacToe& sb = ultimateGame.getSmallBoard(idx);
    char boardWinner = sb.getWinner();

    // ── Determine if this board is active ──
    bool gameOngoing = (ultimateGame.getWinner() == '\0');
    bool isActive = gameOngoing &&
        ((ultimateGame.getActiveBoard() == -1 && boardWinner == '\0') ||
         (ultimateGame.getActiveBoard() == idx));

    // ── Background ──
    sf::RectangleShape bg({bSize, bSize});
    bg.setPosition({bx, by});
    bg.setFillColor(isActive ? sf::Color(30, 42, 80, 240) : sf::Color(20, 28, 55, 220));
    bg.setOutlineThickness(isActive ? 3.f : 2.f);
    bg.setOutlineColor(isActive ? sf::Color(80, 180, 255, 180) : gridColor);
    window.draw(bg);

    // ── Grid lines inside small board ──
    float cs = bSize / 3.f;
    for (int i = 1; i < 3; i++) {
        sf::RectangleShape vLine({1.5f, bSize});
        vLine.setPosition({bx + i * cs, by});
        vLine.setFillColor(gridColor);
        window.draw(vLine);

        sf::RectangleShape hLine({bSize, 1.5f});
        hLine.setPosition({bx, by + i * cs});
        hLine.setFillColor(gridColor);
        window.draw(hLine);
    }

    // ── Pieces ──
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            char cell = sb.getCell(r, c);
            if (cell == 'X') drawXSymbol(bx + c * cs + cs / 2, by + r * cs + cs / 2, cs);
            else if (cell == 'O') drawOSymbol(bx + c * cs + cs / 2, by + r * cs + cs / 2, cs);
        }
    }

    // ── Won / drawn overlay ──
    if (boardWinner == 'X' || boardWinner == 'O') {
        sf::RectangleShape overlay({bSize, bSize});
        overlay.setPosition({bx, by});
        overlay.setFillColor(boardWinner == 'X' ? wonXColor : wonOColor);
        window.draw(overlay);
        // Draw large winner symbol in center
        float centerX = bx + bSize / 2.f;
        float centerY = by + bSize / 2.f;
        if (boardWinner == 'X') drawXSymbol(centerX, centerY, bSize * 0.7f);
        else drawOSymbol(centerX, centerY, bSize * 0.7f);
    } else if (boardWinner == 'D') {
        sf::RectangleShape overlay({bSize, bSize});
        overlay.setPosition({bx, by});
        overlay.setFillColor(sf::Color(60, 60, 60, 150));
        window.draw(overlay);
        sf::Text dText = makeText("DRAW", 14, textColor, 0, 0);
        centerText(dText, bx, by, bSize, bSize);
        window.draw(dText);
    }
}

void GameUI::drawScoreboard() {
    float sx = basicBoardLeft + basicBoardSize + 60.f;
    float sy = basicBoardTop;

    // Panel background
    sf::RectangleShape panel({200.f, 120.f});
    panel.setPosition({sx - 15.f, sy - 10.f});
    panel.setFillColor(sf::Color(25, 35, 65, 230));
    panel.setOutlineColor(gridColor);
    panel.setOutlineThickness(1.5f);
    window.draw(panel);

    sf::Text title = makeText("SCOREBOARD", 20, textColor, sx, sy);
    window.draw(title);

    sf::Text xScore = makeText("Player X:  " + to_string(scoreX), 17, xColor, sx, sy + 40);
    window.draw(xScore);

    sf::Text oScore = makeText("Player O:  " + to_string(scoreO), 17, oColor, sx, sy + 70);
    window.draw(oScore);
}

void GameUI::drawStatusBar(const string& msg) {
    sf::Text t = makeText(msg, 18, textColor, 0, 0);
    centerText(t, basicBoardLeft, basicBoardTop + basicBoardSize + 15, basicBoardSize, 50);
    window.draw(t);
}

// ============================================================
//  Input Handlers
// ============================================================
void GameUI::handleBasicClick(int mx, int my) {
    // ── Check button clicks ──
    float btnY = basicBoardTop + basicBoardSize + 75.f;
    if (my >= btnY && my <= btnY + 40) {
        if (mx >= basicBoardLeft && mx <= basicBoardLeft + 100) restartBasicGame();
        if (mx >= basicBoardLeft + 110 && mx <= basicBoardLeft + 210) startNewBasicGame();
        if (mx >= basicBoardLeft + 220 && mx <= basicBoardLeft + 320) currentScreen = Screen::MAIN_MENU;
        if (mx >= basicBoardLeft + 330 && mx <= basicBoardLeft + 430) basicGame->saveGame();
        return;
    }

    // ── Prevent moves after game is over ──
    if (basicGame->getWinner() != '\0') return;

    // ── Board click ──
    if (mx < basicBoardLeft || mx > basicBoardLeft + basicBoardSize ||
        my < basicBoardTop  || my > basicBoardTop  + basicBoardSize) return;

    int N = basicGame->getN();
    float cs = basicBoardSize / N;
    int c = (mx - (int)basicBoardLeft) / (int)cs;
    int r = (my - (int)basicBoardTop)  / (int)cs;

    if (basicGame->makeMove(r, c)) {
        char w = basicGame->getWinner();
        if (w == 'X') {
            statusMessage = "Player X Wins!";
            scoreX++;
        } else if (w == 'O') {
            statusMessage = "Player O Wins!";
            scoreO++;
        } else if (w == 'D') {
            statusMessage = "It's a Draw!";
        } else {
            statusMessage = string("Player ") + basicGame->getCurrentPlayer() + "'s turn";
        }
    }
}

void GameUI::handleUltimateClick(int mx, int my) {
    // ── Check button clicks ──
    float step = ultiSmallBoardSize + ultiPadding;
    float btnX = ultiLeft + 3 * step + 20.f;
    float btnY = ultiTop + 40.f;

    if (mx >= btnX && mx <= btnX + 110) {
        if (my >= btnY && my <= btnY + 40) { ultimateGame.resetGame(); return; }
        if (my >= btnY + 55.f && my <= btnY + 95.f) { currentScreen = Screen::MAIN_MENU; return; }
        if (my >= btnY + 110.f && my <= btnY + 150.f) { ultimateGame.saveGame(); return; }
        return;
    }

    // ── Prevent moves after game is over ──
    if (ultimateGame.getWinner() != '\0') return;

    // ── Board click ──
    for (int br = 0; br < 3; br++) {
        for (int bc = 0; bc < 3; bc++) {
            float bx = ultiLeft + bc * step;
            float by = ultiTop  + br * step;
            if (mx >= bx && mx <= bx + ultiSmallBoardSize &&
                my >= by && my <= by + ultiSmallBoardSize) {
                int sc = (mx - (int)bx) / (int)(ultiSmallBoardSize / 3);
                int sr = (my - (int)by) / (int)(ultiSmallBoardSize / 3);
                if (ultimateGame.makeMove(br, bc, sr, sc)) {
                    char w = ultimateGame.getWinner();
                    if (w == 'X') scoreX++;
                    else if (w == 'O') scoreO++;
                }
                return;
            }
        }
    }
}

void GameUI::restartBasicGame() {
    basicGame->resetBoard();
    statusMessage = "Player X's turn";
}

void GameUI::startNewBasicGame() {
    int currentN = basicGame->getN();
    delete basicGame;
    basicGame = new TicTacToe(currentN);
    scoreX = 0;
    scoreO = 0;
    statusMessage = "Player X's turn";
}

void GameUI::startNewUltimateGame() {
    ultimateGame.resetGame();
    scoreX = 0;
    scoreO = 0;
}

// ============================================================
//  MAIN LOOP
// ============================================================
void GameUI::run() {
    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();
            if (auto* resized = event->getIf<sf::Event::Resized>()) {
                view = sf::View(sf::FloatRect(sf::Vector2f{0.f, 0.f}, sf::Vector2f{1280.f, 720.f}));
                window.setView(view);
            }
            if (auto* mb = event->getIf<sf::Event::MouseButtonPressed>()) {
                if (mb->button == sf::Mouse::Button::Left) {
                    sf::Vector2f worldMouse = mapMouseToWorld({mb->position.x, mb->position.y});
                    float cx = worldMouse.x;
                    float cy = worldMouse.y;
                    if (currentScreen == Screen::MAIN_MENU) {
                        float bx = 640.f - 170.f;
                        if (cx >= bx && cx <= bx + 340) {
                            // Go to size selection instead of directly to game
                            if (cy >= 180 && cy <= 235) currentScreen = Screen::BOARD_SIZE_SELECT;
                            else if (cy >= 250 && cy <= 305) { if(basicGame->loadGame()) currentScreen = Screen::TIC_TAC_TOE; }
                            else if (cy >= 320 && cy <= 375) { startNewUltimateGame(); currentScreen = Screen::ULTIMATE_TTT; }
                            else if (cy >= 390 && cy <= 445) { if(ultimateGame.loadGame()) currentScreen = Screen::ULTIMATE_TTT; }
                            else if (cy >= 470 && cy <= 525) window.close();
                        }
                    }
                    // ── Board size selection clicks ──
                    else if (currentScreen == Screen::BOARD_SIZE_SELECT) {
                        float btnW = 280.f;
                        float bx = 640.f - btnW / 2.f;
                        float startY = 180.f;
                        float gap = 65.f;

                        if (cx >= bx && cx <= bx + btnW) {
                            // Check each size button (3 through 7)
                            for (int n = 3; n <= 7; n++) {
                                float by = startY + (n - 3) * gap;
                                if (cy >= by && cy <= by + 50) {
                                    delete basicGame;
                                    basicGame = new TicTacToe(n);
                                    scoreX = 0;
                                    scoreO = 0;
                                    statusMessage = "Player X's turn";
                                    currentScreen = Screen::TIC_TAC_TOE;
                                    break;
                                }
                            }
                            // Back button
                            float backY = startY + 5 * gap + 10;
                            if (cy >= backY && cy <= backY + 50) {
                                currentScreen = Screen::MAIN_MENU;
                            }
                        }
                    } 
                    else if (currentScreen == Screen::TIC_TAC_TOE) handleBasicClick((int)cx, (int)cy);
                    else if (currentScreen == Screen::ULTIMATE_TTT) handleUltimateClick((int)cx, (int)cy);
                }
            }
            if (auto* kp = event->getIf<sf::Event::KeyPressed>()) {
                if (kp->code == sf::Keyboard::Key::Escape) currentScreen = Screen::MAIN_MENU;
            }
        }

        window.clear(bgColor);
        if (currentScreen == Screen::MAIN_MENU) drawMainMenu();
        else if (currentScreen == Screen::BOARD_SIZE_SELECT) drawBoardSizeSelect();
        else if (currentScreen == Screen::TIC_TAC_TOE) drawBasicBoard();
        else if (currentScreen == Screen::ULTIMATE_TTT) drawUltimateBoard();
        window.display();
    }
}