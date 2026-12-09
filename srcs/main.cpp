#include"Project.hpp"
#include"Parser.hpp"
#include"Engine/Engine.hpp"

void	initEngine(Engine &engine)
{
	const int	screen_width = engine.getDisplayWidth();
	const int	screen_height = engine.getDisplayHeight();

	engine.addDisplay("Title_screen", GREEN_7_COLOR,
		[&engine, screen_width, screen_height](Display &dis){
			dis.addText(1, engine.getRenderer(), "Learn", BLACK_COLOR, engine.getFont(), {450, screen_height / 2 - 100, 0, 0}, 3, TEXT_POS::CENTERED);
			dis.addText(2, engine.getRenderer(), "2", BLACK_COLOR, engine.getFont(), {450, screen_height / 2, 0, 0}, 3, TEXT_POS::CENTERED);
			dis.addText(3, engine.getRenderer(), "Slither", BLACK_COLOR, engine.getFont(), {450, screen_height / 2 + 100, 0, 0}, 3, TEXT_POS::CENTERED);

			dis.addButton("Enter", engine.getRenderer(),
				"Enter", BLACK_COLOR, engine.getFont(),
				{ screen_width / 2 + 200, screen_height / 2 - 75, 150, 50 }, { 221, 236, 240, 0 }, BLACK_COLOR,
				[&engine](Button &but)
				{
					InputsState const &input_state = engine.getInputState();
					but.setActionDrawColor(GREEN_COLOR);
					if (input_state.left_click(false))
					{
						engine.prepareDisplayChange("Lobby");
						return ;
					}
				});
			dis.addButton("Quit", engine.getRenderer(),
				"Quit", BLACK_COLOR, engine.getFont(),
				{ screen_width / 2 + 200, screen_height / 2 + 25, 150, 50 }, { 221, 236, 240, 0 }, BLACK_COLOR,
				[&engine](Button &but)
				{
					InputsState const &input_state = engine.getInputState();
					but.setActionDrawColor(RED_COLOR);
					if (input_state.left_click(false))
					{
						engine.quit();
						return ;
					}
				});
	});

	engine.addDisplay("Lobby", GREEN_7_COLOR,
		[&engine, screen_width, screen_height](Display &dis){
			dis.addButton("Back", engine.getRenderer(),
				"Back", BLACK_COLOR, engine.getFont(),
				{ screen_width - 200, screen_height - 90, 150, 50 },
				WHITE_COLOR, BLACK_COLOR,
				//click action
				[&engine](Button &but)
				{
					InputsState const &input_state = engine.getInputState();
					but.setActionDrawColor(BLUE_COLOR);

					if (input_state.left_click(false))
					{
						engine.prepareDisplayChange("Title_screen");
						return ;
					}
				});
				dis.addHud("Model_list", engine.getRenderer(),
					{25, 100, 200, screen_height - 125}, GOLD_COLOR, GREEN_6_COLOR,
					//click action
					[&engine](Hud &hud)
					{
						Hud &mod_info = engine.getCurrentDisplay()->getHud("Model_info");

						mod_info.delText(12);
						mod_info.delText(13);
						mod_info.delText(14);
						mod_info.delText(15);
						mod_info.delText(16);
						mod_info.delText(17);
						mod_info.delText(18);
						mod_info.delText(19);
						mod_info.delText(20);
						mod_info.delText(21);
						mod_info.delText(22);
						(void)hud;
					},
					//wheelmove action
					[&engine](Hud &hud)
					{
						(void)hud;
						if (engine.getInputState().mouse_wheel_up())
							hud.moveButtonsY(true);
						if (engine.getInputState().mouse_wheel_down())
							hud.moveButtonsY(false);
					},
					//mouseover action
					[](Hud &hud)
					{
						(void)hud;
						// std::cout << "over" << std::endl;
					},
					[&engine](Hud &hud)
					{
						hud.setScrollDeltaY(10);

						SDL_Rect const &hud_rect = hud.getRectC();
						int y_delta = 0;
						for (auto const &model : std::filesystem::directory_iterator("models"))
						{
							if (model.path().extension() != ".txt")
								continue;
							std::string const model_name = model.path().filename();
							hud.addButton(model_name, engine.getRenderer(),
								model_name, BLACK_COLOR, engine.getFont(),
								{ hud_rect.x + 25 , hud_rect.y + 25 + 75 * y_delta, hud_rect.w - 50, 50 }, WHITE_COLOR, BLACK_COLOR,
								[&engine, model](Button &but)
								{
									InputsState const &input_state = engine.getInputState();

									but.setActionDrawColor(BLUE_COLOR);
									if (input_state.left_click(false))
									{
										(void)but;
										Hud &mod_info = engine.getCurrentDisplay()->getHud("Model_info");

										mod_info.delText(12);
										mod_info.delText(13);
										mod_info.delText(14);
										mod_info.delText(15);
										mod_info.delText(16);
										mod_info.delText(17);
										mod_info.delText(18);
										mod_info.delText(19);
										mod_info.delText(20);
										mod_info.delText(21);
										mod_info.delText(22);

										SDL_Rect const &hud_rect = mod_info.getRectC();
										
										//file_size
										SDL_Rect const &fs_rect = mod_info.getTextByKey(1).getRectC();
										mod_info.addText(12, engine.getRenderer(), std::to_string(model.file_size()) + " b", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + fs_rect.w + 10, fs_rect.y, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
										
										//state_ammount
										std::ifstream test(model.path());
										std::string line;
										size_t	state_ammount = 0;
										while (std::getline(test, line))
										{
											if (line.find('|') != line.npos)
											state_ammount++;
										}
										SDL_Rect const &sa_rect = mod_info.getTextByKey(2).getRectC();
										mod_info.addText(13, engine.getRenderer(), std::to_string(state_ammount), {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + sa_rect.w + 10, sa_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
										
										//epoch
										SDL_Rect const &ep_rect = mod_info.getTextByKey(3).getRectC();
										mod_info.addText(14, engine.getRenderer(), std::to_string(100000), {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + ep_rect.w + 10, ep_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
										
										//learning_rate
										SDL_Rect const &lr_rect = mod_info.getTextByKey(4).getRectC();
										mod_info.addText(15, engine.getRenderer(), std::to_string(0.1), {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + lr_rect.w + 10, lr_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);


										//factor
										SDL_Rect const &rf_rect = mod_info.getTextByKey(5).getRectC();
										mod_info.addText(16, engine.getRenderer(), std::to_string(0.98), {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + rf_rect.w + 10, rf_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//greed
										SDL_Rect const &gf_rect = mod_info.getTextByKey(6).getRectC();
										mod_info.addText(17, engine.getRenderer(), std::to_string(0.2), {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + gf_rect.w + 10, gf_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//trained on
										SDL_Rect const &to_rect = mod_info.getTextByKey(7).getRectC();
										mod_info.addText(18, engine.getRenderer(), "10x10", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + to_rect.w + 10, to_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//train best size
										SDL_Rect const &tb_rect = mod_info.getTextByKey(8).getRectC();
										mod_info.addText(19, engine.getRenderer(), std::to_string(30), {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + tb_rect.w + 10, tb_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//train avg size
										SDL_Rect const &ta_rect = mod_info.getTextByKey(9).getRectC();
										mod_info.addText(20, engine.getRenderer(), std::to_string(13), {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + ta_rect.w + 10, ta_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//play best size
										SDL_Rect const &pb_rect = mod_info.getTextByKey(10).getRectC();
										mod_info.addText(21, engine.getRenderer(), std::to_string(30), {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + pb_rect.w + 10, pb_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);

										//play avg size
										SDL_Rect const &pa_rect = mod_info.getTextByKey(11).getRectC();
										mod_info.addText(22, engine.getRenderer(), std::to_string(14), {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + pa_rect.w + 10, pa_rect.y , 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
									}
								});
							y_delta++;
						};
					});
				dis.addHud("Model_list_title", engine.getRenderer(),
				{25, 76, 100, 25}, GOLD_COLOR, GREEN_6_COLOR,
				[](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; },
				[&engine](Hud &hud)
				{
					SDL_Rect const &hud_rect = hud.getRectC();
					hud.addText(1, engine.getRenderer(), "Model_list", {0, 0, 0, 0}, engine.getFont(), hud_rect, 0.5, TEXT_POS::CENTERED);
				});
				dis.addHud("Model_info", engine.getRenderer(),
					{250, screen_height / 2 + 55, screen_width / 4, screen_height / 2 - 80}, GOLD_COLOR, GREEN_6_COLOR,
					[](Hud &hud){(void)hud;}, [](Hud &hud){(void)hud;}, [](Hud &hud){(void)hud;},
					[&engine](Hud &hud)
					{
						SDL_Rect const &hud_rect = hud.getRectC();
						hud.addText(1, engine.getRenderer(), "File_size :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 5, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(2, engine.getRenderer(), "State_ammount :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 30, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(3, engine.getRenderer(), "Train_total_epoch :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 55, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(4, engine.getRenderer(), "Learning_rate :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 80, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(5, engine.getRenderer(), "Reward_factor :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 105, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(6, engine.getRenderer(), "Greed_factor :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 130, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(7, engine.getRenderer(), "Trained_on :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 155, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(8, engine.getRenderer(), "Train_Best_Size :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 180, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(9, engine.getRenderer(), "Train_Avg_Size :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 205, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(10, engine.getRenderer(), "Play_Best_Size :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 230, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(11, engine.getRenderer(), "Play_Avg_Size :", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 255, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
					});
					dis.addHud("Model_info_title", engine.getRenderer(),
					{ 250, screen_height / 2 + 55 - 24, 100, 25 }, GOLD_COLOR, GREEN_6_COLOR,
					[](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; },
					[&engine](Hud &hud)
					{
						SDL_Rect const &hud_rect = hud.getRectC();
						hud.addText(1, engine.getRenderer(), "Model_info", {0, 0, 0, 0}, engine.getFont(), hud_rect, 0.5, TEXT_POS::CENTERED);
					});
				
					dis.addHud("Training_configuration", engine.getRenderer(),
					{250, 100, screen_width - 275, 275}, GOLD_COLOR, GREEN_6_COLOR,
					[](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; },
					[&engine](Hud &hud)
					{
						(void)hud;
						SDL_Rect const &hud_rect = hud.getRectC();
						hud.addText(1, engine.getRenderer(), "Board_Width", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 5, 100, 100 }, 0.5, TEXT_POS::TOP_LEFT);
						hud.addText(2, engine.getRenderer(), "Board_Height", {0, 0, 0, 0}, engine.getFont(), {hud_rect.x + 5, hud_rect.y + 80, 100, 100 }, 0.5, TEXT_POS::TOP_LEFT);
						Button &x_line = hud.addButton("X_line", engine.getRenderer(),
										" ", BLACK_COLOR, engine.getFont(),
										{hud_rect.x + 5, hud_rect.y + 30, 200, 5}, GOLD_COLOR, BLACK_COLOR,
										[&engine, &hud](Button &but)
										{
											InputsState const &input_state = engine.getInputState();
											Button &movable_x = hud.getButtonByKey("X_line_but");
											SDL_Rect const &movable_x_rect = movable_x.getRectC();
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > rect.x && mouse_pos.x < rect.x + rect.w)
												{
													movable_x.moveToPos(mouse_pos.x - movable_x_rect.w / 2, movable_x_rect.y);
												}
											}
										});
						Button &y_line = hud.addButton("Y_line", engine.getRenderer(),
										" ", BLACK_COLOR, engine.getFont(),
										{hud_rect.x + 5, hud_rect.y + 105, 200, 5}, GOLD_COLOR, BLACK_COLOR,
										[&engine, &hud](Button &but)
										{
											InputsState const &input_state = engine.getInputState();
											Button &movable_y = hud.getButtonByKey("Y_line_but");
											SDL_Rect const &movable_y_rect = movable_y.getRectC();
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > rect.x && mouse_pos.x < rect.x + rect.w)
												{
													movable_y.moveToPos(mouse_pos.x - movable_y_rect.w / 2, movable_y_rect.y);
												}
											}
										});

						SDL_Rect const	&x_line_rect = x_line.getRectC();
						hud.addButton("X_line_but", engine.getRenderer(),
										" ", {0, 0, 0, 0}, engine.getFont(),
										{x_line_rect.x, x_line_rect.y - 10, 20, 25}, DARK_GRAY_COLOR, BLACK_COLOR,
										[&engine, &x_line_rect, &hud](Button &but)
										{
											DynText &dyn = hud.getDynTextByKey("X_Line_val");
											InputsState const &input_state = engine.getInputState();
											but.setActionDrawColor(BLUE_VIOLET_COLOR);
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > x_line_rect.x && mouse_pos.x <= x_line_rect.x + x_line_rect.w)
												{
													but.moveToPos(mouse_pos.x - rect.w / 2, rect.y);
													int bar_pct = ((rect.x + rect.w / 2 - x_line_rect.x) * 100) / x_line_rect.w;
													int size_x = (40 * bar_pct / 100) + 10;
													dyn.setText(std::to_string(size_x));
												}
											}
										});

						SDL_Rect const	&y_line_rect = y_line.getRectC();
						hud.addButton("Y_line_but", engine.getRenderer(),
										" ", BLACK_COLOR, engine.getFont(),
										{y_line_rect.x, y_line_rect.y - 10, 20, 25}, DARK_GRAY_COLOR, BLACK_COLOR,
										[&engine, &y_line_rect, &hud](Button &but)
										{
											DynText &dyn = hud.getDynTextByKey("Y_Line_val");
											InputsState const &input_state = engine.getInputState();
											but.setActionDrawColor(BLUE_VIOLET_COLOR);
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > y_line_rect.x && mouse_pos.x <= y_line_rect.x + y_line_rect.w)
												{
													but.moveToPos(mouse_pos.x - rect.w / 2, rect.y);
													int bar_pct = ((rect.x + rect.w / 2 - y_line_rect.x) * 100) / y_line_rect.w;
													int size_y = (40 * bar_pct / 100) + 10;
													dyn.setText(std::to_string(size_y));
												}
											}
										});
						hud.addDynText("X_Line_val", engine.getRenderer(), "10", {0, 0, 0, 255}, {hud_rect.x + 185, hud_rect.y + 5}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);
						hud.addDynText("Y_Line_val", engine.getRenderer(), "10", {0, 0, 0, 255}, {hud_rect.x + 185, hud_rect.y + 80}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);
					
						//LEARNING RATE
						hud.addText(3, engine.getRenderer(), "Learning_Rate", BLACK_COLOR, engine.getFont(), {hud_rect.x + hud_rect.w / 4, hud_rect.y + 5, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						Button &lr_line = hud.addButton("lr_line",
										{hud_rect.x + hud_rect.w / 4, hud_rect.y + 30, 200, 5}, GOLD_COLOR, BLACK_COLOR,
										[&engine, &hud](Button &but)
										{
											InputsState const &input_state = engine.getInputState();
											Button &movable_x = hud.getButtonByKey("lr_line_but");
											SDL_Rect const &movable_x_rect = movable_x.getRectC();
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > rect.x && mouse_pos.x < rect.x + rect.w)
												{
													movable_x.moveToPos(mouse_pos.x - movable_x_rect.w / 2, movable_x_rect.y);
												}
											}
										});
						SDL_Rect const &lr_line_rect = lr_line.getRectC();
						hud.addButton("lr_line_but",
										{lr_line_rect.x, lr_line_rect.y - 10, 20, 25}, DARK_GRAY_COLOR, BLACK_COLOR,
										[&engine, &lr_line_rect, &hud](Button &but)
										{
											DynText &dyn = hud.getDynTextByKey("lr_line_val");
											InputsState const &input_state = engine.getInputState();
											but.setActionDrawColor(BLUE_VIOLET_COLOR);
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > lr_line_rect.x && mouse_pos.x <= lr_line_rect.x + lr_line_rect.w)
												{
													but.moveToPos(mouse_pos.x - rect.w / 2, rect.y);
													double bar_pct = static_cast<double>((rect.x + rect.w / 2 - lr_line_rect.x) * 100) / lr_line_rect.w;
													double size_x = (0.99 * bar_pct / 100) + 0.01;
													dyn.setText(std::to_string(size_x));
												}
											}	
										});
						hud.addDynText("lr_line_val", engine.getRenderer(), "0.01", BLACK_COLOR, {hud_rect.x + hud_rect.w / 4 + 180, hud_rect.y + 5}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);
						//FIN LEARNING RATE
						//REWARD FACTOR
						hud.addText(4, engine.getRenderer(), "Reward_Factor", BLACK_COLOR, engine.getFont(), {hud_rect.x + hud_rect.w / 4, hud_rect.y + 80, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						Button &rf_line = hud.addButton("rf_line",
										{hud_rect.x + hud_rect.w / 4, hud_rect.y + 105, 200, 5}, GOLD_COLOR, BLACK_COLOR,
										[&engine, &hud](Button &but)
										{
											but.setActionDrawColor(BLUE_COLOR);
											InputsState const &input_state = engine.getInputState();
											Button &movable_x = hud.getButtonByKey("rf_line_but");
											SDL_Rect const &movable_x_rect = movable_x.getRectC();
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > rect.x && mouse_pos.x < rect.x + rect.w)
												{
													movable_x.moveToPos(mouse_pos.x - movable_x_rect.w / 2, movable_x_rect.y);
												}
											}
										});
						SDL_Rect const &rf_line_rect = rf_line.getRectC();
						hud.addButton("rf_line_but",
										{rf_line_rect.x, rf_line_rect.y - 10, 20, 25}, DARK_GRAY_COLOR, BLACK_COLOR,
										[&engine, &rf_line_rect, &hud](Button &but)
										{
											DynText &dyn = hud.getDynTextByKey("rf_line_val");
											InputsState const &input_state = engine.getInputState();
											but.setActionDrawColor(BLUE_VIOLET_COLOR);
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > rf_line_rect.x && mouse_pos.x <= rf_line_rect.x + rf_line_rect.w)
												{
													but.moveToPos(mouse_pos.x - rect.w / 2, rect.y);
													double bar_pct = static_cast<double>((rect.x + rect.w / 2 - rf_line_rect.x) * 100) / rf_line_rect.w;
													double size_x = (0.99 * bar_pct / 100) + 0.01;
													dyn.setText(std::to_string(size_x));
												}
											}	
										});
						hud.addDynText("rf_line_val", engine.getRenderer(), "0.01", BLACK_COLOR, {hud_rect.x + hud_rect.w / 4 + 180, hud_rect.y + 80}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);
						//FIN REWARD FACTOR
						//EPSILON
						hud.addText(5, engine.getRenderer(), "Greed_factor", BLACK_COLOR, engine.getFont(), {hud_rect.x + hud_rect.w / 4, hud_rect.y + 155, 100, 100}, 0.5, TEXT_POS::TOP_LEFT);
						Button &ep_line = hud.addButton("ep_line",
										{hud_rect.x + hud_rect.w / 4, hud_rect.y + 180, 200, 5}, GOLD_COLOR, BLACK_COLOR,
										[&engine, &hud](Button &but)
										{
											InputsState const &input_state = engine.getInputState();
											Button &movable_x = hud.getButtonByKey("ep_line_but");
											SDL_Rect const &movable_x_rect = movable_x.getRectC();
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > rect.x && mouse_pos.x < rect.x + rect.w)
												{
													movable_x.moveToPos(mouse_pos.x - movable_x_rect.w / 2, movable_x_rect.y);
												}
											}
										});
						SDL_Rect const &ep_line_rect = ep_line.getRectC();
						hud.addButton("ep_line_but",
										{ep_line_rect.x, ep_line_rect.y - 10, 20, 25}, DARK_GRAY_COLOR, BLACK_COLOR,
										[&engine, &ep_line_rect, &hud](Button &but)
										{
											DynText &dyn = hud.getDynTextByKey("ep_line_val");
											InputsState const &input_state = engine.getInputState();
											but.setActionDrawColor(BLUE_VIOLET_COLOR);
											if (input_state.left_click(true))
											{
												SDL_Point const &mouse_pos = input_state.mouse_pos();
												SDL_Rect const &rect = but.getRectC();
												if (mouse_pos.x > ep_line_rect.x && mouse_pos.x <= ep_line_rect.x + ep_line_rect.w)
												{
													but.moveToPos(mouse_pos.x - rect.w / 2, rect.y);
													double bar_pct = static_cast<double>((rect.x + rect.w / 2 - ep_line_rect.x) * 100) / ep_line_rect.w;
													double size_x = (0.99 * bar_pct / 100) + 0.01;
													dyn.setText(std::to_string(size_x));
												}
											}	
										});
						hud.addDynText("ep_line_val", engine.getRenderer(), "0.01", BLACK_COLOR, {hud_rect.x + hud_rect.w / 4 + 180, hud_rect.y + 155}, engine.getGlyphMap(), engine.getAtlasText(), 0.5);
						//FIN EPSILON

						hud.addButton("Load", engine.getRenderer(), "Load Param", BLACK_COLOR, engine.getFont(),
										{hud_rect.x + 30, hud_rect.y + hud_rect.h / 2 + 20, 150, 50}, WHITE_COLOR, BLACK_COLOR,
										[&engine](Button &but)
										{
											(void)but;
											but.setActionDrawColor(GOLD_COLOR);
											InputsState const &input_state = engine.getInputState();
											if (input_state.left_click(false))
											{
												std::cout << "load" << std::endl;
											}
										});
						hud.addButton("Separator",
							{hud_rect.x + hud_rect.w / 2, hud_rect.y + 5, 5, hud_rect.h - 10}, GOLD_COLOR, BLACK_COLOR,
							[](Button &but){(void)but;});
						hud.addSlider("Test", BLACK_COLOR, GOLD_COLOR, {hud_rect.x + hud_rect.w / 2 + 30, hud_rect.y + 30, 200, 5},
										"Test", 20, 25, DARK_GRAY_COLOR, BLACK_COLOR,
										[](Slider &slid)
										{
											(void)slid;
											// InputsState const &input_state = engine.getInputState();
											std::cout << slid.getValue() << std::endl;
										},
										[](Button &but)
										{
											(void)but;

											std::cout << "feur" << std::endl;
										});
					}
				);
				dis.addHud("Training_configuration_title", engine.getRenderer(),
					{ 250, 76, 200, 25 }, GOLD_COLOR, GREEN_6_COLOR,
					[](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; },
					[&engine](Hud &hud)
					{
						SDL_Rect const &hud_rect = hud.getRectC();
						hud.addText(1, engine.getRenderer(), "Training_configuration", {0, 0, 0, 0}, engine.getFont(), hud_rect, 0.5, TEXT_POS::CENTERED);
					});

					dis.addHud("Game_mode", engine.getRenderer(),
					{250 + screen_width / 4 + 25, screen_height / 2 + 55, screen_width / 4, screen_height / 2 - 80}, GOLD_COLOR, GREEN_6_COLOR,
					[](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; },
					[&engine](Hud &hud)
					{
						SDL_Rect const &hud_rect = hud.getRectC();
						hud.addButton("Train", engine.getRenderer(),
									"Train", BLACK_COLOR, engine.getFont(),
									{hud_rect.x + hud_rect.w / 2 - 75, hud_rect.y + 25, 150, 50}, WHITE_COLOR, BLACK_COLOR,
									[&engine](Button &but)
									{
										(void)but;
										but.setActionDrawColor(GREEN_COLOR);
										InputsState const &input_state = engine.getInputState();

										if (input_state.left_click(false))
											std::cout << "Train" << std::endl;
									});
						hud.addButton("From", engine.getRenderer(),
									"Train from...", BLACK_COLOR, engine.getFont(),
									{hud_rect.x + hud_rect.w / 2 - 75, hud_rect.y + 105, 150, 50}, WHITE_COLOR, BLACK_COLOR,
									[&engine](Button &but)
									{
										(void)but;
										but.setActionDrawColor(GREEN_COLOR);
										InputsState const &input_state = engine.getInputState();

										if (input_state.left_click(false))
											std::cout << "From" << std::endl;
									});
						hud.addButton("Play", engine.getRenderer(),
									"Play", BLACK_COLOR, engine.getFont(),
									{hud_rect.x + hud_rect.w / 2 - 75, hud_rect.y + 185, 150, 50}, WHITE_COLOR, BLACK_COLOR,
									[&engine](Button &but)
									{
										(void)but;
										but.setActionDrawColor(GREEN_COLOR);
										InputsState const &input_state = engine.getInputState();

										if (input_state.left_click(false))
											std::cout << "Play" << std::endl;
									});
					});
					dis.addHud("Game_mode_title", engine.getRenderer(),
					{250 + screen_width / 4 + 25, screen_height / 2 + 30, 110, 25 }, GOLD_COLOR, GREEN_6_COLOR,
					[](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; }, [](Hud &hud){ (void)hud; },
					[&engine](Hud &hud)
					{
						SDL_Rect const &hud_rect = hud.getRectC();
						hud.addText(1, engine.getRenderer(), "Game_mode", {0, 0, 0, 0}, engine.getFont(), hud_rect, 0.5, TEXT_POS::CENTERED);
					});
	});

	engine.setCurrentDisplay("Title_screen");
}

int main(int argc, char **argv)
{
	(void)argc, (void)argv;
	try
	{
		// std::srand(time(0));

		// Parser	parser;

		// // parser.addArgToParse("-visual", "string");
		// parser.addArgToParse("-sessions", "int");
		// parser.addArgToParse("-save", "string");
		// // parser.addArgToParse("-learning", "string");
		// parser.addArgToParse("-load", "string");

		// auto args = parser.parse(argv, argc);

		// const size_t		sessions = args["-sessions"].empty() ? 10000 : std::atoi(args["-sessions"][0].c_str());

		// std::string const	load_filename = args["-load"].empty() ? "" : args["-load"][0];

		// std::string const	save_filename = args["-save"].empty() ? "" : args["-save"][0];

		// Project	project(10, 10, load_filename);

		// project.launchProject(sessions, save_filename, false, true);
		Engine	engine;

		initEngine(engine);
		engine.start();
		return(0);
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
}

//state actuel : state debut de loop
//state next : state fin de loop

//donc pour update la q-table il faut garder en memoir le state actuel et futur


// 01010100	00000000 00010101 00000000
// 00000000 00010101 00000000 00000000

// 			S	W	R	G

// north	0	0	0	0

// south	1	1	1	0

// east		0	1	1	1

// west		0	0	0	0

// valeur = ordre apparition (0=premier, 1, 2, 3=dernier);
// si valeur (S ou R ou G) == valeur W -> y'a pas

// 000S00G0W

//	North			South		East			West
// 00 00 00 00 - 01 01 01 00 - 00 01 01 01 - 00 00 00 00
// S  W  R  G  - S  W  R  G  - S  W  R  G  - S  W  R  G