#ifndef INTERPRETER_HPP
# define INTERPRETER_HPP

#include"main.hpp"

class Interpreter
{
	private:
		static uint16_t	interpretRowStateLong(BOARD_ROW const &row);
		static int		range_value_long(const size_t idx, size_t const siz);
	public:
		static int		interpretEventReward(GameEvent const event, bool size10);
		static uint64_t	interpretViewLong(BOARD_ROW const &north, BOARD_ROW const &south, BOARD_ROW const &east, BOARD_ROW const &west);
		static uint64_t interpretViewDir(BOARD_ROW const &north, BOARD_ROW const &south, BOARD_ROW const &east, BOARD_ROW const &west, Compass const dir);
};


#endif