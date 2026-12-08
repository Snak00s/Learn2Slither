#include "Engine/Engine.hpp"

Engine::Engine(void) : _running(false), _mouse_state({0, 0}), _display_vec({{"Default", std::make_shared<Display>("Default", (SDL_Color){0, 0, 0, 0}, [](Display &dis){(void)dis;})}}),
	_current_display(this->_display_vec["Default"])
{
	if (SDL_Init(SDL_INIT_VIDEO) != 0)
	{
		std::cerr << "SDL_Init : " << SDL_GetError() << std::endl;
		throw std::runtime_error("");
	}

	if (TTF_Init() != 0)
	{
		std::cerr << "TTF_Init : " << TTF_GetError() << std::endl;
		throw std::runtime_error("");
	}

	int n = SDL_GetNumRenderDrivers();
	for (int i = 0; i < n; i++)
	{
		SDL_RendererInfo	openInfo;
		SDL_GetRenderDriverInfo(i, &openInfo);
		std::string name(openInfo.name);
		// std::cout << name << ' ' << openInfo.max_texture_width << ' ' << openInfo.max_texture_height << std::endl;
		// for (Uint32 i = 0; i < openInfo.num_texture_formats; i++)
		// {
		// 	std::cout << openInfo.texture_formats[i] << std::endl;
		// }
		if (name == "opengles2")
		{
			n = i;
			break;
		}
	}

	if (SDL_GetDesktopDisplayMode(0, &this->_display_config) != 0)
	{
		std::cerr << "Display : " << SDL_GetError() << std::endl;
		throw std::runtime_error("");
	}

	this->_displayWidth = this->_display_config.w / 2;
	this->_displayHeight = this->_display_config.h / 2;

	this->_win = SDL_CreateWindow(
		"Learn2Slither",
		SDL_WINDOWPOS_CENTERED,
		SDL_WINDOWPOS_CENTERED,
		this->_displayWidth, this->_displayHeight,
		SDL_WINDOW_SHOWN
	);
	if (!this->_win)
	{
		std::cerr << "Window : " << SDL_GetError() << std::endl;
		TTF_Quit();
		SDL_Quit();
		throw std::runtime_error("");
	}

	this->_renderer = SDL_CreateRenderer(this->_win, n, SDL_RENDERER_ACCELERATED);
	if (!this->_renderer) {
		std::cerr << "Render :" << SDL_GetError() << std::endl;
		TTF_Quit();
		SDL_DestroyWindow(this->_win);
		SDL_Quit();
		throw std::runtime_error("");
	}
	SDL_EventState(SDL_KEYDOWN, SDL_ENABLE);
	SDL_EventState(SDL_KEYUP, SDL_ENABLE);
	this->_font = TTF_OpenFont("ttf_font/04B_03__.TTF", 32);
	if (this->_font == NULL) {
		std::cerr << "TTF_Font :" << TTF_GetError() << std::endl;
		TTF_Quit();
		SDL_DestroyRenderer(this->_renderer);
		SDL_DestroyWindow(this->_win);
		SDL_Quit();
		throw std::runtime_error("");
	}
	this->_createAtlas();
}

int		Engine::start(void)
{
	this->_running = true;
	while(this->_running == true)
	{
		if (this->_temp_current_display_name.empty() == false)
			this->setCurrentDisplay(this->_temp_current_display_name);
		this->event();
		this->displayAction();
		this->renderClear();
		this->render();
	}
	return (1);
}

void	Engine::quit(void)
{
	this->_running = false;
}

void	Engine::_createAtlas(void)
{
	TTF_Font *font = this->_font;
	SDL_Surface *surf = SDL_CreateRGBSurfaceWithFormat(0, 512, 512, 32, SDL_PIXELFORMAT_RGBA32);
	if (!surf)
		throw Error::CreationError("SDL_Surface : \'surf\'");
	(void)surf;

	int x = 0;
	int y = 0;
	int height = 0;

	for (int c = 32; c < 127; c++)
	{
		SDL_Surface *c_surf = TTF_RenderGlyph_Blended(font, c, WHITE_COLOR);
		if (!c_surf)
			throw Error::CreationError("SDL_Surface : \'c_surf\'" + c);
		if (x + c_surf->w > surf->w)
		{
			x = 0;
			y += height + 1;
			height = 0;
		}

		SDL_SetSurfaceBlendMode(c_surf, SDL_BLENDMODE_NONE);
		SDL_Rect dst = {x, y, c_surf->w, c_surf->h};
		SDL_BlitSurface(c_surf, NULL, surf, &dst);

		int advance;
        TTF_GlyphMetrics(font, c, NULL, NULL, NULL, NULL, &advance);
		this->_glyph_map.try_emplace((uint8_t)c, dst, advance);

		if (c_surf->h > height)
			height = c_surf->h;


		x += c_surf->w + 1;
		SDL_FreeSurface(c_surf);
	}
	this->_atlas_texture = SDL_CreateTextureFromSurface(this->_renderer, surf);
	if (!this->_atlas_texture)
		throw Error::CreationError("SDL_Texture : \'_atlas_texture\'");
	SDL_FreeSurface(surf);

	return ;
}

