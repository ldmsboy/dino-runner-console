#include <iostream>
#include <vector>
#include <string>
#include <chrono>
#include <thread>
#include <conio.h>
#include <windows.h>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;
using namespace std::chrono;

const int SCREEN_WIDTH = 84;
const int SCREEN_HEIGHT = 24;
const int GROUND_Y = 18;

enum ConsoleColor {
    COLOR_BLACK = 0,
    COLOR_DARK_BLUE = 1,
    COLOR_DARK_GREEN = 2,
    COLOR_DARK_CYAN = 3,
    COLOR_DARK_RED = 4,
    COLOR_DARK_MAGENTA = 5,
    COLOR_DARK_YELLOW = 6,
    COLOR_GRAY = 7,
    COLOR_DARK_GRAY = 8,
    COLOR_BLUE = 9,
    COLOR_GREEN = 10,
    COLOR_CYAN = 11,
    COLOR_RED = 12,
    COLOR_MAGENTA = 13,
    COLOR_YELLOW = 14,
    COLOR_WHITE = 15
};

int getDisplayRefreshRate() {
    DEVMODEA dm;
    ZeroMemory(&dm, sizeof(dm));
    dm.dmSize = sizeof(dm);
    if (EnumDisplaySettingsA(NULL, ENUM_CURRENT_SETTINGS, &dm)) {
        if (dm.dmDisplayFrequency >= 30 && dm.dmDisplayFrequency <= 360) {
            return (int)dm.dmDisplayFrequency;
        }
    }
    HDC hdc = GetDC(NULL);
    if (hdc) {
        int hz = GetDeviceCaps(hdc, VREFRESH);
        ReleaseDC(NULL, hdc);
        if (hz >= 30 && hz <= 360) return hz;
    }
    return 60;
}

void playBeepAsync(int freq, int durationMs, bool enabled) {
    if (!enabled) return;
    thread([=]() {
        Beep(freq, durationMs);
    }).detach();
}

struct Sprite {
    vector<string> lines;
    int width() const {
        int maxW = 0;
        for (const auto& l : lines) {
            if ((int)l.length() > maxW) maxW = (int)l.length();
        }
        return maxW;
    }
    int height() const {
        return (int)lines.size();
    }
};

Sprite classicDinoRun1 = { { "    ___ ", "   / _ )", " _/ /_  ", "/_// \\  " } };
Sprite classicDinoRun2 = { { "    ___ ", "   / _ )", " _/ /_  ", "/_/_\\ \\ " } };
Sprite classicDinoDuck1 = { { "        ", "   ____ ", " _/ _)__", "/_|___/_" } };
Sprite classicDinoDuck2 = { { "        ", "   ____ ", " _/ _)__", "/_|___\\ " } };
Sprite classicDinoDead = { { "    ___ ", "   / x )", " _/ /_  ", "/_// \\  " } };

Sprite classicCactusSmall  = { { " | ", "|||", " | " } };
Sprite classicCactusDouble = { { " | | ", "|||||", " | | " } };
Sprite classicCactusBig    = { { "  |  ", " _|_ ", "| | |", "  |  " } };
Sprite classicPtero1       = { { " _/O>", "<_ / " } };
Sprite classicPtero2       = { { " <_O\\", "  \\_>" } };

Sprite bartRun1 = { { " |\\/|\\/| ", " | (o)(o)", " (C  _>  ", "  /   \\  " } };
Sprite bartRun2 = { { " |\\/|\\/| ", " | (o)(o)", " (C  _>  ", "   / /   " } };
Sprite bartDuck1 = { { "         ", " |\\/|\\/| ", " (C(o)(o)", " (o)==(o)" } };
Sprite bartDuck2 = { { "         ", " |\\/|\\/| ", " (C(o)(o)", " (o)==(o)" } };
Sprite bartDead = { { " |\\/|\\/| ", " | (x)(x)", " (C  __  ", "  --|--  " } };

Sprite simpsonDuffCan   = { { "[DUFF]", "|====|", "[____]" } };
Sprite simpsonDonut     = { { " (@) ", "(@ @)", " (@) " } };
Sprite simpsonSkinner   = { { " _||_ ", "(o_o) ", " |==| " } };
Sprite simpsonNuclear   = { { "<(RAD)>", " \\___/ " } };
Sprite simpsonNuclear2  = { { " <RAD> ", " /___\\ " } };

