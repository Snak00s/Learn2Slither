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

Button	&Display::addButton(std::string const name, SDL_Renderer *renderer,
	std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
	SDL_Rect const button_shape, SDL_Color const background_color,
	std::function<void(Button &)> action)
{
	auto but = this->_button_vec.try_emplace(name, name, renderer, button_text, text_color, text_font, button_shape, background_color, action);

	if (but.second == false)
		throw Error::CreationError("Display::addButton, key was" + name);
	return but.first->second;
}

Text	&Display::addText(const int text_key, SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect text_rect, const float scale, TEXT_POS pos_in_rect)
{
	auto text = this->_text_vec.try_emplace(text_key, renderer, button_text, text_color, text_font, text_rect, scale, pos_in_rect);

	if (text.second == false)
		throw Error::CreationError("Display::addText, key was " + std::to_string(text_key));
	return text.first->second;
}

Hud		&Display::addHud(std::string const hud_key, SDL_Renderer *renderer, SDL_Rect const hud_rect, SDL_Color const outline_color, SDL_Color const back_color,
			std::function<void(Hud &)> clickFunc,std::function<void(Hud &)> wheelFunc, std::function<void(Hud &)> mouseoverFunc,
			std::function<void(Hud &)> hudCreationFunction)
{
	(void)renderer;
	auto hud = this->_hud_vec.try_emplace(hud_key, hud_rect, outline_color, back_color, clickFunc, wheelFunc, mouseoverFunc, hudCreationFunction);

	if (hud.second == false)
		throw Error::CreationError("Display::addHud, key was " + hud_key);
	return hud.first->second;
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
	for (auto &but : this->_button_vec)
	{
		if (SDL_PointInRect(&mouse_pos, but.second.getRectP()) == SDL_TRUE)
		{
			but.second.action();
		}
	}

	auto hud = std::find_if(this->_hud_vec.begin(), this->_hud_vec.end(),
	[mouse_pos](auto &h){ return SDL_PointInRect(&mouse_pos, h.second.getRectP()) == SDL_TRUE; });
	if (hud != this->_hud_vec.end())
	{
		hud->second.generalAction(inputs_state);
	}
}

void	Display::loadDisplay(void)
{
	std::cout << "NOT LOADED" << std::endl;
	this->_displayCreation(*this);
	for (auto &hud : this->_hud_vec)
		hud.second.loadHud();
	std::cout << "LOADED" << std::endl;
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

Hud	&Display::getHud(std::string const name)
{
	auto hud = this->_hud_vec.find(name);
	if (hud == this->_hud_vec.end())
		throw std::runtime_error("iiiiiiiiiiii");
	return (hud->second);
}