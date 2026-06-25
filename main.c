
#include <time.h>
#include <stdbool.h>
#include <SDL.h>
#include <SDL_gfxPrimitives.h>

Uint32 mytimer(Uint32 ms, void *param) {
    SDL_Event ev;
    ev.type = SDL_USEREVENT;
    SDL_PushEvent(&ev);
    return ms;   /* wait this long till next call */
}

int main(int argc, char *argv[])
{
    srand (time(NULL));
    enum { WIDTH = 800, HEIGHT = 600};

    struct Cube
    {
        float x, y, r, xSpeed, ySpeed;
    } player;

    struct Tile
    {
        int x, y, type;
    }tiles[256];

    int jumpPress = 0;
    int canJump = 0;
    int tileCount;

    int playerXDraw = WIDTH/3;
    int playerYDraw = 6*HEIGHT/10;
    SDL_Event event;
    SDL_Surface *screen;

    /* init SDL and open a window */
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER);
    screen = SDL_SetVideoMode(WIDTH, HEIGHT, 0, SDL_ANYFORMAT);
    /* adding a timer for 20 ms; 1000 ms / 20 ms -> 50 fps */
    SDL_WM_SetCaption("Cube Dash", "Cube Dash");
    SDL_TimerID id = SDL_AddTimer(20, mytimer, NULL);

    /* initialization*/
    if(true) {
        player.x = 0;
        player.y = 0;
        player.r = 0;
        player.xSpeed = 5;
        player.ySpeed = 0;
        for (int i = 0; i < 256; i++)
        {
            printf("%d\n", tiles[i].x);
            tiles[i].y = 1;
            tiles[i].x = i*2;
        }
    }
    /* usual event loop */
    /* adding a timer for 20 ms; 1000 ms / 20 ms -> 50 fps */

    bool gameLoop = true;
    while (gameLoop)
    {
        SDL_WaitEvent(&event);
        switch (event.type)
        {
            case SDL_KEYDOWN:
                jumpPress = 1;
                break;
            case SDL_KEYUP:
                jumpPress = 0;
                break;
            case SDL_USEREVENT:
                //physics
                if(player.y <= 0)
                {
                    player.ySpeed = 0;
                    player.y = 0;
                    canJump = 1;
                }
                else player.ySpeed -= 0.5;
                if(canJump == 1 && jumpPress == 1)
                {
                    canJump = 0;
                    player.ySpeed = 10;
                }
                if((player.y > 0) || (player.y == 0 && player.ySpeed > 0)) player.y += player.ySpeed;
                player.x += player.xSpeed;
                //draw
                boxColor(screen, 0, 0, WIDTH, HEIGHT, 0x000000FF);
                boxColor(screen, 0, playerYDraw + player.y, WIDTH, HEIGHT, 0x999999FF);
                boxColor(screen, playerXDraw, playerYDraw, playerXDraw-50, playerYDraw-50, 0xFFFFFFFF);

                for (int i = 0; i < 256; i++)
                {
                    boxColor(screen, playerXDraw+tiles[i].x*50-player.x, playerYDraw-tiles[i].y*50+player.y, playerXDraw-50+tiles[i].x*50-player.x, playerYDraw-50-tiles[i].y*50+player.y, 0xFF0000FF);
                }

                char textBuffer[16];
                sprintf(textBuffer, "Speed: %f", player.ySpeed);
                stringColor(screen, 0, 0, textBuffer, 0xFFFFFFFF);
                sprintf(textBuffer, "X: %f", player.x);
                stringColor(screen, 0, 10, textBuffer, 0xFFFFFFFF);
                sprintf(textBuffer, "Y: %f", player.y);
                stringColor(screen, 0, 20, textBuffer, 0xFFFFFFFF);
                break;
            case SDL_QUIT:
                gameLoop = false;
                break;
        }
        SDL_Flip(screen);
    }
    /* delete mytimer */
    SDL_RemoveTimer(id);
    SDL_Quit();
    return 0;
}