Sprite marioRun1 = { { "  _[#M#]_ ", "  [(o)(o)]", " (C  [=]  ", "  /HH HH\\ " } };
Sprite marioRun2 = { { "  _[#M#]_ ", "  [(o)(o)]", " (C  [=]  ", "   \\H H\\  " } };
Sprite marioDuck1 = { { "          ", "  _[#M#]_ ", " (C (o)[=]", "  ==HHH== " } };
Sprite marioDuck2 = { { "          ", "  _[#M#]_ ", " (C (o)[=]", "  ==HHH== " } };
Sprite marioDead = { { "  _[#M#]_ ", "  [(x)(x)]", " (C  [=]  ", "  --H-H-- " } };

Sprite marioGoomba     = { { " ___ ", "(o o)", "(===)" } };
Sprite marioKoopa      = { { " (..) ", " [###]", " /   \\" } };
Sprite marioPiranha    = { { "\\o_o/", " | | ", "[===]" } };
Sprite marioBullet1    = { { "<=[O_O]", " <==== " } };
Sprite marioBullet2    = { { "<=[o_o]", " <==== " } };

Sprite cyberDinoRun1 = { { " [=V-77=] ", " <[o_O]>  ", "  /|#|\\_  ", "  /   \\   " } };
Sprite cyberDinoRun2 = { { " [=V-77=] ", " <[o_O]>  ", "  /|#|\\_  ", "   / /    " } };
Sprite cyberDinoDuck1 = { { "          ", " [=V-77=] ", " <[o_O]>==", " //   \\\\  " } };
Sprite cyberDinoDuck2 = { { "          ", " [=V-77=] ", " <[o_O]>==", "  \\\\ //   " } };
Sprite cyberDinoDead = { { " [=V-77=] ", " <[x_X]>  ", "  /|#|\\_  ", "  --|--   " } };

Sprite cyberFirewall  = { { "|FIRE|", "|WALL|", "[####]" } };
Sprite cyberLaserNode = { { " /\\ ", "[WARN]", " \\/ " } };
Sprite cyberTurret    = { { "[GLITCH]", "  _||_  " } };
Sprite cyberDrone1    = { { "<[SCAN]>", "  /--\\  " } };
Sprite cyberDrone2    = { { " <SCAN> ", "  \\--/  " } };

Sprite matrixDinoRun1 = { { " {0101} ", " [root] ", "  /01\\_ ", " //  01 " } };
Sprite matrixDinoRun2 = { { " {1010} ", " [root] ", "  /01\\_ ", " 10  \\\\ " } };
Sprite matrixDinoDuck1 = { { "        ", " {1010} ", " [sudo]==", " 10   01 " } };
Sprite matrixDinoDuck2 = { { "        ", " {0101} ", " [sudo]==", " 01   10 " } };
Sprite matrixDinoDead = { { " {NULL} ", " [DEAD] ", "  /xx\\_ ", " --|--  " } };

Sprite matrixBug1     = { { "<BUG>", "/|||\\", " ||| " } };
Sprite matrixBug2     = { { "[ERR]", "/! !\\", "[404]" } };
Sprite matrixDaemon   = { { "[DAEMON]", "  ||||  " } };
Sprite matrixSentinel1= { { "<<001>>", " \\===/ " } };
Sprite matrixSentinel2= { { "<<110>>", " /===\\ " } };

struct GameTheme {
    string name;
    string subtitle;
    WORD playerColor;
    WORD obstacleColor;
    WORD groundColor;
    WORD uiAccentColor;
    WORD cloudColor;
    Sprite run1, run2, duck1, duck2, dead;
    Sprite obsSmall, obsDouble, obsBig, fly1, fly2;
    char groundChar;
};

