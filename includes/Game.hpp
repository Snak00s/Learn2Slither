#ifndef GAME_HPP
# define GAME_HPP

# include"Board.hpp"

class Game
{
	private:
		Board				_board;
		Snake				_snake;
		size_t				_total_game_played;
		size_t				_total_losses;
		size_t				_total_loss_turn_limit;
		size_t				_time_reach_10;
		size_t				_max_size_reached;
		std::vector<size_t>	_snake_size_vec;
		size_t				_avg_size;
		int					_turn_played;

		GameEvent	_applyGameRule(BoardTile const tile, SNAKE_POS const &head, SNAKE_POS const &tail);
		void		_computeResult(void);
		void		_lose(void);
	
	public:
		Game(const int board_size_x, const int board_size_y);
		~Game(void);
		
		GameEvent	playTurn(AgentAction action);
		void		resetGame(void);


		Board		&getBoard(void);
		Snake		&getSnake(void);
		size_t		getTotalGamePlayed(void) const;
		size_t		getTotalLosses(void) const;
		size_t		getTotalLossesTurnLimit(void) const;
		size_t		getTimeReach10(void) const;
		size_t		getMaxSizeReached(void) const;
		int			getTurnPlayed(void) const;
		float		getAvgSize(void) const;

};

std::ostream	&operator<<(std::ostream &o, Game &game);

#endif