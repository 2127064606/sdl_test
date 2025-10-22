#include "Game.hpp"

Game::Game() : window(nullptr), is_running(false){

}


bool Game::init(){
    if(SDL_Init(SDL_INIT_AUDIO) < 0){
        SDL_Log("SDL_Init failed: %s", SDL_GetError());
        return false;
    }
    if(!window){
        window = SDL_CreateWindow("SDL Game",1024,768,0);
        if(!window){
            SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
            return false;
        }
    }
    render = SDL_CreateRenderer(window, NULL);
    if(!render){
        SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
        return false;
    }
    is_running = true;
    tick_count = SDL_GetTicks();
    paddle_pos.x = thickness;
    paddle_pos.y = 768 / 2 - 100 / 2;
    ball_pos.x = 1024 / 2 - thickness / 2;
    ball_pos.y = 768 / 2 - thickness / 2;
    return true;
}

void Game::run_loop(){
    while(is_running){
        process_input();
        update();
        generate_output();
    }
}

void Game::shutdown(){
    if(window){
        SDL_DestroyWindow(window);
        if(render){
            SDL_DestroyRenderer(render);
        }
    }
    SDL_Quit();
}

void Game::process_input(){
    SDL_Event event;
    //有事件则处理
    while(SDL_PollEvent(&event)){
        switch(event.type){
            case SDL_EVENT_QUIT:
                is_running = false;
                break;
            default:
                break;
        }
        const bool* state = SDL_GetKeyboardState(NULL);
        if(state[SDL_SCANCODE_ESCAPE]){
            is_running = false;
        }
        paddle_dir = 0;
        if(state[SDL_SCANCODE_W]){
            paddle_dir = -1;
        }
        if(state[SDL_SCANCODE_S]){
            paddle_dir = 1;
        }
    }
}

void Game::update(){
    while(!SDL_TICKS_PASSED(SDL_GetTicks(), tick_count + 16));
    float delta_time = (SDL_GetTicks() - tick_count) / 1000.0f;
    tick_count = SDL_GetTicks();
    if(delta_time > 0.02f){
        delta_time = 0.02f;
    }
    if(paddle_dir != 0){
        paddle_pos.y += paddle_dir * 300.0f * delta_time;
        if(paddle_pos.y < thickness){
            paddle_pos.y = thickness;
        }
        else if(paddle_pos.y > 768- 100- thickness){
            paddle_pos.y = 768 - 100 - thickness;
        }
    }
    ball_pos.x += ball_vel.x * delta_time;
    ball_pos.y += ball_vel.y * delta_time;
   if(ball_pos.y < thickness || ball_pos.y > 768 - thickness){
        ball_vel.y *= -1;
   }
   if(ball_pos.x > 1024 - thickness || (ball_pos.y > paddle_pos.y && ball_pos.y < paddle_pos.y + 100 && ball_pos.x <= paddle_pos.x + thickness && ball_pos.x > paddle_pos.x + thickness / 2)){
        ball_vel.x *= -1;
   }
}

void Game::generate_output(){
    SDL_SetRenderDrawColor(render, 0, 0, 255, 255);
    SDL_RenderClear(render);
    SDL_FRect wall{0, 0, 1024, thickness};
    SDL_FRect wall1{1024 - thickness, 0, thickness, 768};
    SDL_FRect wall2{0, 768 - thickness, 1024, thickness};
    SDL_FRect paddle{paddle_pos.x, paddle_pos.y, thickness, 100};
    SDL_FRect ball{ball_pos.x, ball_pos.y, thickness, thickness};
    SDL_SetRenderDrawColor(render, 255, 255, 255, 255);
    SDL_RenderFillRect(render, &wall);
    SDL_RenderFillRect(render, &wall1);
    SDL_RenderFillRect(render, &wall2);
    //paddle红色
    SDL_SetRenderDrawColor(render, 255, 0, 0, 255);
    SDL_RenderFillRect(render, &paddle);
    //ball黄色
    SDL_SetRenderDrawColor(render, 255, 255, 0, 255);
    SDL_RenderFillRect(render, &ball);
    SDL_RenderPresent(render);
}