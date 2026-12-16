#include"Project.hpp"

Project::Project(const size_t game_board_size_x, const size_t game_board_size_y, std::string load_model_filename) : _game(game_board_size_x, game_board_size_y),
	_agent(Interpreter::interpretView(_game.getSnake().getNorthVision(), _game.getSnake().getSouthVision(), _game.getSnake().getEastVision(), _game.getSnake().getWestVision()), 0.1, 0.90, 1)
{
	if (!load_model_filename.empty() && load_model_filename != "")
		this->_agent.loadModel(load_model_filename);
	Interpreter::setBoardX(game_board_size_x);
	Interpreter::setBoardY(game_board_size_y);
	return ;
}

Project::~Project()
{
	return ;
}

void	Project::_printInfo(const int snake_size)
{
	std::cout << "nbr game = " << this->_game.getTotalGamePlayed() << std::endl;
	std::cout << "size = " << snake_size << std::endl;
	std::cout << "max size = " << this->_game.getMaxSizeReached() << std::endl;
	std::cout << "avg size = " << this->_game.getAvgSize() << std::endl;
	std::cout << "REACH 10 AMMOUNT : " << this->_game.getTimeReach10() << std::endl;
	std::cout << "SIZE Q_TABLE = " << this->_agent.getQTable().size() << std::endl;
}

void	Project::launchProject(const size_t sessions_ammount, std::string save_model_filename, bool learning, bool visual)
{
	Game	&game = this->_game;
	Snake	&snake = game.getSnake();
	Agent	&agent = this->_agent;
	
	if (learning == false)
		agent.setGreedFactor(0);
	
	int game_counter = 0;
	while(game.getTotalGamePlayed() < sessions_ammount)
	{
		//agent action
		int	snake_size = snake.getBodySize();
		AgentAction const	action = agent.takeAction();

		//----------------------------------------------------------------------

		GameEvent event = game.playTurn(action);
		//----------------------------------------------------------------------

		//interpret tile and snake view
		const int			reward = Interpreter::interpretEventReward(event, snake_size >= 10);	//main reward
		const uint64_t		state = Interpreter::interpretViewLong(snake.getNorthVision(),
															snake.getSouthVision(),
															snake.getEastVision(),
															snake.getWestVision()); 				//next state
		// send state and reward to agent and update q-table

		if (learning == true)
			agent.updateQTable(state, reward, event);
		agent.setActualState(state);
		//loop

		if (event == GameEvent::LOOSE)
		{
			double greed = agent.getGreedFactor();
			if (learning == true && greed > 0.1)
				agent.setGreedFactor(greed * 0.9999);
			game_counter++;
		}
		if (game_counter >= 1000)
		{
			clear();
			this->_printInfo(snake_size);
			game_counter = 0;
		}
		if (visual == true)
		{
			clear();
			std::cout << game << std::endl;
			std::cout << "size = " << snake_size << std::endl;
			usleep(5000);
		}
	}
	if (!save_model_filename.empty() && save_model_filename != "")
		agent.saveModel(save_model_filename);
}