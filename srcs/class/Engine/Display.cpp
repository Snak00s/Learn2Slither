#include "Engine/Display.hpp"

Display::Display(std::string const name, SDL_Color const background_color, std::function<void(Display &)> displayCreationFunction) : _name(name), _displayCreation(displayCreationFunction)
{
	this->_background_color.a = background_color.a;
	this->_background_color.r = background_color.r;
	this->_background_color.g = background_color.g;
	this->_background_color.b = background_color.b;

	return ;
}

Display::~Display()
{
	return ;
}

void	Display::addButton(std::string const name, SDL_Renderer *renderer,
	std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
	SDL_Rect const button_shape, SDL_Color const background_color,
	std::function<void(Button &)> onclickFunc, std::function<void(Button &)> mouseoverFunc)
{
	this->_button_vec.try_emplace(name, name, renderer, button_text, text_color, text_font, button_shape, background_color, onclickFunc, mouseoverFunc);
	return ;
}

void	Display::addText(const int text_key, SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect text_rect, const float scale)
{
	this->_text_vec.try_emplace(text_key, renderer, button_text, text_color, text_font, text_rect, scale);
}

// void	Display::addHud(std::string const hud_key, SDL_Renderer *renderer, SDL_Rect const hud_rect, SDL_Color const hud_color,
// 			std::function<void()> clickFunc,std::function<void()> wheelFunc, std::function<void()> mouseoverFunc)
// {
// 	(void)renderer;
// 	this->_hud_vec.try_emplace(hud_key, hud_rect, hud_color, clickFunc, wheelFunc, mouseoverFunc);
// }

void	Display::addHud(std::string const hud_key, SDL_Renderer *renderer, SDL_Rect const hud_rect, SDL_Color const hud_color,
			std::function<void(Hud &)> clickFunc,std::function<void(Hud &)> wheelFunc, std::function<void(Hud &)> mouseoverFunc,
			std::function<void(Hud &)> hudCreationFunction)
{
	(void)renderer;
	this->_hud_vec.try_emplace(hud_key, hud_rect, hud_color, clickFunc, wheelFunc, mouseoverFunc, hudCreationFunction);
}

void	Display::render(SDL_Renderer *renderer)
{
	for (auto &button : this->_button_vec)
		button.second.render(renderer);
	for (auto &text : this->_text_vec)
		text.second.render(renderer);
	for (auto &hud : this->_hud_vec)
		hud.second.render(renderer);
	SDL_SetRenderDrawColor(renderer, this->_background_color.r,
									this->_background_color.g,
									this->_background_color.b,
									this->_background_color.a);
	SDL_RenderPresent(renderer);
}

void	Display::generalAction(InputsState &inputs_state)
{
	SDL_Point const &mouse_pos = inputs_state.mouse_pos();

	auto but = std::find_if(this->_button_vec.begin(), this->_button_vec.end(),
	[mouse_pos](auto &b){ return SDL_PointInRect(&mouse_pos, b.second.getRect()) == SDL_TRUE; });
	if (but != this->_button_vec.end())
	{
		but->second.mouseOver();
		if (inputs_state.left_click(false))
			but->second.click();
	}

	auto hud = std::find_if(this->_hud_vec.begin(), this->_hud_vec.end(),
	[mouse_pos](auto &h){ return SDL_PointInRect(&mouse_pos, h.second.getRect()) == SDL_TRUE; });
	if (hud != this->_hud_vec.end())
	{
		hud->second.generalAction(inputs_state);
	}
}

void	Display::loadDisplay(void)
{
	this->_displayCreation(*this);
	for (auto &hud : this->_hud_vec)
		hud.second.loadHud();
}

void	Display::unloadDisplay(void)
{
	this->_text_vec.clear();
	this->_button_vec.clear();
	for (auto &hud : this->_hud_vec)
		hud.second.unloadHud();
	this->_hud_vec.clear();
}

std::string const Display::getName(void)
{
	return this->_name;
}