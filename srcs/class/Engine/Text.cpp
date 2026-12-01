#include"Engine/Text.hpp"

Text::Text(SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect const rect, const float scale)
{
	SDL_Surface *surface = TTF_RenderUTF8_Blended(text_font, button_text.c_str(), {255, 255, 255, 0});
	if (!surface)
	{
		std::cerr << "TTF_RenderText_Solid : " << TTF_GetError() << std::endl;
		throw std::runtime_error("");
	}

	this->_text_texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (!this->_text_texture)
	{
		std::cerr << "SDL_CreateTextureFromSurface : " << SDL_GetError() << std::endl;
		throw std::runtime_error("");
	}


	// this->_width = surface->w;
	// this->_height = surface->h;

	// this->_text_rect.w = this->_width * scale;
	// this->_text_rect.h = this->_height * scale;
	// this->_text_rect.x = rect.x + (rect.w - surface->w) / 2;
	// this->_text_rect.y = rect.y + (rect.h - surface->h) / 2;
	this->_width = surface->w * scale;
	this->_height = surface->h * scale;

	this->_text_rect.w = this->_width;
	this->_text_rect.h = this->_height;
	this->_text_rect.x = rect.x + (rect.w - this->_width) / 2;
	this->_text_rect.y = rect.y + (rect.h - this->_height) / 2;

	SDL_SetTextureColorMod(this->_text_texture, text_color.r, text_color.g, text_color.b);

	SDL_FreeSurface(surface);
}

Text::~Text()
{
	SDL_DestroyTexture(this->_text_texture);
	return ;
}

void	Text::render(SDL_Renderer *renderer, SDL_Rect const &base)
{
	SDL_Rect const dst = {
		base.x + (base.w - this->_width) / 2,
		base.y + (base.h - this->_height) / 2,
		this->_width,
		this->_height
	};
	SDL_RenderCopy(renderer, this->_text_texture, NULL, &dst);
	return ;
}

void	Text::render(SDL_Renderer *renderer)
{
	SDL_RenderCopy(renderer, this->_text_texture, NULL, &this->_text_rect);
	return ;
}