vector<GameTheme> themes = {
    {
        "Classic Dino",
        "Google Chrome Runner",
        COLOR_GREEN, COLOR_RED, COLOR_YELLOW, COLOR_YELLOW, COLOR_DARK_GRAY,
        classicDinoRun1, classicDinoRun2, classicDinoDuck1, classicDinoDuck2, classicDinoDead,
        classicCactusSmall, classicCactusDouble, classicCactusBig, classicPtero1, classicPtero2,
        '='
    },
    {
        "The Simpsons",
        "Bart Simpson Runner",
        COLOR_YELLOW, COLOR_MAGENTA, COLOR_GREEN, COLOR_YELLOW, COLOR_GRAY,
        bartRun1, bartRun2, bartDuck1, bartDuck2, bartDead,
        simpsonDuffCan, simpsonDonut, simpsonSkinner, simpsonNuclear, simpsonNuclear2,
        '='
    },
    {
        "Super Mario 8-Bit",
        "Mushroom Kingdom Mario Dash",
        COLOR_RED, COLOR_YELLOW, COLOR_DARK_YELLOW, COLOR_RED, COLOR_WHITE,
        marioRun1, marioRun2, marioDuck1, marioDuck2, marioDead,
        marioGoomba, marioKoopa, marioPiranha, marioBullet1, marioBullet2,
        '='
    },
    {
        "Cyberpunk 2077",
        "Night City Netrunner V",
        COLOR_CYAN, COLOR_YELLOW, COLOR_DARK_CYAN, COLOR_CYAN, COLOR_DARK_GRAY,
        cyberDinoRun1, cyberDinoRun2, cyberDinoDuck1, cyberDinoDuck2, cyberDinoDead,
        cyberFirewall, cyberLaserNode, cyberTurret, cyberDrone1, cyberDrone2,
        '#'
    },
    {
        "Matrix Hacker",
        "Root Agent Cyber Terminal",
        COLOR_GREEN, COLOR_DARK_GREEN, COLOR_GREEN, COLOR_GREEN, COLOR_DARK_GREEN,
        matrixDinoRun1, matrixDinoRun2, matrixDinoDuck1, matrixDinoDuck2, matrixDinoDead,
        matrixBug1, matrixBug2, matrixDaemon, matrixSentinel1, matrixSentinel2,
        '%'
    }
};

enum ObstacleType {
    CACTUS_SMALL,
    CACTUS_DOUBLE,
    CACTUS_BIG,
    PTERODACTYL
};

struct Obstacle {
    float x;
    float y;
    ObstacleType type;
    float animTick;
};

struct Cloud {
    float x;
    int y;
    float speed;
};

enum GameState {
    STATE_MENU,
    STATE_PLAYING,
    STATE_THEME_SELECT,
    STATE_GAMEOVER
};

class DinoGame {
private:
    HANDLE hConsole;
    CHAR_INFO buffer[SCREEN_HEIGHT * SCREEN_WIDTH];
    SMALL_RECT writeRegion;
    COORD bufferSize;
    COORD bufferCoord;

    GameState state;
    int currentThemeIndex;

    float dinoY;
    float dinoVelocityY;
    bool isGrounded;
    bool isDucking;
    bool isJumpHeld;
    float jumpHoldTimer;
    float animTicks;
    
    vector<Obstacle> obstacles;
    vector<Cloud> clouds;
    vector<int> groundDetails;

    int score;
    float scoreAccumulator;
    int highScore;
    float currentSpeed;
    bool paused;
    bool soundEnabled;

    int monitorHz;
    int targetFps;
    vector<int> availableFps;
    int currentFpsIndex;
    float realFps;
    int frameCount;
    float fpsTimer;

    void loadHighScore() {
        ifstream file("highscore.txt");
        if (file.is_open()) {
            file >> highScore;
            file.close();
        } else {
            highScore = 0;
        }
    }

    void saveHighScore() {
        if (score > highScore) {
            highScore = score;
            ofstream file("highscore.txt");
            if (file.is_open()) {
                file << highScore;
                file.close();
            }
        }
    }

    void setupConsoleBuffer() {
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

        CONSOLE_CURSOR_INFO info;
        info.dwSize = 100;
        info.bVisible = FALSE;
        SetConsoleCursorInfo(hConsole, &info);

        COORD size = { (SHORT)SCREEN_WIDTH, (SHORT)SCREEN_HEIGHT };
        SetConsoleScreenBufferSize(hConsole, size);

        SMALL_RECT windowSize = { 0, 0, (SHORT)(SCREEN_WIDTH - 1), (SHORT)(SCREEN_HEIGHT - 1) };
        SetConsoleWindowInfo(hConsole, TRUE, &windowSize);

        bufferSize = { (SHORT)SCREEN_WIDTH, (SHORT)SCREEN_HEIGHT };
        bufferCoord = { 0, 0 };
        writeRegion = { 0, 0, (SHORT)(SCREEN_WIDTH - 1), (SHORT)(SCREEN_HEIGHT - 1) };
    }

