#include"login.h"
#include"users.h"
#include"utils.h"
#include"logRegulation.h"
#include<string>
#include<iostream>
#include<conio.h>
using namespace std;

void showLoginMenu() {
	cout << "==========欢迎进入旅游数据管理系统!==========" << endl;
	cout << "===               1. 用户登录             ===" << endl;
	cout << "===               2. 用户注册             ===" << endl;
	cout << "===               3. 管理员登录           ===" << endl;
	cout << "===               0. 退出                 ===" << endl;
	cout << "=============================================" << endl;
	cout << "请输入选项前序号: ";
}

bool handleLogin(string& currentUser) {
	UserManagement userManager;
	string username, password;
	char ch;
	cout << "输入用户名: ";
	cin >> username;
	cout << "输入密码: ";

	while (true) {
		ch = _getch();
		if (ch == '\r') {
			break;
		}
		if (ch == '\b' && !password.empty()) {
			password.pop_back();
			std::cout << "\b \b";
		}
		else if (ch != '\b') {
			password += ch;
			std::cout << '*';
		}
	}
	printf("\n");
	if (!userManager.isUserExists(username)) {
		cout << "用户名不存在。" << endl;
		logAction(username, "登录系统", "用户名不存在");
		return false;
	}
	if (userManager.loginUser(username, password)) {
		currentUser = username;
		logAction(currentUser, "登录系统", "成功");
		cout << "登录成功，欢迎 " << currentUser << "！" << endl;
		return true;
	}
	else {
		cout << "密码错误。" << endl;
		logAction(username, "登录系统", "密码错误");
		return false;
	}
}


bool handleRegister() {
	UserManagement userManager;
	string username, password;
	char ch;
	cout << "请输入新用户名: ";
	cin >> username;
	cout << "请输入新的密码: ";

	while (true) {
		ch = _getch();
		if (ch == '\r') {
			break;
		}
		if (ch == '\b' && !password.empty()) {
			password.pop_back();
			std::cout << "\b \b";
		}
		else if (ch != '\b') {
			password += ch;
			std::cout << '*';
		}
	}
	printf("\n");

		// 二次输入确认密码
		string confirmPassword;
		char ch2;
		cout << "请再次输入密码确认: ";
		while (true) {
			ch2 = _getch();
			if (ch2 == '\r') {
				break;
			}
			if (ch2 == '\b' && !confirmPassword.empty()) {
				confirmPassword.pop_back();
				std::cout << "\b \b";
			}
			else if (ch2 != '\b') {
				confirmPassword += ch2;
				std::cout << '*';
			}
		}
		printf("\n");

		if (password != confirmPassword) {
			cout << "两次输入的密码不一致，注册失败。" << endl;
			logAction(username, "注册新用户", "两次密码不一致");
			return false;
		}

		if (!confirmAction("确认注册吗？")) {
			cout << "已取消注册。" << endl;
		logAction(username, "注册新用户", "用户取消");
			return false;
		}

	if (userManager.registerUser(username, password)) {
		cout << "注册成功！" << endl;
		logAction(username, "注册新用户", "成功");
		return true;
	}
	else {
		cout << "用户名已存在，请再次尝试。" << endl;
		logAction(username, "注册新用户", "用户名已存在");
		return false;
	}
}
