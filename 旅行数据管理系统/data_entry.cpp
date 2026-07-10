#include"data_entry.h"
#include"login.h"
#include"admin.h"
#include"utils.h"
#include"logRegulation.h"
#include<string>
using namespace std;

bool startDataEntry(string& currentUser, bool& isAdmin) {
	clearScreen();
	UserManagement userManager;
	bool loggedIn = false;
	while (!loggedIn) {
		showLoginMenu();
		int choice;
		cin >> choice;
		clearScreen();
		switch (choice) {
		case 1:
			isAdmin = false;
			loggedIn = handleLogin(currentUser);
			if (loggedIn) {
				clearScreen();
				cout << "登录成功，欢迎使用旅游数据管理系统！" << endl;
				return true;
			}
			else {
				clearScreen();
				cout << "登录失败，请重试。" << endl;
			}
			break;
		case 2:
			if (handleRegister()) {
				clearScreen();
				cout << "注册成功，请重新登录。" << endl;
			}
			else {
				clearScreen();
				cout << "注册失败,请重试。" << endl;
			}
			break;
		case 3:
			isAdmin = true;
			loggedIn = handleAdminLogin(currentUser);
			if (loggedIn) {
				clearScreen();
				cout << "管理员登录成功，欢迎使用旅游数据管理系统！" << endl;
				return true;
			}
			else {
				clearScreen();
				cout << "管理员登录失败，请重试。" << endl;
			}
			break;
		case 0:
			clearScreen();
			cout << "正在退出程序..." << endl;
			logAction("Guest", "退出登录界面", "用户选择退出");
			return false;
		default:
			clearScreen();
			cout << "无效选择，请重试。" << endl;
			logAction("Guest", "登录菜单", "无效选择");
			break;
		}
	}
	return false;
}