    int getPlayerSpriteHeight() const {
        return themes[currentThemeIndex].run1.height();
    }

public:
    DinoGame() {
        soundEnabled = true;
        highScore = 0;
        state = STATE_MENU;
        currentThemeIndex = 0;
        
        monitorHz = getDisplayRefreshRate();
        targetFps = monitorHz;

        availableFps = { 30, 60, 75, 120, 144, 165, 240, 360 };
        if (find(availableFps.begin(), availableFps.end(), monitorHz) == availableFps.end()) {
            availableFps.push_back(monitorHz);
            sort(availableFps.begin(), availableFps.end());
        }

        currentFpsIndex = 0;
        for (size_t i = 0; i < availableFps.size(); ++i) {
            if (availableFps[i] == monitorHz) {
                currentFpsIndex = (int)i;
                break;
            }
        }

        realFps = (float)targetFps;
        frameCount = 0;
        fpsTimer = 0.0f;

        loadHighScore();
        setupConsoleBuffer();
        reset();
    }

    void cycleFps(int direction = 1) {
        currentFpsIndex = (currentFpsIndex + direction + (int)availableFps.size()) % (int)availableFps.size();
        targetFps = availableFps[currentFpsIndex];
    }

    void nextTheme() {
        currentThemeIndex = (currentThemeIndex + 1) % (int)themes.size();
        dinoY = (float)(GROUND_Y - getPlayerSpriteHeight());
        playBeepAsync(800, 30, soundEnabled);
    }

    void prevTheme() {
        currentThemeIndex = (currentThemeIndex - 1 + (int)themes.size()) % (int)themes.size();
        dinoY = (float)(GROUND_Y - getPlayerSpriteHeight());
        playBeepAsync(700, 30, soundEnabled);
    }

    void reset() {
        dinoY = (float)(GROUND_Y - getPlayerSpriteHeight());
        dinoVelocityY = 0.0f;
        isGrounded = true;
        isDucking = false;
        isJumpHeld = false;
        jumpHoldTimer = 0.0f;
        animTicks = 0.0f;
        score = 0;
        scoreAccumulator = 0.0f;
        currentSpeed = 38.0f;
        paused = false;

        obstacles.clear();
        clouds.clear();
        groundDetails.resize(SCREEN_WIDTH, 0);
        for (int i = 0; i < SCREEN_WIDTH; ++i) {
            groundDetails[i] = (rand() % 10 == 0) ? (rand() % 3 + 1) : 0;
        }

        clouds.push_back({ 15.0f, 3, 5.0f });
        clouds.push_back({ 45.0f, 5, 3.8f });
        clouds.push_back({ 72.0f, 2, 6.2f });
    }

    void handleInput() {
        while (_kbhit()) {
            int key = _getch();
            if (key == 224) {
                key = _getch();
                if (state == STATE_PLAYING) {
                    if (key == 72) {
                        startJump();
                    } else if (key == 80) {
                        isDucking = true;
                    }
                } else if (state == STATE_THEME_SELECT || state == STATE_MENU) {
                    if (key == 75 || key == 72) {
                        prevTheme();
                    } else if (key == 77 || key == 80) {
                        nextTheme();
                    }
                }
            } else {
                if (key == ' ' || key == 'w' || key == 'W') {
                    if (state == STATE_MENU || state == STATE_GAMEOVER || state == STATE_THEME_SELECT) {
                        state = STATE_PLAYING;
                        reset();
                        playBeepAsync(600, 40, soundEnabled);
                    } else if (state == STATE_PLAYING) {
                        startJump();
                    }
                } else if (key == 's' || key == 'S') {
                    if (state == STATE_PLAYING) isDucking = true;
                } else if (key == 't' || key == 'T') {
                    if (state == STATE_MENU) {
                        state = STATE_THEME_SELECT;
                    } else if (state == STATE_THEME_SELECT) {
                        state = STATE_MENU;
                    } else {
                        nextTheme();
                    }
                } else if (key >= '1' && key <= '5') {
                    currentThemeIndex = key - '1';
                    dinoY = (float)(GROUND_Y - getPlayerSpriteHeight());
                    playBeepAsync(850, 30, soundEnabled);
                } else if (key == 'r' || key == 'R') {
                    if (state == STATE_GAMEOVER) {
                        state = STATE_PLAYING;
                        reset();
                        playBeepAsync(600, 40, soundEnabled);
                    }
                } else if (key == 'p' || key == 'P') {
                    if (state == STATE_PLAYING) paused = !paused;
                } else if (key == 'm' || key == 'M') {
                    soundEnabled = !soundEnabled;
                    if (soundEnabled) playBeepAsync(900, 40, true);
                } else if (key == 'f' || key == 'F') {
                    cycleFps(1);
                } else if (key == '+' || key == '=') {
                    cycleFps(1);
                } else if (key == '-' || key == '_') {
                    cycleFps(-1);
                } else if (key == 27 || key == 'q' || key == 'Q') {
                    exit(0);
                }
            }
        }

        bool jumpKeyDown = (GetKeyState(VK_SPACE) & 0x8000) || 
                           (GetKeyState('W') & 0x8000) || 
                           (GetKeyState(VK_UP) & 0x8000);

        if (state == STATE_PLAYING && isGrounded && jumpKeyDown) {
            startJump();
        }

        if (!jumpKeyDown) {
            isJumpHeld = false;
        }

        if (isGrounded && !(GetKeyState('S') & 0x8000) && !(GetKeyState(VK_DOWN) & 0x8000)) {
            isDucking = false;
        }
    }

