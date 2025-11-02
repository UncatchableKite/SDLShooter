#ifndef GAME_H
#define GAME_H

#include "Scene.h"
class Game 
{
public:
    static Game& getInstance(){
        static Game instance;
        return instance;
    };
    ~Game();
    void run();
    void init();
    void clean();
    void changeScene(Scene *scene);

    void update();
    void render();
    void handleEvent(SDL_Event *event);

    SDL_Window* getWindow()
    {
        return window;
    };
    SDL_Renderer* getRenderer()
    {
        return renderer;
    }
    int getWindowWidth() { return windowWidth; }
    int getWindowHeight() { return windowHeight; }
private:
    Game();
    //删除拷贝与复制构造函数
    Game(const Game& other) = delete;
    Game& operator=(const Game& other) = delete;
    bool isRunning = true;
    Scene *currentScene = nullptr;
    SDL_Window *window = nullptr;
    SDL_Renderer *renderer = nullptr;
    int windowWidth = 300;
    int windowHeight = 400;
};
# endif