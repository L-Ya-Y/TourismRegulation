#include <torch/torch.h>
#include<iostream>
#include <cstdlib>
#include <memory>
#include"login.h"
#include"users.h"
#include"data_entry.h"
#include"TourismPredictor.h"
#include"utils.h"
#include"logRegulation.h"
#include"functions.h"
#include"UserDataRegulation.h"
using namespace std;

int main() {
	system("chcp 65001");

	//屏幕管理
	clearScreen();
	printTitle("旅游数据预测系统 - 初始化中");
	cout << getCurrentDateTime() << " [系统日志] 系统初始化完成。\n";
	logAction("System", "系统启动", "初始化完成");
	pauseScreen();


	string User;
	bool isAdmin = false;
	bool x = startDataEntry(User, isAdmin);

	if (x) {

		chooseOption(User, isAdmin);




		//printTitle("     AI 预测模块");
		//cout << getCurrentDateTime() << " [系统日志] 开始加载数据与模型...\n";

		//int input_dim = 11; // Example input dimension
		//int output_dim = 10; // Example output dimension
		//auto model = std::make_shared<TourismPredictor>(input_dim, output_dim);
		//auto learning_rate = 0.001;
		//int epochs = 1000;
	}
	else {
			logAction("System", "系统关闭", "用户退出登录界面");
			return 0;
	}
	logAction("System", "系统关闭", "正常退出");
	return 0;
}
