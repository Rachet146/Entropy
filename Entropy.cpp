#include "Engine.h"
#define WIDTH 400
#define HEIGHT 480

std::random_device rd;
std::mt19937 gen(rd());
std::uniform_int_distribution<> distrib(-1, 1);

class Tile
{
    public:
    Rectangle outsideRect;
    Rectangle insideRect;
    Vector2 position;
    Vector2 size;

    bool solid;

    Tile(SDL_Renderer* renderer, Vector2 position, Vector2 size, bool solid)
        : outsideRect(renderer, SDL_Color{255, 255, 255, 255}, position, size),
          insideRect(renderer, SDL_Color{0, 0, 0, 255}, position, size),
          position(position), size(size), solid(solid)
    {
        outsideRect.SetFilled(false);
        insideRect.SetFilled(true);
    }
    void UpdateRects()
    {
        if(solid)
        {
            insideRect.SetColor(SDL_Color{255, 255, 255, 255});
        }
        else
        {
            insideRect.SetColor(SDL_Color{0, 0, 0, 255});
        }
        insideRect.Draw();
        outsideRect.Draw();
    }
};
class Grid
{
    public:
    int tilesize = 40;
    int layout[10][8] = 
    {
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0},
        {0,0,0,0,0,0,0,0}
    };
    std::vector<Tile> tiles;

    Grid()
    {
        
    }

    void DrawGrid(SDL_Renderer* renderer)
    {
        //Se que hay una forma mas optima pero bueno, lo importante es que funciona 
        tiles.clear();
        for(int j = 0; j < 10;j++)
        {
            for(int i = 0; i < 8; i++)
            {
                int currenttile = layout[j][i];
                switch (currenttile)
                {
                    case 0:
                        tiles.emplace_back(renderer, Vector2(40+ i*tilesize,40+ j*tilesize),
                                                                        Vector2(tilesize, tilesize), false);
                        break;
                    case 1:
                        tiles.emplace_back(renderer, Vector2(40+ i*tilesize,40+ j*tilesize),
                                                                        Vector2(tilesize, tilesize), true);
                        break;
                }
                
            }
        }
        for(int e = 0; e < 10; e++)
        {
            bool full = true;
            for(int i = 0; i <8; i++)
            {
                if(layout[e][i] == 0)
                {
                    full = false;
                    break;
                }
            }
            if(full)
            {
                for(int row = e; row > 0; row--)
                {
                    for(int col = 0; col < 8; col++)
                    {
                        layout[row][col] = layout[row-1][col];
                    }
                }

                for(int col = 0; col < 8; col++)
                {
                    layout[0][col] = 0;
                }
            }
           
        }
    }

    void Drawtiles()
    {
        for(auto& t : tiles)
        {
            t.UpdateRects();
        }
    }
};

class Block
{
    public:
    int GridPosition[2] = {4, 0};
    float Movetime = 0.0f;
    bool placed = false;
    bool CantMoveright = false;
    bool CantMoveleft = false;
    int RandomMove = 0;

    float timer = 0.1f;
    float time = 0.1f;
    Block()
    {
        timer = time;
    }

    void UpdateBlock(Grid& grid, float dt, Input& input)
    {
        if(grid.layout[GridPosition[1]][GridPosition[0]] == 1)
        {
            grid = Grid();
            return;
        }
        timer -= dt;
        if(timer <0)
        {
            timer = time;
            RandomMove = distrib(gen);
        }
        if(GridPosition[1] < 9 && grid.layout[GridPosition[1] + 1][GridPosition[0]] == 0 && !placed)
        {
            Movetime = Movetime + dt*8;
            if(Movetime > 1)
            {
                GridPosition[1] += 1;
                Movetime = 0;
            }
            if(RandomMove == 1)
            {
                if (GridPosition[0] < 7 && grid.layout[GridPosition[1]][GridPosition[0] + 1] == 0)
                {
                    GridPosition[0]++;
                }
                else
                {
                    CantMoveright = true;
                }
                CantMoveleft = false;
            }
            if(RandomMove == -1 && GridPosition[0] > 0 && grid.layout[GridPosition[1]][GridPosition[0] - 1] == 0)
            {
                if(!CantMoveleft)
                {
                    GridPosition[0]--;
                }
                else
                {
                    CantMoveleft = true;
                }
                CantMoveright = false;
            }
            //Dibujar esto asi ha sido una genialidad porque como al final el check es si es 1 pues todo bien, bua que listo soy
            grid.tiles[8*GridPosition[1] + GridPosition[0]].solid = true;
            RandomMove = 0.0f;
        }
        else
        {
            placed = true;
            grid.layout[GridPosition[1]][GridPosition[0]] = 1;
        }

    }


};


class Tempo
{
public:
    float elapsedTime = 0.0f;
    Label label;

    Tempo(SDL_Renderer* renderer, TTF_Font* font): label(renderer, font, SDL_Color{255,255,255,255}, Vector2(154,0))
    {

    }

    void UpdateTime(float dt)
    {
        elapsedTime += dt;

        int totalSeconds = static_cast<int>(elapsedTime);

        int hours = totalSeconds / 3600;
        int minutes = (totalSeconds / 60) % 60;
        int seconds = totalSeconds % 60;

        std::string timeText =(hours < 10 ? "0" : "") + std::to_string(hours) + ":" +
                                (minutes < 10 ? "0" : "") + std::to_string(minutes) + ":" +
                                (seconds < 10 ? "0" : "") + std::to_string(seconds);

        label.SetText(timeText);
        label.Draw();
    }
};
int main()
{
    Window window = Window("Entropy", WIDTH, HEIGHT);
    if (!window.IsValid()) return 1;
    TTF_Font* font = TTF_OpenFont("C:/Windows/Fonts/arial.ttf", 24); //se puede cambiar a cualquier direccion de fuente que tengas 
    if (!font)
    {
        SDL_Log("Fuente: %s", SDL_GetError());
        return 1;
    }
    Grid grid;
    Timer timer(60);
    Input input;
    Block block;
    Tempo tempo = Tempo(window.GetRenderer(), font);
    while(true)
    {
        float dt = timer.Tick();
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
            {
                return 0;
            }
        }

        if(block.placed)
        {
            block = Block();

            block.placed = false;
        }
        input.Update();
        window.Clear(SDL_Color{0, 0, 0, 255});
        grid.DrawGrid(window.GetRenderer());
        block.UpdateBlock(grid, dt, input);
        grid.Drawtiles();
        tempo.UpdateTime(dt);
        window.Present();
        timer.Wait();
    }

    return 0;
}
