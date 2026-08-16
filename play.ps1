<#
.SYNOPSIS
    Dino Runner Console - Pure ASCII Pro Edition
.DESCRIPTION
    Chrome Dino game for Windows Console (PowerShell / CMD).
    100% pure ASCII characters, compact 4-line scale, variable jump physics, and 5 trending themes.
    Executable in 1 line via:
        irm https://raw.githubusercontent.com/ldmsboy/dino-runner-console/main/play.ps1 | iex
#>

$Source = @"
using System;
using System.Collections.Generic;
using System.IO;
using System.Runtime.InteropServices;
using System.Threading;

public class DinoRunner {
    [DllImport("kernel32.dll", SetLastError = true)]
    static extern IntPtr GetStdHandle(int nStdHandle);

    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool SetConsoleScreenBufferSize(IntPtr hConsoleOutput, COORD dwSize);

    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool SetConsoleWindowInfo(IntPtr hConsoleOutput, bool bAbsolute, ref SMALL_RECT lpConsoleWindow);

    [DllImport("kernel32.dll", SetLastError = true)]
    static extern bool SetConsoleCursorInfo(IntPtr hConsoleOutput, ref CONSOLE_CURSOR_INFO lpConsoleCursorInfo);

    [DllImport("kernel32.dll", SetLastError = true, CharSet = CharSet.Ansi)]
    static extern bool WriteConsoleOutputA(
        IntPtr hConsoleOutput,
        [In] CHAR_INFO[] lpBuffer,
        COORD dwBufferSize,
        COORD dwBufferCoord,
        ref SMALL_RECT lpWriteRegion
    );

    [DllImport("user32.dll")]
    static extern short GetAsyncKeyState(int vKey);

    [DllImport("user32.dll")]
    static extern bool EnumDisplaySettingsA(string lpszDeviceName, int iModeNum, ref DEVMODE lpDevMode);

