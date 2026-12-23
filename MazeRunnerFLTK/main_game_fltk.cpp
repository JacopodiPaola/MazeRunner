#include "AI.h"
#include "Game.h"

#include <FL/Fl.H>
#include <FL/Fl_Box.H>
#include <FL/Fl_Button.H>
#include <FL/Fl_Choice.H>
#include <FL/Fl_Double_Window.H>
#include <FL/fl_ask.H>
#include <FL/fl_draw.H>

#include <functional>
#include <sstream>
#include <string>
#include <utility>

namespace {

constexpr int CELL_SIZE = 30;
constexpr int BOARD_SIZE = SIZE * CELL_SIZE;
constexpr double AI_DELAY_SECONDS = 0.45;

struct Palette {
    Fl_Color wall;
    Fl_Color floor;
    Fl_Color grid;
    Fl_Color player;
    Fl_Color enemy;
    Fl_Color treasure;
    Fl_Color exit;
};

Palette paletteFor(int theme) {
    if (theme == 1) {
        return {
            fl_rgb_color(43, 73, 62), fl_rgb_color(218, 228, 198),
            fl_rgb_color(161, 185, 143), fl_rgb_color(64, 128, 194),
            fl_rgb_color(157, 75, 120), fl_rgb_color(221, 151, 53),
            fl_rgb_color(50, 151, 105)
        };
    }
    if (theme == 2) {
        return {
            fl_rgb_color(65, 48, 91), fl_rgb_color(244, 207, 204),
            fl_rgb_color(207, 149, 169), fl_rgb_color(54, 158, 177),
            fl_rgb_color(197, 66, 83), fl_rgb_color(244, 174, 64),
            fl_rgb_color(73, 166, 128)
        };
    }
    return {
        fl_rgb_color(39, 48, 68), fl_rgb_color(215, 225, 239),
        fl_rgb_color(145, 162, 187), fl_rgb_color(54, 116, 218),
        fl_rgb_color(207, 68, 76), fl_rgb_color(238, 177, 52),
        fl_rgb_color(54, 155, 112)
    };
}

void drawSprite(char tile, int x, int y, const Palette& palette) {
    if (tile == 'P') {
        // Small explorer bot with a visor and feet.
        fl_color(palette.player);
        fl_pie(x + 5, y + 3, 20, 21, 0, 360);
        fl_rectf(x + 9, y + 22, 5, 4);
        fl_rectf(x + 17, y + 22, 5, 4);
        fl_color(fl_rgb_color(235, 246, 255));
        fl_pie(x + 9, y + 8, 12, 9, 0, 360);
        fl_color(fl_rgb_color(35, 54, 78));
        fl_pie(x + 12, y + 11, 2, 2, 0, 360);
        fl_pie(x + 17, y + 11, 2, 2, 0, 360);
        return;
    }

    if (tile == 'E') {
        // Grumpy maze creature with horns and bright eyes.
        fl_color(palette.enemy);
        fl_pie(x + 4, y + 7, 22, 18, 0, 360);
        fl_line(x + 8, y + 9, x + 5, y + 3, x + 13, y + 7);
        fl_line(x + 17, y + 7, x + 25, y + 3, x + 22, y + 10);
        fl_color(fl_rgb_color(255, 246, 217));
        fl_pie(x + 9, y + 12, 5, 5, 0, 360);
        fl_pie(x + 17, y + 12, 5, 5, 0, 360);
        fl_color(fl_rgb_color(42, 34, 50));
        fl_pie(x + 11, y + 14, 2, 2, 0, 360);
        fl_pie(x + 19, y + 14, 2, 2, 0, 360);
        return;
    }

    if (tile == 'T') {
        // Treasure chest with a bright lid and clasp.
        fl_color(fl_rgb_color(113, 70, 38));
        fl_rectf(x + 5, y + 11, 20, 14);
        fl_color(palette.treasure);
        fl_rectf(x + 4, y + 8, 22, 7);
        fl_rectf(x + 6, y + 15, 18, 8);
        fl_color(fl_rgb_color(255, 230, 132));
        fl_rectf(x + 14, y + 13, 3, 7);
        fl_color(fl_rgb_color(113, 70, 38));
        fl_rect(x + 5, y + 11, 20, 14);
        return;
    }

    if (tile == 'X') {
        // Layered portal.
        fl_color(palette.exit);
        fl_pie(x + 5, y + 2, 20, 26, 0, 360);
        fl_color(fl_rgb_color(226, 248, 238));
        fl_pie(x + 9, y + 5, 12, 20, 0, 360);
        fl_color(fl_rgb_color(74, 79, 125));
        fl_pie(x + 12, y + 8, 6, 14, 0, 360);
    }
}

class MazeView : public Fl_Widget {
public:
    MazeView(int x, int y, Game& game)
        : Fl_Widget(x, y, BOARD_SIZE, BOARD_SIZE, ""),
          game_(game),
          theme_(0) {
        box(FL_DOWN_BOX);
    }