    void startJump() {
        if (isGrounded && !paused) {
            dinoVelocityY = -38.0f;
            isGrounded = false;
            isJumpHeld = true;
            jumpHoldTimer = 0.0f;
            playBeepAsync(750, 30, soundEnabled);
        }
    }

    void spawnObstacle() {
        float minGap = 28.0f + (currentSpeed * 0.2f);
        if (obstacles.empty() || (SCREEN_WIDTH - obstacles.back().x) > (minGap + (rand() % 28))) {
            Obstacle obs;
            obs.x = (float)(SCREEN_WIDTH - 1);
            obs.animTick = 0.0f;

            int r = rand() % 100;
            if (score > 150 && r < 35) {
                obs.type = PTERODACTYL;
                obs.y = (rand() % 2 == 0) ? (float)(GROUND_Y - 3) : (float)(GROUND_Y - 5);
            } else if (r < 65) {
                obs.type = CACTUS_SMALL;
                obs.y = (float)(GROUND_Y - 3);
            } else if (r < 85) {
                obs.type = CACTUS_DOUBLE;
                obs.y = (float)(GROUND_Y - 3);
            } else {
                obs.type = CACTUS_BIG;
                obs.y = (float)(GROUND_Y - 4);
            }
            obstacles.push_back(obs);
        }
    }

    void update(float dt) {
        frameCount++;
        fpsTimer += dt;
        if (fpsTimer >= 0.5f) {
            realFps = (float)frameCount / fpsTimer;
            frameCount = 0;
            fpsTimer = 0.0f;
        }

        if (state != STATE_PLAYING || paused) return;

        animTicks += dt * 15.0f;

        scoreAccumulator += dt * 15.0f;
        if (scoreAccumulator >= 1.0f) {
            int points = (int)scoreAccumulator;
            score += points;
            scoreAccumulator -= points;

            if (score > 0 && score % 100 == 0) {
                playBeepAsync(1000, 50, soundEnabled);
            }

            if (currentSpeed < 95.0f) {
                currentSpeed += 0.025f * points;
            }
        }

        if (!isGrounded) {
            const float MAX_JUMP_HOLD = 0.20f;
            if (isJumpHeld && jumpHoldTimer < MAX_JUMP_HOLD) {
                jumpHoldTimer += dt;
                dinoVelocityY -= 175.0f * dt;
            } else {
                isJumpHeld = false;
            }

            float gravity;
            if (isDucking) {
                gravity = 300.0f;
            } else if (isJumpHeld && dinoVelocityY < 0) {
                gravity = 95.0f;
            } else {
                gravity = 210.0f;
            }

            dinoVelocityY += gravity * dt;
            dinoY += dinoVelocityY * dt;

            float groundTarget = (float)(GROUND_Y - getPlayerSpriteHeight());
            if (dinoY >= groundTarget) {
                dinoY = groundTarget;
                dinoVelocityY = 0.0f;
                isGrounded = true;
                isJumpHeld = false;
            }
        }

        for (auto& cloud : clouds) {
            cloud.x -= cloud.speed * dt;
            if (cloud.x < -12) {
                cloud.x = (float)(SCREEN_WIDTH + rand() % 20);
                cloud.y = rand() % 6 + 2;
            }
        }

        static float groundScrollTimer = 0.0f;
        groundScrollTimer += currentSpeed * dt;
        if (groundScrollTimer >= 1.0f) {
            int steps = (int)groundScrollTimer;
            groundScrollTimer -= steps;
            for (int s = 0; s < steps; ++s) {
                groundDetails.erase(groundDetails.begin());
                groundDetails.push_back((rand() % 14 == 0) ? (rand() % 3 + 1) : 0);
            }
        }

        spawnObstacle();

        for (size_t i = 0; i < obstacles.size(); ) {
            obstacles[i].x -= currentSpeed * dt;
            obstacles[i].animTick += dt * 8.0f;

            if (obstacles[i].x < -10) {
                obstacles.erase(obstacles.begin() + i);
            } else {
                ++i;
            }
        }

        checkCollision();
    }

