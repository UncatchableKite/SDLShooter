# include <iostream>
# include <SDL.h>
# include <SDL_image.h>
# include <SDL_mixer.h>
# include <filesystem>
# include <SDL_ttf.h>

int main(int argc, char *argv[])
{
    // SDL初始化
    if (SDL_Init(SDL_INIT_VIDEO) < 0)
    {
        std::cout << "SDL init failed" << std::endl;
        return 1;
    }
    // SDL_image初始化
    if ((IMG_Init(IMG_INIT_PNG | IMG_INIT_JPG)) != (IMG_INIT_PNG | IMG_INIT_JPG))
    {
        std::cout << "SDL_image init failed" << std::endl;
        return 1;
    }
    // SDL_mixer初始化
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0)
    {
        std::cout << "SDL_mixer init failed" << std::endl;
        return 1;
    }
    // SDL_ttf  初始化
    if (TTF_Init() < 0)
    {
        std::cout << "SDL_ttf init failed" << std::endl;
        return 1;
    }
    // create window
    SDL_Window *window = SDL_CreateWindow("Hello world", 100, 100, 600, 400, SDL_WINDOW_SHOWN);
    // create renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    // create texture
    SDL_Texture *texture = IMG_LoadTexture(renderer, "assets/image/bg.png");
    // create music
    Mix_Music *music = Mix_LoadMUS("assets/music/03_Racing_Through_Asteroids_Loop.ogg");
    // play music
    Mix_PlayMusic(music, -1);
    // create font
    TTF_Font *font = TTF_OpenFont("assets/font/VonwaonBitmap-12px.ttf", 24);
    // create text
    SDL_Color color = {255, 255, 255, 255};
    SDL_Surface *surface = TTF_RenderUTF8_Solid(font, "Hello world 你好世界", color);
    SDL_Texture *textTexture = SDL_CreateTextureFromSurface(renderer, surface);
    
    // render loop
    while (true)
    {
        SDL_Event event;
        if (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                break;
            }
        }
        // clear screen
        SDL_RenderClear(renderer);
        // draw a red rectangle
        SDL_Rect rect = {10, 10, 20, 20};
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &rect);
        
        // draw texture
        SDL_Rect dstrect = {100, 100, 200, 200};
        SDL_RenderCopy(renderer, texture, NULL, &dstrect);
        // draw text
        SDL_Rect textrect = {300, 300, surface->w, surface->h};
        SDL_RenderCopy(renderer, textTexture, NULL, &textrect);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        //  update screen
        SDL_RenderPresent(renderer);
        
    }
    // destroy texture
    SDL_DestroyTexture(texture);
    // destroy Image
    IMG_Quit();
    // destroy music
    Mix_HaltMusic();
    Mix_FreeMusic(music);
    Mix_CloseAudio();
    Mix_Quit();
    // destroy font
    SDL_DestroyTexture(texture);
    SDL_FreeSurface(surface);
    TTF_CloseFont(font);
    TTF_Quit();
    // clean up
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
