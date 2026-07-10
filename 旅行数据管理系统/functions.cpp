#include"functions.h"
#include"logRegulation.h"
#include"UserDataRegulation.h"
#include"DataPredictorFunction.h"
#include"TourismPredictor.h"


void showMenu() {
	std::cout << "================旅游数据管理系统=============" << std::endl;
	std::cout << "===             1. 数据预测               ===" << std::endl;
	std::cout << "===             2. 日志管理               ===" << std::endl;
	std::cout << "===             3. 查看所有用户数据       ===" << std::endl;
	std::cout << "===             4. 查看系统用户           ===" << std::endl;
	std::cout << "===             0. 退出                   ===" << std::endl;
	std::cout << "=============================================" << std::endl;
}

void showUserMenu() {
	std::cout << "================旅游数据管理系统=============" << std::endl;
	std::cout << "===             1. 用户信息管理           ===" << std::endl;
	std::cout << "===             2. 预测景区评分           ===" << std::endl;
	std::cout << "===             3. 训练我的模型           ===" << std::endl;
	std::cout << "===             0. 退出                   ===" << std::endl;
	std::cout << "=============================================" << std::endl;
}

void chooseOption(string& currentUser, bool isAdmin) {
	bool running = false;
	while(!running) {
		if (isAdmin) {
			showMenu();
		} else {
			showUserMenu();
		}
		std::cout << "请输入选项前序号: ";
		int option;
		std::cin >> option;
		clearScreen();

		// 管理员菜单映射：1→数据预测(case2) 2→日志管理(case3) 3→查看所有用户数据(case4) 4→查看系统用户(case5)
		if (isAdmin && option >= 1 && option <= 4) {
			option++;
		}

		switch (option) {
			case 1: {
				bool inUserMenu = false;
				while (!inUserMenu) {
					showUserDataMenu();
					std::cout<< "请输入选项前序号: ";
					int userChoice;
					std::cin >> userChoice;
					clearScreen();
					switch (userChoice) {
					case 1:
						travelDataEntry(currentUser);
						pauseScreen();
						break;

					case 2:
						viewDataRecords(currentUser);
						pauseScreen();
						break;
					case 3:
						deleteDataRecord(currentUser);
						pauseScreen();
						break;
					case 0:
						logAction(currentUser, "用户数据菜单", "返回主菜单");
						inUserMenu = true;
						break;
					default:
						cout << "无效输入，请重试。\n";
						logAction(currentUser, "用户数据菜单", "无效选择");
						pauseScreen();
					}
				}
				break;
			}
			case 2: {
				if (!isAdmin) {
					PredictScores(currentUser);
					logAction(currentUser, "预测景区评分", "成功");
					break;
				}
				bool inPredictionMenu = false;
				while (!inPredictionMenu) {
					showDataPredictionMenu();
					std::cout << "请输入选项前序号: ";
					int PredictorChoice;
					std::cin >> PredictorChoice;
					clearScreen();
					switch (PredictorChoice) {
					case 1:
						trainModel();
						logAction(currentUser,"训练模型","成功");
						break;
					case 2:
						PredictTour(currentUser);
						break;
					case 3:
						loadCurrentModel();
						logAction(currentUser, "加载模型", "成功");
						break;
					case 0:
						inPredictionMenu = true;
						break;
					default:
						std::cout << "无效输入，请重试。" << std::endl;
						pauseScreen();
					}
				}
				break;
			}
			case 3: {
				if (!isAdmin) {
					trainUserModel(currentUser);
					logAction(currentUser, "训练我的模型", "成功");
					break;
				}
				bool inLogMenu = false;
				while (!inLogMenu) {
					showLogMenu();
					std::cout << "请输入选项前序号: ";
					int logChoice;
					std::cin >> logChoice;
					clearScreen();
					switch (logChoice) {
						case 1:
							viewLogs();
						logAction(currentUser, "查看日志", "成功");

							break;
						case 2: {
							int cnt = countLogs();
							clearScreen();
							printTitle("日志统计");
							cout << "当前系统共有 " << cnt << " 条日志记录。\n";
							logAction(currentUser, "统计日志", "成功");
							pauseScreen();

							break;
						}
						case 3:
							clearLogs();
							break;
						case 0:
						logAction(currentUser, "日志菜单", "返回主菜单");
							inLogMenu = true;
							break;
						default:
							cout << "无效输入，请重试。\n";
						logAction(currentUser, "日志菜单", "无效选择");
							pauseScreen();
					}
				}
				break;
			}
			case 4:
				viewAllUsersData();
				logAction(currentUser, "查看所有用户数据", "成功");
				pauseScreen();
				break;
			case 5:
				viewAllUsers();
				logAction(currentUser, "查看系统用户", "成功");
				pauseScreen();
				break;
			case 0:
				std::cout << "正在退出程序..." << std::endl;
				logAction(currentUser, "退出系统", "用户主动退出");
				running = true;
				break;
			default:
				std::cout << "无效选择，请重试。" << std::endl;
				logAction(currentUser, "主菜单", "无效选择");
				pauseScreen();
				break;
		}
	}
}
