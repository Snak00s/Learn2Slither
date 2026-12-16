#ifndef INTERPRETER_HPP
# define INTERPRETER_HPP

#include"main.hpp"

class Interpreter
{
	private:
		static uint8_t	interpretRowState(BOARD_ROW const &row);
		static uint16_t	interpretRowStateLong(BOARD_ROW const &row, const bool dirIsVertical);
		static uint32_t board_x;
		static std::vector<uint32_t>	quintile_x;
		// static uint32_t	quintile_x[4];
		static uint32_t board_y;
		static std::vector<uint32_t>	quintile_y;
		// static uint32_t	quintile_y[4];
		static int		range_value_long(const uint32_t idx, const bool dirIsVertical);
		static int		range_value_long(const uint32_t idx, uint32_t const siz);
	public:
		static int		interpretEventReward(GameEvent const event);
		static int		interpretEventReward(GameEvent const event, bool size10);
		static uint32_t	interpretView(BOARD_ROW const &north, BOARD_ROW const &south, BOARD_ROW const &east, BOARD_ROW const &west);
		static uint64_t	interpretViewLong(BOARD_ROW const &north, BOARD_ROW const &south, BOARD_ROW const &east, BOARD_ROW const &west);

		static void		setBoardX(uint32_t x_size);
		static void		setBoardY(uint32_t y_size);
};


#endif