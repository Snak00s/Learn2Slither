#ifndef	DYNTEXT_HPP
# define DYNTEXT_HPP

#include"header.hpp"
#include"Glyph.hpp"

class DynText
{
	private:
		std::string									_text;
		SDL_Point									_pos;
		SDL_Color									_color;
		SDL_Texture									*_atlas_text;
		std::unordered_map<uint8_t, Glyph> const	&_glyph_map;
		float										_scale;
	
	public:
		DynText(std::string const text, SDL_Point const pos, SDL_Color const color, std::unordered_map<uint8_t, Glyph> const &glyph_map, SDL_Texture *atlas_text, float scale);
		~DynText();

		void	setText(std::string str);
		void	render(SDL_Renderer *renderer);

		std::string const	&getText(void) const;
		SDL_Point const		&getPos(void) const;
};

#endif