    void setTheme(int theme) {
        theme_ = theme;
        redraw();
    }

    void setMoveHandler(std::function<void(char)> handler) {
        moveHandler_ = std::move(handler);
    }

    void draw() override {
        const Palette palette = paletteFor(theme_);
        for (int row = 0; row < SIZE; ++row) {
            for (int col = 0; col < SIZE; ++col) {
                const int tileX = x() + col * CELL_SIZE;
                const int tileY = y() + row * CELL_SIZE;
                const char terrain = game_.getTerrainSymbol(row, col);
                const char tile = game_.getSymbol(row, col);

                fl_color(terrain == '#' ? palette.wall : palette.floor);
                fl_rectf(tileX, tileY, CELL_SIZE - 1, CELL_SIZE - 1);

                if (tile == 'P' || tile == 'E' || tile == 'T' || tile == 'X') {
                    drawSprite(tile, tileX, tileY, palette);
                }

                fl_color(palette.grid);
                fl_rect(tileX, tileY, CELL_SIZE - 1, CELL_SIZE - 1);
            }
        }
    }

    int handle(int event) override {
        if (event == FL_PUSH) {
            take_focus();
            return 1;
        }

        if (event == FL_FOCUS || event == FL_UNFOCUS) {
            return 1;
        }

        if (event == FL_KEYDOWN && moveHandler_) {
            char move = '\0';
            const int key = Fl::event_key();

            if (key == FL_Up || key == 'w' || key == 'W') move = 'w';
            if (key == FL_Left || key == 'a' || key == 'A') move = 'a';
            if (key == FL_Down || key == 's' || key == 'S') move = 's';
            if (key == FL_Right || key == 'd' || key == 'D') move = 'd';

            if (move != '\0') {
                moveHandler_(move);
                return 1;
            }
        }

        return Fl_Widget::handle(event);
    }

private:
    Game& game_;
    int theme_;
    std::function<void(char)> moveHandler_;
};

class GameWindow : public Fl_Double_Window {
public:
    explicit GameWindow(const std::string& mazeFile)
        : Fl_Double_Window(720, 770, "Maze Runner"),
          mazeFile_(mazeFile),
          view_(nullptr),
          modeChoice_(nullptr),
          themeChoice_(nullptr),
          statusBox_(nullptr),
          aiTimerActive_(false) {
        game_.load(mazeFile_);

        modeChoice_ = new Fl_Choice(95, 22, 160, 32, "Mode:");
        modeChoice_->add("Human");
        modeChoice_->add("A* AI");
        modeChoice_->value(0);
        modeChoice_->callback(modeChanged, this);

        Fl_Button* restartButton = new Fl_Button(280, 22, 130, 32, "New game");
        restartButton->callback(restartGame, this);

        themeChoice_ = new Fl_Choice(475, 22, 205, 32, "Theme:");
        themeChoice_->add("Moonlight");
        themeChoice_->add("Forest");
        themeChoice_->add("Sunset");
        themeChoice_->value(0);
        themeChoice_->callback(themeChanged, this);

        view_ = new MazeView(30, 75, game_);
        view_->setMoveHandler([this](char move) { humanMove(move); });

        statusBox_ = new Fl_Box(20, 690, 680, 62, "");
        statusBox_->align(FL_ALIGN_LEFT | FL_ALIGN_INSIDE | FL_ALIGN_WRAP);
        statusBox_->labelsize(14);

        end();
        refresh();
        resizable(nullptr);
    }

