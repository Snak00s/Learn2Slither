#include"Project.hpp"

Project::Project(const size_t game_board_size_x, const size_t game_board_size_y, std::string load_model_filename) : _game(game_board_size_x, game_board_size_y),
	_agent(0.1, 0.97, 1)

{
	if (!load_model_filename.empty() && load_model_filename != "")
		this->_agent.loadModel(load_model_filename);
	const uint64_t	starting_state = Interpreter::interpretViewDir(_game.getSnake().getNorthVision(), _game.getSnake().getSouthVision(), _game.getSnake().getEastVision(), _game.getSnake().getWestVision(), _game.getSnake().getDir());

	// std::unordered_map<uint64_t, std::vector<double>> const &q_table = this->_agent.getQTable();
	this->_agent.setActualState(starting_state);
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
	std::cout << "TURN_LIMIT_LOSS = " << this->_game.getTotalLossesTurnLimit() << std::endl;
	std::cout << "EPSILON = " << this->_agent.getGreedFactor() << std::endl;
}

void	Project::launchProject(const size_t sessions_ammount, std::string save_model_filename, bool learning, bool visual)
{
	Game	&game = this->_game;
	Snake	&snake = game.getSnake();
	Agent	&agent = this->_agent;
	
	if (learning == false)
		agent.setGreedFactor(0.01);
	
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
		const uint64_t		state = Interpreter::interpretViewDir(snake.getNorthVision(),
															snake.getSouthVision(),
															snake.getEastVision(),
															snake.getWestVision(),
															snake.getDir()); 				//next state
		// send state and reward to agent and update q-table

		if (learning == true)
		{
			const int	reward = Interpreter::interpretEventReward(event, snake_size >= 10);//main reward
			agent.updateQTable(state, reward, event);
		}
		agent.setActualState(state);
		//loop

		if (event == GameEvent::LOOSE)
		{
			double greed = agent.getGreedFactor();
			if (learning == true && greed > 0.01)
				agent.setGreedFactor(greed * 0.99999);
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
			usleep(40000);
		}
	}
	if (!save_model_filename.empty() && save_model_filename != "")
		agent.saveModel(save_model_filename);
}