    [StructLayout(LayoutKind.Sequential)]
    public struct DEVMODE {
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 32)] public string dmDeviceName;
        public short dmSpecVersion;
        public short dmDriverVersion;
        public short dmSize;
        public short dmDriverExtra;
        public int dmFields;
        public int dmPositionX;
        public int dmPositionY;
        public int dmDisplayOrientation;
        public int dmDisplayFixedOutput;
        public short dmColor;
        public short dmDuplex;
        public short dmYResolution;
        public short dmTTOption;
        public short dmCollate;
        [MarshalAs(UnmanagedType.ByValTStr, SizeConst = 32)] public string dmFormName;
        public short dmLogPixels;
        public short dmBitsPerPel;
        public int dmPelsWidth;
        public int dmPelsHeight;
        public int dmDisplayFlags;
        public int dmDisplayFrequency;
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct COORD {
        public short X;
        public short Y;
        public COORD(short x, short y) { X = x; Y = y; }
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct SMALL_RECT {
        public short Left;
        public short Top;
        public short Right;
        public short Bottom;
        public SMALL_RECT(short l, short t, short r, short b) { Left = l; Top = t; Right = r; Bottom = b; }
    }

    [StructLayout(LayoutKind.Sequential)]
    public struct CONSOLE_CURSOR_INFO {
        public uint dwSize;
        public bool bVisible;
    }

    [StructLayout(LayoutKind.Explicit)]
    public struct CHAR_INFO {
        [FieldOffset(0)] public byte AsciiChar;
        [FieldOffset(2)] public ushort Attributes;
    }

    const int STD_OUTPUT_HANDLE = -11;
    const int SCREEN_WIDTH = 84;
    const int SCREEN_HEIGHT = 24;
    const int GROUND_Y = 18;

    enum GameState { Menu, Playing, ThemeSelect, GameOver }

    public class GameTheme {
        public string Name;
        public ushort PlayerColor;
        public ushort ObstacleColor;
        public ushort GroundColor;
        public ushort AccentColor;
        public ushort CloudColor;
        public string[] Run1;
        public string[] Run2;
        public string[] Duck1;
        public string[] Duck2;
        public string[] Dead;
        public string[] ObsSmall;
        public string[] ObsDouble;
        public string[] ObsBig;
        public string[] Fly1;
        public string[] Fly2;
        public byte GroundChar;
    }

    static List<GameTheme> themes = new List<GameTheme> {
        new GameTheme {
            Name = "Classic Dino",
            PlayerColor = 10, ObstacleColor = 12, GroundColor = 14, AccentColor = 14, CloudColor = 8,
            Run1 = new string[] { "    ___ ", "   / _ )", " _/ /_  ", "/_// \\  " },
            Run2 = new string[] { "    ___ ", "   / _ )", " _/ /_  ", "/_/_\\ \\ " },
            Duck1 = new string[] { "        ", "   ____ ", " _/ _)__", "/_|___/_" },
            Duck2 = new string[] { "        ", "   ____ ", " _/ _)__", "/_|___\\ " },
            Dead = new string[] { "    ___ ", "   / x )", " _/ /_  ", "/_// \\  " },
            ObsSmall = new string[] { " | ", "|||", " | " },
            ObsDouble = new string[] { " | | ", "|||||", " | | " },
            ObsBig = new string[] { "  |  ", " _|_ ", "| | |", "  |  " },
            Fly1 = new string[] { " _/O>", "<_ / " },
            Fly2 = new string[] { " <_O\\", "  \\_>" },
            GroundChar = (byte)'='
        },
        new GameTheme {
            Name = "The Simpsons",
            PlayerColor = 14, ObstacleColor = 13, GroundColor = 10, AccentColor = 14, CloudColor = 7,
            Run1 = new string[] { " |\\/|\\/| ", " | (o)(o)", " (C  _>  ", "  /   \\  " },
            Run2 = new string[] { " |\\/|\\/| ", " | (o)(o)", " (C  _>  ", "   / /   " },
            Duck1 = new string[] { "         ", " |\\/|\\/| ", " (C(o)(o)", " (o)==(o)" },
            Duck2 = new string[] { "         ", " |\\/|\\/| ", " (C(o)(o)", " (o)==(o)" },
            Dead = new string[] { " |\\/|\\/| ", " | (x)(x)", " (C  __  ", "  --|--  " },
            ObsSmall = new string[] { "[DUFF]", "|====|", "[____]" },
            ObsDouble = new string[] { " (@) ", "(@ @)", " (@) " },
            ObsBig = new string[] { " _||_ ", "(o_o) ", " |==| " },
            Fly1 = new string[] { "<(RAD)>", " \\___/ " },
            Fly2 = new string[] { " <RAD> ", " /___\\ " },
            GroundChar = (byte)'='
        },
        new GameTheme {
            Name = "Super Mario 8-Bit",
            PlayerColor = 12, ObstacleColor = 14, GroundColor = 6, AccentColor = 12, CloudColor = 15,
            Run1 = new string[] { "  _[#M#]_ ", "  [(o)(o)]", " (C  [=]  ", "  /HH HH\\ " },
            Run2 = new string[] { "  _[#M#]_ ", "  [(o)(o)]", " (C  [=]  ", "   \\H H\\  " },
            Duck1 = new string[] { "          ", "  _[#M#]_ ", " (C (o)[=]", "  ==HHH== " },
            Duck2 = new string[] { "          ", "  _[#M#]_ ", " (C (o)[=]", "  ==HHH== " },
            Dead = new string[] { "  _[#M#]_ ", "  [(x)(x)]", " (C  [=]  ", "  --H-H-- " },
            ObsSmall = new string[] { " ___ ", "(o o)", "(===)" },
            ObsDouble = new string[] { " (..) ", " [###]", " /   \\" },
            ObsBig = new string[] { "\\o_o/", " | | ", "[===]" },
            Fly1 = new string[] { "<=[O_O]", " <==== " },
            Fly2 = new string[] { "<=[o_o]", " <==== " },
            GroundChar = (byte)'='
        },
        new GameTheme {
            Name = "Cyberpunk 2077",
            PlayerColor = 11, ObstacleColor = 14, GroundColor = 3, AccentColor = 11, CloudColor = 8,
            Run1 = new string[] { " [=V-77=] ", " <[o_O]>  ", "  /|#|\\_  ", "  /   \\   " },
            Run2 = new string[] { " [=V-77=] ", " <[o_O]>  ", "  /|#|\\_  ", "   / /    " },
            Duck1 = new string[] { "          ", " [=V-77=] ", " <[o_O]>==", " //   \\\\  " },
            Duck2 = new string[] { "          ", " [=V-77=] ", " <[o_O]>==", "  \\\\ //   " },
            Dead = new string[] { " [=V-77=] ", " <[x_X]>  ", "  /|#|\\_  ", "  --|--   " },
            ObsSmall = new string[] { "|FIRE|", "|WALL|", "[####]" },
            ObsDouble = new string[] { " /\\ ", "[WARN]", " \\/ " },
            ObsBig = new string[] { "[GLITCH]", "  _||_  " },
            Fly1 = new string[] { "<[SCAN]>", "  /--\\  " },
            Fly2 = new string[] { " <SCAN> ", "  \\--/  " },
            GroundChar = (byte)'#'
        },
        new GameTheme {
            Name = "Matrix Hacker",
            PlayerColor = 10, ObstacleColor = 2, GroundColor = 10, AccentColor = 10, CloudColor = 2,
            Run1 = new string[] { " {0101} ", " [root] ", "  /01\\_ ", " //  01 " },
            Run2 = new string[] { " {1010} ", " [root] ", "  /01\\_ ", " 10  \\\\ " },
            Duck1 = new string[] { "        ", " {1010} ", " [sudo]==", " 10   01 " },
            Duck2 = new string[] { "        ", " {0101} ", " [sudo]==", " 01   10 " },
            Dead = new string[] { " {NULL} ", " [DEAD] ", "  /xx\\_ ", " --|--  " },
            ObsSmall = new string[] { "<BUG>", "/|||\\", " ||| " },
            ObsDouble = new string[] { "[ERR]", "/! !\\", "[404]" },
            ObsBig = new string[] { "[DAEMON]", "  ||||  " },
            Fly1 = new string[] { "<<001>>", " \\===/ " },
            Fly2 = new string[] { "<<110>>", " /===\\ " },
            GroundChar = (byte)'%'
        }
    };

    struct Obstacle {
        public float x;
        public float y;
        public int type;
        public float tick;
    }

    struct Cloud {
        public float x;
        public int y;
        public float speed;
    }

    static int GetDisplayRefreshRate() {
        try {
            DEVMODE dm = new DEVMODE();
            dm.dmSize = (short)Marshal.SizeOf(typeof(DEVMODE));
            if (EnumDisplaySettingsA(null, -1, ref dm) && dm.dmDisplayFrequency >= 30) {
                return dm.dmDisplayFrequency;
            }
        } catch {}
        return 60;
    }

    static void PlaySoundAsync(int freq, int dur, bool enabled) {
        if (!enabled) return;
        ThreadPool.QueueUserWorkItem(_ => {
            try { Console.Beep(freq, dur); } catch {}
        });
    }

    public static void Start() {
        IntPtr hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        
        try {
            Console.Title = "Dino Runner Console - Pure ASCII Pro Edition";
        } catch {}

        CONSOLE_CURSOR_INFO cInfo = new CONSOLE_CURSOR_INFO { dwSize = 100, bVisible = false };
        SetConsoleCursorInfo(hOut, ref cInfo);

        COORD bSize = new COORD((short)SCREEN_WIDTH, (short)SCREEN_HEIGHT);
        SetConsoleScreenBufferSize(hOut, bSize);

        SMALL_RECT wRect = new SMALL_RECT(0, 0, (short)(SCREEN_WIDTH - 1), (short)(SCREEN_HEIGHT - 1));
        SetConsoleWindowInfo(hOut, true, ref wRect);

        CHAR_INFO[] buffer = new CHAR_INFO[SCREEN_WIDTH * SCREEN_HEIGHT];
        Random rnd = new Random();

        int currentTheme = 0;
        int monitorHz = GetDisplayRefreshRate();
        int targetFps = monitorHz;

        List<int> fpsList = new List<int> { 30, 60, 75, 120, 144, 165, 240, 360 };
        if (!fpsList.Contains(monitorHz)) {
            fpsList.Add(monitorHz);
            fpsList.Sort();
        }
        int fpsIndex = fpsList.IndexOf(monitorHz);

        int highScore = 0;
        string scoreFile = Path.Combine(Environment.GetFolderPath(Environment.SpecialFolder.UserProfile), ".dino_highscore");
        if (File.Exists(scoreFile)) {
            int.TryParse(File.ReadAllText(scoreFile), out highScore);
        }

        GameState state = GameState.Menu;
        bool sound = true;
        bool paused = false;

        Func<int> getSpriteH = () => themes[currentTheme].Run1.Length;

        float dinoY = GROUND_Y - getSpriteH();
        float dinoVelY = 0;
        bool isGrounded = true;
        bool isDucking = false;
        bool isJumpHeld = false;
        float jumpHoldTimer = 0;
        float animTicks = 0;
        int score = 0;
        float scoreAccum = 0;
        float speed = 38.0f;

        List<Obstacle> obstacles = new List<Obstacle>();
        List<Cloud> clouds = new List<Cloud> {
            new Cloud { x = 15, y = 3, speed = 5.0f },
            new Cloud { x = 45, y = 5, speed = 3.8f },
            new Cloud { x = 72, y = 2, speed = 6.2f }
        };
        int[] groundDetails = new int[SCREEN_WIDTH];

        Action resetGame = () => {
            dinoY = GROUND_Y - getSpriteH();
            dinoVelY = 0;
            isGrounded = true;
            isDucking = false;
            isJumpHeld = false;
            jumpHoldTimer = 0;
            animTicks = 0;
            score = 0;
            scoreAccum = 0;
            speed = 38.0f;
            paused = false;
            obstacles.Clear();
            for (int i = 0; i < SCREEN_WIDTH; i++) {
                groundDetails[i] = (rnd.Next(10) == 0) ? rnd.Next(1, 4) : 0;
            }
        };

        resetGame();

        DateTime lastTime = DateTime.UtcNow;
        float realFps = targetFps;
        int frames = 0;
        float fpsTimer = 0;
        float groundScroll = 0;

        while (true) {
            DateTime now = DateTime.UtcNow;
            float dt = (float)(now - lastTime).TotalSeconds;
            lastTime = now;
            if (dt > 0.1f) dt = 0.1f;

            frames++;
            fpsTimer += dt;
            if (fpsTimer >= 0.5f) {
                realFps = frames / fpsTimer;
                frames = 0;
                fpsTimer = 0;
            }

            while (Console.KeyAvailable) {
                var keyInfo = Console.ReadKey(true);
                if (keyInfo.Key == ConsoleKey.Spacebar || keyInfo.Key == ConsoleKey.W || keyInfo.Key == ConsoleKey.UpArrow) {
                    if (state == GameState.Menu || state == GameState.GameOver || state == GameState.ThemeSelect) {
                        state = GameState.Playing;
                        resetGame();
                        PlaySoundAsync(600, 40, sound);
                    } else if (state == GameState.Playing && isGrounded && !paused) {
                        dinoVelY = -38.0f;
                        isGrounded = false;
                        isJumpHeld = true;
                        jumpHoldTimer = 0;
                        PlaySoundAsync(750, 30, sound);
                    }
                } else if (keyInfo.Key == ConsoleKey.S || keyInfo.Key == ConsoleKey.DownArrow) {
                    if (state == GameState.Playing) isDucking = true;
                } else if (keyInfo.Key == ConsoleKey.T) {
                    if (state == GameState.Menu) state = GameState.ThemeSelect;
                    else if (state == GameState.ThemeSelect) state = GameState.Menu;
                    else {
                        currentTheme = (currentTheme + 1) % themes.Count;
                        dinoY = GROUND_Y - getSpriteH();
                    }
                    PlaySoundAsync(800, 30, sound);
                } else if (keyInfo.Key >= ConsoleKey.D1 && keyInfo.Key <= ConsoleKey.D5) {
                    currentTheme = (int)keyInfo.Key - (int)ConsoleKey.D1;
                    dinoY = GROUND_Y - getSpriteH();
                    PlaySoundAsync(850, 30, sound);
                } else if (keyInfo.Key == ConsoleKey.R) {
                    if (state == GameState.GameOver) {
                        state = GameState.Playing;
                        resetGame();
                        PlaySoundAsync(600, 40, sound);
                    }
                } else if (keyInfo.Key == ConsoleKey.P) {
                    if (state == GameState.Playing) paused = !paused;
                } else if (keyInfo.Key == ConsoleKey.M) {
                    sound = !sound;
                    if (sound) PlaySoundAsync(900, 40, true);
                } else if (keyInfo.Key == ConsoleKey.F || keyInfo.Key == ConsoleKey.OemPlus || keyInfo.Key == ConsoleKey.Add) {
                    fpsIndex = (fpsIndex + 1) % fpsList.Count;
                    targetFps = fpsList[fpsIndex];
                } else if (keyInfo.Key == ConsoleKey.OemMinus || keyInfo.Key == ConsoleKey.Subtract) {
                    fpsIndex = (fpsIndex - 1 + fpsList.Count) % fpsList.Count;
                    targetFps = fpsList[fpsIndex];
                } else if (keyInfo.Key == ConsoleKey.Q || keyInfo.Key == ConsoleKey.Escape) {
                    return;
                }
            }

            bool jumpKeyDown = (GetAsyncKeyState(0x20) != 0) || (GetAsyncKeyState(0x57) != 0) || (GetAsyncKeyState(0x26) != 0);
            if (state == GameState.Playing && isGrounded && jumpKeyDown) {
                dinoVelY = -38.0f;
                isGrounded = false;
                isJumpHeld = true;
                jumpHoldTimer = 0;
            }
            if (!jumpKeyDown) {
                isJumpHeld = false;
            }

            if (isGrounded && (GetAsyncKeyState(0x53) == 0) && (GetAsyncKeyState(0x28) == 0)) {
                isDucking = false;
            }

            if (state == GameState.Playing && !paused) {
                animTicks += dt * 15.0f;

                scoreAccum += dt * 15.0f;
                if (scoreAccum >= 1.0f) {
                    int pts = (int)scoreAccum;
                    score += pts;
                    scoreAccum -= pts;
                    if (score > 0 && score % 100 == 0) {
                        PlaySoundAsync(1000, 50, sound);
                    }
                    if (speed < 95.0f) {
                        speed += 0.025f * pts;
                    }
                }

                if (!isGrounded) {
                    if (isJumpHeld && jumpHoldTimer < 0.20f) {
                        jumpHoldTimer += dt;
                        dinoVelY -= 175.0f * dt;
                    } else {
                        isJumpHeld = false;
                    }

                    float gravity = isDucking ? 300.0f : (isJumpHeld && dinoVelY < 0 ? 95.0f : 210.0f);
                    dinoVelY += gravity * dt;
                    dinoY += dinoVelY * dt;

                    float groundTarget = GROUND_Y - getSpriteH();
                    if (dinoY >= groundTarget) {
                        dinoY = groundTarget;
                        dinoVelY = 0;
                        isGrounded = true;
                        isJumpHeld = false;
                    }
                }

                for (int i = 0; i < clouds.Count; i++) {
                    var c = clouds[i];
                    c.x -= c.speed * dt;
                    if (c.x < -12) {
                        c.x = SCREEN_WIDTH + rnd.Next(20);
                        c.y = rnd.Next(2, 8);
                    }
                    clouds[i] = c;
                }

                groundScroll += speed * dt;
                if (groundScroll >= 1.0f) {
                    int steps = (int)groundScroll;
                    groundScroll -= steps;
                    for (int s = 0; s < steps; s++) {
                        for (int i = 0; i < SCREEN_WIDTH - 1; i++) {
                            groundDetails[i] = groundDetails[i + 1];
                        }
                        groundDetails[SCREEN_WIDTH - 1] = (rnd.Next(14) == 0) ? rnd.Next(1, 4) : 0;
                    }
                }

                float minGap = 28.0f + (speed * 0.2f);
                if (obstacles.Count == 0 || (SCREEN_WIDTH - obstacles[obstacles.Count - 1].x) > (minGap + rnd.Next(28))) {
                    Obstacle obs = new Obstacle();
                    obs.x = SCREEN_WIDTH - 1;
                    obs.tick = 0;

                    int r = rnd.Next(100);
                    if (score > 150 && r < 35) {
                        obs.type = 3;
                        obs.y = (rnd.Next(2) == 0) ? (GROUND_Y - 3) : (GROUND_Y - 5);
                    } else if (r < 65) {
                        obs.type = 0;
                        obs.y = GROUND_Y - 3;
                    } else if (r < 85) {
                        obs.type = 1;
                        obs.y = GROUND_Y - 3;
                    } else {
                        obs.type = 2;
                        obs.y = GROUND_Y - 4;
                    }
                    obstacles.Add(obs);
                }

                for (int i = obstacles.Count - 1; i >= 0; i--) {
                    var obs = obstacles[i];
                    obs.x -= speed * dt;
                    obs.tick += dt * 8.0f;
                    if (obs.x < -10) {
                        obstacles.RemoveAt(i);
                    } else {
                        obstacles[i] = obs;
                    }
                }

                var curT = themes[currentTheme];
                int frame = (int)animTicks % 2;
                string[] dSprite = (isDucking)
                    ? ((frame == 0) ? curT.Duck1 : curT.Duck2)
                    : (!isGrounded ? curT.Run1 : ((frame == 0) ? curT.Run1 : curT.Run2));

                int dinoL = 6;
                int dinoR = dinoL + dSprite[0].Length - 1;
                int dinoT = (int)dinoY;
                int dinoB = dinoT + dSprite.Length - 1;

                foreach (var obs in obstacles) {
                    string[] oSprite = (obs.type == 0) ? curT.ObsSmall : (obs.type == 1) ? curT.ObsDouble : (obs.type == 2) ? curT.ObsBig : ((((int)obs.tick % 2) == 0) ? curT.Fly1 : curT.Fly2);
                    int obsL = (int)obs.x;
                    int obsR = obsL + oSprite[0].Length - 1;
                    int obsT = (int)obs.y;
                    int obsB = obsT + oSprite.Length - 1;

                    if (dinoR >= obsL + 1 && dinoL <= obsR - 1 && dinoB >= obsT && dinoT <= obsB) {
                        for (int dy = 0; dy < dSprite.Length; dy++) {
                            for (int dx = 0; dx < dSprite[dy].Length; dx++) {
                                if (dSprite[dy][dx] == ' ') continue;
                                int wX = dinoL + dx;
                                int wY = dinoT + dy;
                                int oX = wX - obsL;
                                int oY = wY - obsT;
                                if (oY >= 0 && oY < oSprite.Length && oX >= 0 && oX < oSprite[oY].Length) {
                                    if (oSprite[oY][oX] != ' ') {
                                        state = GameState.GameOver;
                                        if (score > highScore) {
                                            highScore = score;
                                            try { File.WriteAllText(scoreFile, highScore.ToString()); } catch {}
                                        }
                                        PlaySoundAsync(350, 180, sound);
                                        break;
                                    }
                                }
                            }
                            if (state == GameState.GameOver) break;
                        }
                    }
                }
            }

            var activeTheme = themes[currentTheme];
            for (int i = 0; i < buffer.Length; i++) {
                buffer[i].AsciiChar = 32;
                buffer[i].Attributes = 7;
            }

            Action<int, int, string, ushort> drawText = (x, y, txt, col) => {
                if (y < 0 || y >= SCREEN_HEIGHT) return;
                for (int i = 0; i < txt.Length; i++) {
                    int px = x + i;
                    if (px >= 0 && px < SCREEN_WIDTH) {
                        int idx = y * SCREEN_WIDTH + px;
                        buffer[idx].AsciiChar = (byte)txt[i];
                        buffer[idx].Attributes = col;
                    }
                }
            };

            Action<int, int, string[], ushort> drawSprite = (x, y, sp, col) => {
                for (int r = 0; r < sp.Length; r++) {
                    int py = y + r;
                    if (py < 0 || py >= SCREEN_HEIGHT) continue;
                    for (int c = 0; c < sp[r].Length; c++) {
                        int px = x + c;
                        if (px >= 0 && px < SCREEN_WIDTH) {
                            char ch = sp[r][c];
                            if (ch != ' ') {
                                int idx = py * SCREEN_WIDTH + px;
                                buffer[idx].AsciiChar = (byte)ch;
                                buffer[idx].Attributes = col;
                            }
                        }
                    }
                }
            };

            foreach (var cl in clouds) {
                drawText((int)cl.x, cl.y, " (___) ", activeTheme.CloudColor);
                drawText((int)cl.x - 1, cl.y + 1, "(___  _)", activeTheme.CloudColor);
            }

            for (int x = 0; x < SCREEN_WIDTH; x++) {
                int gIdx = GROUND_Y * SCREEN_WIDTH + x;
                buffer[gIdx].AsciiChar = activeTheme.GroundChar;
                buffer[gIdx].Attributes = activeTheme.GroundColor;

                int sIdx = (GROUND_Y + 1) * SCREEN_WIDTH + x;
                if (groundDetails[x] == 1) buffer[sIdx].AsciiChar = (byte)'.';
                else if (groundDetails[x] == 2) buffer[sIdx].AsciiChar = (byte)'_';
                else if (groundDetails[x] == 3) buffer[sIdx].AsciiChar = (byte)'\'';
                buffer[sIdx].Attributes = 8;
            }

            foreach (var obs in obstacles) {
                string[] oSprite = (obs.type == 0) ? activeTheme.ObsSmall : (obs.type == 1) ? activeTheme.ObsDouble : (obs.type == 2) ? activeTheme.ObsBig : ((((int)obs.tick % 2) == 0) ? activeTheme.Fly1 : activeTheme.Fly2);
                drawSprite((int)obs.x, (int)obs.y, oSprite, activeTheme.ObstacleColor);
            }

            int f = (int)animTicks % 2;
            string[] curDino = (state == GameState.GameOver) ? activeTheme.Dead : (isDucking)
                ? ((f == 0) ? activeTheme.Duck1 : activeTheme.Duck2)
                : (!isGrounded ? activeTheme.Run1 : ((f == 0) ? activeTheme.Run1 : activeTheme.Run2));
            drawSprite(6, (int)dinoY, curDino, (state == GameState.GameOver) ? (ushort)12 : activeTheme.PlayerColor);

            string title = "DINO-RUNNER";
            string themeTag = "[T: " + activeTheme.Name + "]";
            string fpsLabel = "[F] FPS: " + targetFps + " [" + (int)realFps + "]";
            drawText(2, 0, title, activeTheme.AccentColor);
            drawText(15, 0, themeTag, 11);
            drawText(38, 0, fpsLabel, 14);
            drawText(56, 0, sound ? "[M] SONIDO: ON" : "[M] MUTE", sound ? (ushort)10 : (ushort)8);
            drawText(SCREEN_WIDTH - 24, 0, "HI " + highScore.ToString("D5") + "  PTS " + score.ToString("D5"), 15);

            if (state == GameState.Menu) {
                drawText(20, 3, "+-----------------------------------------+", activeTheme.AccentColor);
                drawText(20, 4, "|         DINO RUNNER: MULTI-THEME        |", 15);
                drawText(20, 5, "|                                         |", activeTheme.AccentColor);
                drawText(20, 6, "|    > Presiona [ESPACIO] para Iniciar    |", 14);
                drawText(20, 7, "|    (Manten presionado para salto alto)  |", 7);
                drawText(20, 8, ("|    [T] Tema: " + activeTheme.Name).PadRight(42) + "|", 11);
                drawText(20, 9, ("|    [F] Cambiar FPS: " + targetFps + " FPS").PadRight(42) + "|", 14);
                drawText(20, 10,"|    [M] Alternar Sonido (ON/OFF)         |", 10);
                drawText(20, 11,"|    [1-5] Seleccionar Tema Directo       |", 7);
                drawText(20, 12,"+-----------------------------------------+", activeTheme.AccentColor);
            } else if (state == GameState.ThemeSelect) {
                drawText(18, 3, "+---------------------------------------------+", 11);
                drawText(18, 4, "|          SELECTOR DE TEMAS / THEMES         |", 15);
                drawText(18, 5, "|  [1] Classic Dino     [2] The Simpsons      |", 10);
                drawText(18, 6, "|  [3] Super Mario 8-Bit[4] Cyberpunk 2077   |", 12);
                drawText(18, 7, "|  [5] Matrix Hacker                          |", 14);
                drawText(18, 8, "|                                             |", 11);
                drawText(18, 9, ("|  Tema Actual: " + activeTheme.Name).PadRight(46) + "|", 15);
                drawText(18, 10,"|  Presiona [ESPACIO] para jugar con este tema|", 14);
                drawText(18, 11,"+---------------------------------------------+", 11);
            } else if (state == GameState.GameOver) {
                drawText(24, 5, "+----------------------------------+", 12);
                drawText(24, 6, "|            GAME OVER             |", 15);
                drawText(24, 7, "|    Presiona [ESPACIO] o [R]      |", 14);
                drawText(24, 8, "|          para revivir            |", 14);
                drawText(24, 9,"+----------------------------------+", 12);
            } else if (paused) {
                drawText(20, 7, "[ JUEGO EN PAUSA - Presiona P para Reanudar ]", 14);
            }

            drawText(4, SCREEN_HEIGHT - 1, "[ESPACIO: Saltar] [S: Agachar] [T: Cambiar Tema (" + (currentTheme + 1) + "/5)] [F: FPS] [M: Mute]", 8);

            COORD zeroCoord = new COORD(0, 0);
            SMALL_RECT rOut = new SMALL_RECT(0, 0, (short)(SCREEN_WIDTH - 1), (short)(SCREEN_HEIGHT - 1));
            WriteConsoleOutputA(hOut, buffer, bSize, zeroCoord, ref rOut);

            long frameWork = (DateTime.UtcNow.Ticks - now.Ticks) / 10;
            long targetMicro = 1000000 / targetFps;
            int sleepMs = (int)((targetMicro - frameWork) / 1000);
            if (sleepMs > 0) Thread.Sleep(sleepMs);
        }
    }
}
"@

Add-Type -TypeDefinition $Source -Language CSharp
[DinoRunner]::Start()