    Sprite getDinoSprite() {
        const auto& t = themes[currentThemeIndex];
        if (state == STATE_GAMEOVER) return t.dead;
        int frame = (int)animTicks % 2;
        if (isDucking) {
            return (frame == 0) ? t.duck1 : t.duck2;
        }
        if (!isGrounded) {
            return t.run1;
        }
        return (frame == 0) ? t.run1 : t.run2;
    }

    Sprite getObstacleSprite(const Obstacle& obs) {
        const auto& t = themes[currentThemeIndex];
        switch (obs.type) {
            case CACTUS_SMALL: return t.obsSmall;
            case CACTUS_DOUBLE: return t.obsDouble;
            case CACTUS_BIG: return t.obsBig;
            case PTERODACTYL: 
                return (((int)obs.animTick % 2) == 0) ? t.fly1 : t.fly2;
        }
        return t.obsSmall;
    }

    void checkCollision() {
        Sprite dSprite = getDinoSprite();
        int dinoLeft = 6;
        int dinoRight = dinoLeft + dSprite.width() - 1;
        int dinoTop = (int)dinoY;
        int dinoBottom = dinoTop + dSprite.height() - 1;

        for (const auto& obs : obstacles) {
            Sprite oSprite = getObstacleSprite(obs);
            int obsLeft = (int)obs.x;
            int obsRight = obsLeft + oSprite.width() - 1;
            int obsTop = (int)obs.y;
            int obsBottom = obsTop + oSprite.height() - 1;

            if (dinoRight >= obsLeft + 1 && dinoLeft <= obsRight - 1 &&
                dinoBottom >= obsTop && dinoTop <= obsBottom) {
                
                for (int dy = 0; dy < dSprite.height(); ++dy) {
                    for (int dx = 0; dx < (int)dSprite.lines[dy].size(); ++dx) {
                        if (dSprite.lines[dy][dx] == ' ') continue;

                        int worldDX = dinoLeft + dx;
                        int worldDY = dinoTop + dy;

                        int ox = worldDX - obsLeft;
                        int oy = worldDY - obsTop;

                        if (oy >= 0 && oy < oSprite.height() &&
                            ox >= 0 && ox < (int)oSprite.lines[oy].size()) {
                            if (oSprite.lines[oy][ox] != ' ') {
                                state = STATE_GAMEOVER;
                                saveHighScore();
                                playBeepAsync(350, 180, soundEnabled);
                                return;
                            }
                        }
                    }
                }
            }
        }
    }

    void clearBuffer() {
        for (int i = 0; i < SCREEN_HEIGHT * SCREEN_WIDTH; ++i) {
            buffer[i].Char.AsciiChar = ' ';
            buffer[i].Attributes = COLOR_GRAY;
        }
    }

    void drawText(int x, int y, const string& text, WORD color = COLOR_GRAY) {
        if (y < 0 || y >= SCREEN_HEIGHT) return;
        for (size_t i = 0; i < text.length(); ++i) {
            int px = x + (int)i;
            if (px >= 0 && px < SCREEN_WIDTH) {
                int index = y * SCREEN_WIDTH + px;
                buffer[index].Char.AsciiChar = text[i];
                buffer[index].Attributes = color;
            }
        }
    }

    void drawSprite(int x, int y, const Sprite& sprite, WORD color = COLOR_GREEN) {
        for (int row = 0; row < sprite.height(); ++row) {
            int py = y + row;
            if (py < 0 || py >= SCREEN_HEIGHT) continue;
            for (int col = 0; col < (int)sprite.lines[row].size(); ++col) {
                int px = x + col;
                if (px >= 0 && px < SCREEN_WIDTH) {
                    char ch = sprite.lines[row][col];
                    if (ch != ' ') {
                        int index = py * SCREEN_WIDTH + px;
                        buffer[index].Char.AsciiChar = ch;
                        buffer[index].Attributes = color;
                    }
                }
            }
        }
    }

