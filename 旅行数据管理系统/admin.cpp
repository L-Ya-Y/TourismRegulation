#include"admin.h"
#include"utils.h"
#include"logRegulation.h"
#include<iostream>
#include<conio.h>
using namespace std;

bool handleAdminLogin(string& currentUser) {
	string username, password;
	char ch;
	cout << "输入管理员用户名: ";
	cin >> username;
	cout << "输入管理员密码: ";

	while (true) {
		ch = _getch();
		if (ch == '\r') {
			break;
		}
		if (ch == '\b' && !password.empty()) {
			password.pop_back();
			cout << "\b \b";
		}
		else if (ch != '\b') {
			password += ch;
			cout << '*';
		}
	}
	cout << endl;

	if (username != "admin") {
		cout << "管理员用户名不存在。" << endl;
		logAction(username, "管理员登录", "用户名不存在");
		return false;
	}

	if (password != "admin123") {
		cout << "管理员密码错误。" << endl;
		logAction(username, "管理员登录", "密码错误");
		return false;
	}

	currentUser = username;
	logAction(currentUser, "管理员登录", "成功");
	cout << "管理员登录成功，欢迎 " << currentUser << "！" << endl;
	return true;
}
