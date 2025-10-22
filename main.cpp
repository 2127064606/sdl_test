#include "games/Game.hpp"



int main(int argc, char* argv[]){
   Game game;
   if(!game.init())return -1;
   game.run_loop();
   game.shutdown();
   return 0;
}