    void render() {
        clearBuffer();
        const auto& curTheme = themes[currentThemeIndex];

        for (const auto& cloud : clouds) {
            drawText((int)cloud.x, cloud.y, " (___) ", curTheme.cloudColor);
            drawText((int)cloud.x - 1, cloud.y + 1, "(___  _)", curTheme.cloudColor);
        }

        for (int x = 0; x < SCREEN_WIDTH; ++x) {
            int groundIdx = GROUND_Y * SCREEN_WIDTH + x;
            buffer[groundIdx].Char.AsciiChar = curTheme.groundChar;
            buffer[groundIdx].Attributes = curTheme.groundColor;

            if (GROUND_Y + 1 < SCREEN_HEIGHT) {
                int subIdx = (GROUND_Y + 1) * SCREEN_WIDTH + x;
                if (groundDetails[x] == 1) buffer[subIdx].Char.AsciiChar = '.';
                else if (groundDetails[x] == 2) buffer[subIdx].Char.AsciiChar = '_';
                else if (groundDetails[x] == 3) buffer[subIdx].Char.AsciiChar = '\'';
                else buffer[subIdx].Char.AsciiChar = ' ';
                buffer[subIdx].Attributes = COLOR_DARK_GRAY;
            }
        }

        for (const auto& obs : obstacles) {
            Sprite oSprite = getObstacleSprite(obs);
            drawSprite((int)obs.x, (int)obs.y, oSprite, curTheme.obstacleColor);
        }

        Sprite dSprite = getDinoSprite();
        WORD dinoColor = (state == STATE_GAMEOVER) ? COLOR_RED : curTheme.playerColor;
        drawSprite(6, (int)dinoY, dSprite, dinoColor);

        string title = "DINO-RUNNER";
        string themeTag = "[T: " + curTheme.name + "]";
        string fpsLabel = "[F] FPS: " + to_string(targetFps) + " [" + to_string((int)realFps) + "]";
        string soundText = soundEnabled ? "[M] SONIDO: ON" : "[M] MUTE";
        string highStr = "HI " + to_string(highScore);
        string scoreStr = "PTS " + to_string(score);

        drawText(2, 0, title, curTheme.uiAccentColor);
        drawText(15, 0, themeTag, COLOR_CYAN);
        drawText(38, 0, fpsLabel, COLOR_YELLOW);
        drawText(56, 0, soundText, soundEnabled ? COLOR_GREEN : COLOR_DARK_GRAY);
        drawText(SCREEN_WIDTH - (int)highStr.length() - (int)scoreStr.length() - 4, 0, highStr, COLOR_DARK_GRAY);
        drawText(SCREEN_WIDTH - (int)scoreStr.length() - 1, 0, scoreStr, COLOR_WHITE);

        if (state == STATE_MENU) {
            string b1 = "+-----------------------------------------+";
            string b2 = "|         DINO RUNNER: MULTI-THEME        |";
            string b3 = "|                                         |";
            string b4 = "|    > Presiona [ESPACIO] para Iniciar    |";
            string b5 = "|    (Manten presionado para salto alto)  |";
            string b6 = "|                                         |";
            string b7 = "|    [T] Tema: " + curTheme.name;
            while (b7.length() < b1.length() - 1) b7 += " ";
            b7 += "|";
            string b8 = "|    [F] Cambiar FPS: " + to_string(targetFps) + " FPS";
            while (b8.length() < b1.length() - 1) b8 += " ";
            b8 += "|";
            string b9 = "|    [M] Alternar Sonido (ON/OFF)         |";
            string b0 = "|    [1-5] Seleccionar Tema Directo       |";
            string bf = "+-----------------------------------------+";
            int startY = 3;
            int startX = (SCREEN_WIDTH - (int)b1.length()) / 2;

            drawText(startX, startY,      b1, curTheme.uiAccentColor);
            drawText(startX, startY + 1,  b2, COLOR_WHITE);
            drawText(startX, startY + 2,  b3, curTheme.uiAccentColor);
            drawText(startX, startY + 3,  b4, COLOR_YELLOW);
            drawText(startX, startY + 4,  b5, COLOR_GRAY);
            drawText(startX, startY + 5,  b6, curTheme.uiAccentColor);
            drawText(startX, startY + 6,  b7, COLOR_CYAN);
            drawText(startX, startY + 7,  b8, COLOR_YELLOW);
            drawText(startX, startY + 8,  b9, COLOR_GREEN);
            drawText(startX, startY + 9,  b0, COLOR_GRAY);
            drawText(startX, startY + 10, bf, curTheme.uiAccentColor);
        } else if (state == STATE_THEME_SELECT) {
            string h1 = "+---------------------------------------------+";
            string h2 = "|          SELECTOR DE TEMAS / THEMES         |";
            string h3 = "|  [1] Classic Dino     [2] The Simpsons      |";
            string h4 = "|  [3] Super Mario 8-Bit[4] Cyberpunk 2077   |";
            string h5 = "|  [5] Matrix Hacker                          |";
            string h6 = "|                                             |";
            string h7 = "|  Tema Actual: " + curTheme.name;
            while (h7.length() < h1.length() - 1) h7 += " ";
            h7 += "|";
            string h8 = "|  Presiona [ESPACIO] para jugar con este tema|";
            string h9 = "+---------------------------------------------+";
            int startY = 3;
            int startX = (SCREEN_WIDTH - (int)h1.length()) / 2;

            drawText(startX, startY,     h1, COLOR_CYAN);
            drawText(startX, startY + 1, h2, COLOR_WHITE);
            drawText(startX, startY + 2, h3, COLOR_GREEN);
            drawText(startX, startY + 3, h4, COLOR_RED);
            drawText(startX, startY + 4, h5, COLOR_YELLOW);
            drawText(startX, startY + 5, h6, COLOR_CYAN);
            drawText(startX, startY + 6, h7, COLOR_WHITE);
            drawText(startX, startY + 7, h8, COLOR_YELLOW);
            drawText(startX, startY + 8, h9, COLOR_CYAN);
        } else if (state == STATE_GAMEOVER) {
            string g1 = "+----------------------------------+";
            string g2 = "|            GAME OVER             |";
            string g3 = "|    Presiona [ESPACIO] o [R]      |";
            string g4 = "|          para revivir            |";
            string g5 = "+----------------------------------+";
            int boxY = 5;
            int boxX = (SCREEN_WIDTH - (int)g1.length()) / 2;

            drawText(boxX, boxY,     g1, COLOR_RED);
            drawText(boxX, boxY + 1, g2, COLOR_WHITE);
            drawText(boxX, boxY + 2, g3, COLOR_YELLOW);
            drawText(boxX, boxY + 3, g4, COLOR_YELLOW);
            drawText(boxX, boxY + 4, g5, COLOR_RED);
        } else if (paused) {
            string pMsg = "[ JUEGO EN PAUSA - Presiona P para Reanudar ]";
            drawText((SCREEN_WIDTH - (int)pMsg.length()) / 2, 7, pMsg, COLOR_YELLOW);
        }

        string footer = "[ESPACIO: Saltar] [S: Agachar] [T: Cambiar Tema (" + to_string(currentThemeIndex + 1) + "/5)] [F: FPS] [M: Mute]";
        drawText((SCREEN_WIDTH - (int)footer.length()) / 2, SCREEN_HEIGHT - 1, footer, COLOR_DARK_GRAY);

        WriteConsoleOutputA(hConsole, buffer, bufferSize, bufferCoord, &writeRegion);
    }

    void run() {
        srand((unsigned int)time(NULL));

        auto lastTime = high_resolution_clock::now();

        while (true) {
            auto currentTime = high_resolution_clock::now();
            duration<float> elapsed = currentTime - lastTime;
            lastTime = currentTime;

            float dt = elapsed.count();
            if (dt > 0.1f) dt = 0.1f;

            handleInput();
            update(dt);
            render();

            long long targetMicroseconds = 1000000 / targetFps;
            auto frameWorkTime = duration_cast<microseconds>(
                high_resolution_clock::now() - currentTime
            );

            if (frameWorkTime.count() < targetMicroseconds) {
                this_thread::sleep_for(microseconds(targetMicroseconds - frameWorkTime.count()));
            }
        }
    }
};

int main() {
    HWND console = GetConsoleWindow();
    RECT r;
    GetWindowRect(console, &r);
    MoveWindow(console, r.left, r.top, 780, 490, TRUE);
    SetConsoleTitleA("Dinosaurio Runner - Pure ASCII Edition");

    DinoGame game;
    game.run();

    return 0;
}