    ~GameWindow() override {
        stopAITimer();
    }

private:
    Game game_;
    AI ai_;
    std::string mazeFile_;
    MazeView* view_;
    Fl_Choice* modeChoice_;
    Fl_Choice* themeChoice_;
    Fl_Box* statusBox_;
    bool aiTimerActive_;

    static void modeChanged(Fl_Widget*, void* data) {
        auto* self = static_cast<GameWindow*>(data);
        if (self->isAIMode()) {
            self->scheduleAITick();
        } else {
            self->stopAITimer();
        }
        self->refresh();
    }

    static void restartGame(Fl_Widget*, void* data) {
        static_cast<GameWindow*>(data)->resetGame();
    }

    static void themeChanged(Fl_Widget*, void* data) {
        auto* self = static_cast<GameWindow*>(data);
        self->view_->setTheme(self->themeChoice_->value());
    }

    static void aiTimer(void* data) {
        auto* self = static_cast<GameWindow*>(data);
        self->aiTimerActive_ = false;
        self->aiMove();
    }

    bool isAIMode() const {
        return modeChoice_->value() == 1;
    }

    void humanMove(char move) {
        if (isAIMode() || game_.isOver()) {
            return;
        }

        game_.playTurn(move);
        refresh();
    }

    void aiMove() {
        if (!isAIMode() || game_.isOver()) {
            refresh();
            return;
        }

        const char move = ai_.nextMove(game_);
        if (move == '\0') {
            refresh("AI could not find a route from the current state.");
            return;
        }

        game_.playTurn(move);
        refresh(std::string("AI moved: ") + move);

        if (!game_.isOver()) {
            scheduleAITick();
        }
    }

    void scheduleAITick() {
        if (isAIMode() && !game_.isOver() && !aiTimerActive_) {
            Fl::add_timeout(AI_DELAY_SECONDS, aiTimer, this);
            aiTimerActive_ = true;
        }
    }

    void stopAITimer() {
        if (aiTimerActive_) {
            Fl::remove_timeout(aiTimer, this);
            aiTimerActive_ = false;
        }
    }

    void resetGame() {
        stopAITimer();
        game_ = Game();
        game_.load(mazeFile_);
        refresh("New game started.");
        scheduleAITick();
    }

    void refresh(const std::string& extraMessage = "") {
        view_->redraw();

        std::ostringstream status;
        status << (isAIMode() ? "Mode: A* AI" : "Mode: Human")
               << "    Score: " << game_.getPlayer().getScore()
               << "    Lives: " << game_.getPlayer().getLives()
               << "    Treasures: " << game_.getPlayer().getTreasures()
               << "/" << NUM_TREASURES
               << "    Turns: " << game_.getTurns();

        if (game_.isOver()) {
            status << (game_.hasWon() ? "    You win!" : "    Game over.");
        }

        const std::string gameMessage = game_.getMessage();
        if (!extraMessage.empty()) {
            status << "\n" << extraMessage;
        } else if (!gameMessage.empty()) {
            status << "\n" << gameMessage;
        } else if (!isAIMode() && !game_.isOver()) {
            status << "\nClick the maze, then use WASD or the arrow keys.";
        }

        statusBox_->copy_label(status.str().c_str());
        redraw();
    }
};

} // namespace

int main(int argc, char** argv) {
    const std::string mazeFile = argc > 1 ? argv[1] : "maze.txt";

    try {
        GameWindow window(mazeFile);
        window.show();
        return Fl::run();
    } catch (const std::string& message) {
        fl_alert("Could not load maze: %s", message.c_str());
        return 1;
    }
}
