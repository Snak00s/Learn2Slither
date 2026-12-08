#ifndef	GLYPH_HPP
# define GLYPH_HPP

#include"header.hpp"

class Glyph
{
	private:
		SDL_Rect	_char_rect;
		int			_advance;

	public:
		Glyph(SDL_Rect const pos, const int advance);
		~Glyph();

		SDL_Rect const	&getRect(void) const;
		int				getAdvance(void) const;
};

#endif