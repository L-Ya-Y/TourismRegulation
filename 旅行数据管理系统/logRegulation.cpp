#include<fstream>
#include<sstream>
#include"utils.h"

const std::string LOG_FILE="system.log";

void logAction(const std::string& username, const std::string& action, const std::string& result) {
	std::string logEntry = "[" + getCurrentDateTime() + "] 用户: " + username + "| 操作: " + action + "| 结果: " + result + "\n";
	//std::cout << logEntry;
	std::ofstream logFile(LOG_FILE,std::ios::app);
	if (logFile.is_open()) {
		logFile << logEntry;
		logFile.close();
	}
	else {
		std::cerr << "无法打开日志文件: " << LOG_FILE << std::endl;
	}
}

void viewLogs() {
	clearScreen();
	printTitle("系统历史日志");

	std::ifstream logFile(LOG_FILE);
	std::string line;
	int count = 0;

	if (logFile.is_open()) {
		while (std::getline(logFile, line)) {
			std::cout << line << std::endl;
			count++;
		}
		logFile.close();
		cout << "\n共" << count << "条日志记录." << endl;
	}
	else {
		std::cout << "暂无日志记录." << std::endl;
		logAction("System", "查看日志", "日志文件不存在");
	}
	pauseScreen();
}

int countLogs() {
	std::ifstream logFile(LOG_FILE);
	int count = 0;
	std::string line;
	if (logFile.is_open()) {
		while (std::getline(logFile, line)) {
			count++;
		}
		logFile.close();
	}
	return count;
}

void clearLogs() {
	clearScreen();
	printTitle("清空系统日志");

	int currentCount = countLogs();
	std::cout << "当前共有" << currentCount << "条日志记录" << std::endl;
	
	if (currentCount==0) {
		std::cout << "当前日志为空，无需清空。" << std::endl;
		logAction("System", "清空日志", "日志为空无需清空");
		pauseScreen();
		return;
	}

	if (confirmAction("警告：此操作不可逆，确定要清空所有日志吗？ ")) {
		std::ofstream logFile(LOG_FILE, std::ios::trunc);
		logFile.close();
		std::cout << "已清空所有日志记录。" << std::endl;
		logAction("System","清空日志","成功");
	}
	else {
		std::cout << "已取消清空日志操作。" << std::endl;
		logAction("System", "清空日志", "已取消");
	}
	pauseScreen();
}

void showLogMenu() {
	std::cout << "================系统日志管理=================" << std::endl;
	std::cout << "===             1. 查看日志               ===" << std::endl;
	std::cout << "===             2. 统计日志条数           ===" << std::endl;
	std::cout << "===             3. 清空日志               ===" << std::endl;
	std::cout << "===             0. 返回主菜单             ===" << std::endl;
	std::cout << "=============================================" << std::endl;
}