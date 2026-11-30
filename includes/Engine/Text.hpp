#ifndef TEXT_HPP
# define TEXT_HPP

#include"main.hpp"

class Text
{
	private:
		SDL_Texture		*_text_texture;
		SDL_Rect		_text_rect;

		int				_width;
		int				_height;
public:
	Text(SDL_Renderer *renderer, std::string const button_text, SDL_Color const text_color, TTF_Font *text_font, SDL_Rect const rect, const float scale);
	~Text();

	void	render(SDL_Renderer *renderer, SDL_Rect const &base);
	void	render(SDL_Renderer *renderer);
};

#endif