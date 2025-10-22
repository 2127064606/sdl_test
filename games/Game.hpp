#ifndef GAME_HPP
#define GAME_HPP
#include <SDL3/SDL.h>
#define SDL_TICKS_PASSED(A, B)  ((Sint64)(B) - (Sint64)(A) <= 0)
#define thickness 10.0f

struct Vector2{
    float x;
    float y;
};

class Game{
public:
    Game();
    bool init();
    void run_loop();
    void shutdown();
private:
    void process_input();
    void update();
    void generate_output();
    SDL_Window* window;
    SDL_Renderer* render;
    bool is_running;
    Uint64 tick_count;
    Vector2 paddle_pos;
    Vector2 ball_pos;
    int paddle_dir;
    Vector2 ball_vel{300.0f, 300.0f};
};



#endif
