#include"Engine/Hud.hpp"

Hud::Hud(SDL_Rect const rect, SDL_Color const color,
	std::function<void(Hud &)> clickFunc, std::function<void(Hud &)> wheelFunc, std::function<void(Hud &)> mouseover_func,
	std::function<void(Hud &)> hudCreationFunction) : _hudCreation(hudCreationFunction), _onClick(clickFunc), _onWheel(wheelFunc), _onMouseOver(mouseover_func)
{
	this->_rect.x = rect.x;
	this->_rect.y = rect.y;
	this->_rect.w = rect.w;
	this->_rect.h = rect.h;

	this->_color.r = color.r;
	this->_color.g = color.g;
	this->_color.b = color.b;
	this->_color.a = color.a;

	return ;
}

Hud::~Hud()
{
	return ;
}

void	Hud::loadHud(void)
{
	this->_hudCreation(*this);
}

void	Hud::unloadHud(void)
{
	this->_button_vec.clear();
	this->_text_vec.clear();
}

void	Hud::addButton(std::string const name, SDL_Renderer *renderer,
					std::string const button_text, SDL_Color const text_color, TTF_Font *text_font,
					SDL_Rect const button_shape, SDL_Color const background_color,
					std::function<void(Button &)> onclickFunc, std::function<void(Button &)> mouseoverFunc)
{
	this->_button_vec.try_emplace(name, name, renderer, button_text, text_color, text_font, button_shape, background_color, onclickFunc, mouseoverFunc);
	return ;
}

void	Hud::addText(const int text_key, SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect text_rect, const float scale)
{
	this->_text_vec.try_emplace(text_key, renderer, button_text, text_color, text_font, text_rect, scale);
	return ;
}

void	Hud::render(SDL_Renderer *renderer)
{
	SDL_RenderSetClipRect(renderer, &this->_rect);
	for (auto &button : this->_button_vec)
		button.second.render(renderer);
	SDL_RenderSetClipRect(renderer, NULL);
	for (auto &text : this->_text_vec)
		text.second.render(renderer);
	SDL_SetRenderDrawColor(renderer, this->_color.r,
									this->_color.g,
									this->_color.b,
									this->_color.a);
	SDL_RenderDrawRect(renderer, &this->_rect);
	return ;
}

void	Hud::generalAction(InputsState &inputs_state)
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
	if (inputs_state.left_click(false))
	{
		this->click();
	}
	this->wheel();
	this->mouseOver();
}

void	Hud::moveButtons(const int move_x, const int move_y)
{
	for (auto &but : this->_button_vec)
	{
		but.second.moveBut(move_x, move_y);
	}
}

void	Hud::click(void)
{
	this->_onClick(*this);
}

void	Hud::wheel(void)
{
	this->_onWheel(*this);
}

void	Hud::mouseOver(void)
{
	this->_onMouseOver(*this);
}

SDL_Rect const *Hud::getRect(void) const
{
	return &this->_rect;
}