#include "Engine/DynText.hpp"

DynText::DynText(std::string const text, SDL_Point const pos, SDL_Color const color, std::unordered_map<uint8_t, Glyph> const &glyph_map, SDL_Texture *atlas_text, float scale) : _text(text), _atlas_text(atlas_text), _glyph_map(glyph_map), _scale(scale)
{
	this->_pos.x = pos.x;
	this->_pos.y = pos.y;

	this->_color.a = color.a;
	this->_color.r = color.r;
	this->_color.g = color.g;
	this->_color.b = color.b;
	return ;
}

DynText::~DynText()
{
	return ;
}

void	DynText::setText(std::string str)
{
	this->_text = str;
}

void	DynText::render(SDL_Renderer *renderer)
{
	SDL_SetTextureColorMod(this->_atlas_text, this->_color.r, this->_color.g, this->_color.b);
	SDL_SetTextureAlphaMod(this->_atlas_text, this->_color.a);

	int	x = this->_pos.x;
	int y = this->_pos.y;
	for (uint8_t c : this->_text)
	{
		Glyph const	&g = this->_glyph_map.at(c);

		SDL_Rect const	&src = g.getRect();

		SDL_Rect dst = {
			x,
			y,
			static_cast<int>(src.w * this->_scale),
			static_cast<int>(src.h * this->_scale)
		};
		SDL_RenderCopy(renderer, this->_atlas_text, &src, &dst);
		x += static_cast<int>(g.getAdvance() * this->_scale);
	}
}

std::string const	&DynText::getText(void) const
{
	return this->_text;
}

SDL_Point const		&DynText::getPos(void) const
{
	return this->_pos;
}