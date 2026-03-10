#include <SDL.h>
#include <iostream>

int main()
{
	int mouse_x = 0;
	int mouse_y = 0;
	int global_x = 0;
	int global_y = 0;
	int zoom = 1;

	bool mapon = false;

	SDL_Init(SDL_INIT_VIDEO);
	
	SDL_Window * window = SDL_CreateWindow(
	"My first SDL",
	0, 0, 800, 600,
	!SDL_WINDOW_RESIZABLE);

	std::cout << "SDL_Window * window was created successfully." << std::endl;

	SDL_Renderer * renderer = SDL_CreateRenderer(window, -1, 0);
	
	std::cout << "SDL_Renderer * renderer was created successfully." << std::endl;

	const unsigned int size = 16;
	//map
	int map[size][size];
	SDL_Rect* rect_arr[size][size];

	for(int y = 0; y < size; y++)
	{
		for(int x = 0; x < size; x++)
		{
			map[y][x] = (x+y)%2;
		}
	}
	for(int y = 0; y < size; y++)
	{
		for(int x = 0; x < size; x++)
		{
			rect_arr[y][x] = new SDL_Rect{x*20, y*20, 20, 20};
		}
	}

	bool running = true;
	SDL_Event e;
	SDL_Rect * rect = new SDL_Rect{0, 0, 256, 256};
	while(running)
	{
		while(SDL_PollEvent(&e) != 0)
		{
			if(e.type == SDL_QUIT)
			{
				SDL_DestroyWindow(window);
				SDL_Quit();
				running = false;
				delete rect;
				return 0;
			}
			switch(e.key.keysym.sym)
			{
			case SDLK_UP:
				global_y += 20*zoom;
				break;
			case SDLK_DOWN:
				global_y -= 20*zoom;
				break;
			case SDLK_LEFT:
				global_x += 20*zoom;
				break;
			case SDLK_RIGHT:
				global_x -= 20*zoom;
				break;
			case SDLK_z:
				zoom++;
				break;
			case SDLK_x:
				if(zoom > 1)zoom--;
				break;
			case SDLK_f:
				zoom = 1;
				global_x = 0;
				global_y = 0;
				break;
			case SDLK_m:
				mapon=(mapon ? false : true);
				break;
			}
		}
		SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
		SDL_RenderClear(renderer);
		for(int y = 0; y < size; y++)
		{
			for(int x = 0; x < size; x++)
			{
				if(map[y][x] == 0) SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
				if(map[y][x] == 1) SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
				SDL_Rect draw_rect = {
					static_cast<int>(rect_arr[y][x]->x * zoom + global_x),
					static_cast<int>(rect_arr[y][x]->y * zoom + global_y),
   					static_cast<int>(rect_arr[y][x]->w * zoom),
    					static_cast<int>(rect_arr[y][x]->h * zoom)
				};
				SDL_RenderFillRect(renderer, &draw_rect);
			}
		}
		//minimap
		if(mapon)
		{
			SDL_SetRenderDrawColor(renderer, 80, 40, 50, 255);
			SDL_Rect map_rect = {
				.x = 800-(size*8) - 5, //размер карты динамичен, так как размер карты является степенью 2
				.y = 0,
				.w = size*8+5,
				.h = size*8+5
			};
			SDL_RenderFillRect(renderer, &map_rect);
			for(int y = 0; y < size; y++)
			{
				for(int x = 0; x < size; x++)
				{
					if(map[y][x] == 0) SDL_SetRenderDrawColor(renderer, 0, 200, 0, 255);
					if(map[y][x] == 1) SDL_SetRenderDrawColor(renderer, 0, 0, 200, 255);
					SDL_Rect draw_rect = {
						static_cast<int>((x*8)+(800-(size*8))),
						static_cast<int>(y*8),
   						static_cast<int>(8),
    						static_cast<int>(8)
					};
					SDL_RenderFillRect(renderer, &draw_rect);
				}
			}
		}
		/*
		SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
		SDL_RenderDrawLine(renderer, 0, 0, x, y);

		SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
		SDL_RenderDrawLine(renderer, 100, 0, x, y);

		SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
		SDL_RenderDrawLine(renderer, 200, 0, x, y);
		*/
		SDL_RenderPresent(renderer);
		//SDL_GetMouseState(&x, &y);
	}
}