SDL_Texture	*Engine::_loadTexture(std::string path, int &imgW, int &imgH)
{

	//we firs need to load the image into a surface
	SDL_Surface *image = SDL_LoadBMP(path.c_str());
	if (!image)
	{
		std::string	error = "Image " + path + " load failed ! SDL_Error: " + SDL_GetError();
		throw std::runtime_error(error);
	}

	//convert it into texture
	SDL_Texture *texture = SDL_CreateTextureFromSurface(this->_renderer, image);
	if (!texture)
	{
		SDL_FreeSurface(image);
		std::string error = "Texture " + path + " conversion failed ! SDL_Error:" + SDL_GetError();
		throw std::runtime_error(error);
	}

	imgW = image->w;
	imgH = image->h;

	//dont need surface anymore after conversion
	SDL_FreeSurface(image);
	return (texture);
}

Engine::~Engine()
{
	SDL_DestroyTexture(this->_atlas_texture);
	TTF_CloseFont(this->_font);
	TTF_Quit();
	SDL_DestroyRenderer(this->_renderer);
	SDL_DestroyWindow(this->_win);
	SDL_Quit();
	return ;
}

std::shared_ptr<Display>	Engine::addDisplay(std::string const name, SDL_Color const background_color, std::function<void(Display &)> displayCreationFunction)
{
	auto new_display_pair = this->_display_vec.try_emplace(name, std::make_shared<Display>(name, background_color, displayCreationFunction));
	if (new_display_pair.second == false)
		throw Error::CreationError(name);
	return (new_display_pair.first->second);
}

int	Engine::event(void)
{
	this->_inputs_state.updateMousePos();
	this->_inputs_state.resetInputs(false);
	while (SDL_PollEvent(&this->_event))
	{
		switch (this->_event.type)
		{
			case SDL_QUIT:
				this->_running = false;
				break;
			case SDL_KEYDOWN:
				this->_inputs_state.keyInputsDown(this->_event.key.keysym.sym);
				break;
			case SDL_KEYUP:
				this->_inputs_state.keyInputsUp(this->_event.key.keysym.sym);
				break;
			case SDL_MOUSEBUTTONDOWN:
				this->_inputs_state.mouseInputsDown(this->_event.button.button);
				break;
			case SDL_MOUSEBUTTONUP:
				this->_inputs_state.mouseInputsUp(this->_event.button.button);
				break;
			case SDL_MOUSEWHEEL:
				this->_inputs_state.mouseWheelInputs(this->_event.wheel.y);
				break;

			default:
				break;
		}
	}
	return (1);
}

int	Engine::displayAction(void)
{
	this->_current_display->generalAction(this->_inputs_state);
	return (1);
}

int		Engine::renderClear(void)
{
	return (SDL_RenderClear(this->_renderer));
}

void	Engine::render(void)
{
	this->_current_display->render(this->_renderer);
}

void	Engine::setCurrentDisplay(std::string const name)
{
	this->_current_display->unloadDisplay();
	if (this->_display_vec.find(name) == this->_display_vec.end())
		throw Error::NotFoundedError("Engine::setCurrentDisplay : " + name);
	this->_current_display = this->_display_vec[name];
	this->_current_display->loadDisplay();
	this->_temp_current_display_name.clear();
	return ;
}

void	Engine::prepareDisplayChange(std::string const name)
{
	if (this->_display_vec.find(name) == this->_display_vec.end())
		throw Error::NotFoundedError("Engine::setCurrentDisplay : " + name);
	this->_temp_current_display_name = name;
}

std::shared_ptr<Display>	Engine::getCurrentDisplay(void) { return this->_current_display; }

SDL_Window		*Engine::getWindow(void) { return this->_win; }
SDL_Renderer	*Engine::getRenderer(void) { return this->_renderer; }
SDL_Event		&Engine::getEvent(void) { return this->_event; }

int				Engine::getDisplayWidth(void) { return this->_displayWidth; }
int				Engine::getDisplayHeight(void) { return this->_displayHeight; }
TTF_Font		*Engine::getFont(void) { return this->_font; }
InputsState const			&Engine::getInputState(void) const
{
	return this->_inputs_state;
}

std::unordered_map<uint8_t, Glyph> const	&Engine::getGlyphMap(void) const
{
	return this->_glyph_map;
}

SDL_Texture	*Engine::getAtlasText(void)
{
	return this->_atlas_texture;
}