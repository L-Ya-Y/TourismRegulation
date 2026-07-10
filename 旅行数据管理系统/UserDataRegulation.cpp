#include<iostream>
#include<string>
#include<limits>
#include"UserDataRegulation.h"
#include"utils.h"
#include"logRegulation.h"
const std::string DATA_FILE = "tourism_data.csv";
void showUserDataMenu() {
	std::cout << "================用户数据管理=================" << std::endl;
	std::cout << "===            1. 录入旅游数据            ===" << std::endl;
	std::cout << "===            2. 查看旅游数据            ===" << std::endl;
	std::cout << "===            3. 删除旅游数据            ===" << std::endl;
	std::cout << "===            0. 返回主菜单              ===" << std::endl;
	std::cout << "=============================================" << std::endl;
}
std::string getValidString(const std::string& prompt) {
	std::string input;
	while (true) {
		std::cout << prompt;
		if (std::cin.peek() == '\n') std::cin.ignore();
		std::getline(std::cin, input);
		if (!input.empty()) {
			return input;
		}
		std::cout << "输入不能为空，请重新输入。" << std::endl;
	}
}
double getValidDouble(const std::string& prompt, double min, double max) {
	double value;
	while (true) {
		std::cout << prompt;
		if (std::cin >> value && value >= min && value <= max) {
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			return value;
		}
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		std::cout << "[错误]请输入" << min << "到" << max << "之间的数字." << std::endl;
	}
}
int getValidInt(const std::string& prompt, int min, int max) {
	int value;
	while (true) {
		std::cout << prompt;
		if (std::cin >> value && value >= min && value <= max) {
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			return value;
		}
		std::cin.clear();
		std::cin.ignore(10000, '\n');
		std::cout << "[错误]请输入" << min << "到" << max << "之间的整数." << std::endl;
	}
}
std::string getValidWeather() {
	std::string weather;
	while (true) {
		std::cout << "请输入旅游时的天气情况(晴/多云/阴/雨/雪): ";
		if (std::cin.peek() == '\n') std::cin.ignore();
		std::getline(std::cin, weather);
		if (weather == "晴" || weather == "多云" || weather == "阴" || weather == "雨" || weather == "雪") {
			return weather;
		}
		std::cout << "[错误] 请输入有效的天气：晴/多云/阴/雨/雪" << std::endl;
	}
}
void travelDataEntry(const std::string& currentUser) {
	clearScreen();
	printTitle("旅游数据录入");
	TravelRecord record;
	record.gender = getValidString("请输入性别 (男/女): ");
	record.travel_month = getValidInt("请输入旅游所在月份 (1-12): ", 1, 12);
	record.travel_year = getValidInt("请输入旅游所在年份 (2000-2025): ", 2000, 2025);
	record.spot_name = getValidString("请输入旅游景点名称: ");
	record.weather = getValidWeather();
	record.city = getValidString("请输入旅游所在城市: ");
	record.estimated_cost = getValidDouble("请输入旅游的预计花费 (0-1000000): ", 0, 1000000);
	record.spot_score = getValidDouble("请输入对景点的评分 (1.0-5.0): ", 1.0, 5.0);
	record.surround_score = getValidDouble("请输入对景点周边的评分 (1.0-5.0): ", 1.0, 5.0);
	record.username = currentUser;
	const std::string filename = "tourism_data.csv";
	std::ofstream outFile(filename, std::ios::app);
	if (outFile.is_open()) {
		outFile.seekp(0, std::ios::end);
		if (outFile.tellp() == 0) {
			outFile << "Username,Gender,Month,Year,Spotname,Weather,City,Cost,SpotScore,SurroundScore\n";
		}
		outFile << record.username << ","
			<< record.gender << ","
			<< record.travel_month << ","
			<< record.travel_year << ","
			<< record.spot_name << ","
			<< record.weather << ","
			<< record.city << ","
			<< record.estimated_cost << ","
			<< record.spot_score << ","
			<< record.surround_score << "\n";
		outFile.close();
		std::cout << "[成功]数据已成功保存到 " << filename << std::endl;
		logAction(currentUser, "录入旅游数据", "成功");
	}
	else {
		std::cerr << "[错误]无法打开文件进行写入 " << std::endl;
		logAction(currentUser, "录入旅游数据", "文件写入失败");
	}
}
std::vector<TravelRecord> loadAllData(const std::string& filename) {
	std::vector<TravelRecord> records;
	std::ifstream file(filename);
	if (!file.is_open()) {
		logAction("System", "加载数据", "文件打开失败: " + filename);
		return records;
	}
	std::string line;
	std::getline(file, line);
	while (std::getline(file, line)) {
		std::stringstream ss(line);
		TravelRecord rec;
		std::string temp;
		std::getline(ss, rec.username, ',');
		std::getline(ss, rec.gender, ',');
		std::getline(ss, temp, ','); rec.travel_month = std::stoi(temp);
		std::getline(ss, temp, ','); rec.travel_year = std::stoi(temp);
		std::getline(ss, rec.spot_name, ',');
		std::getline(ss, rec.weather, ',');
		std::getline(ss, rec.city, ',');
		std::getline(ss, temp, ','); rec.estimated_cost = std::stod(temp);
		std::getline(ss, temp, ','); rec.spot_score = std::stod(temp);
		std::getline(ss, temp); rec.surround_score = std::stod(temp);
		records.push_back(rec);
	}
	file.close();
	logAction("System", "加载数据", "成功载入" + std::to_string(records.size()) + "条记录");
	return records;
}
void saveAllData(const std::string& filename, const std::vector<TravelRecord>& data) {
	std::ofstream file(filename);
	if (!file.is_open()) {
		std::cerr << "[错误]无法打开文件进行保存! " << std::endl;
		return;
	}
	file << "Username,Gender,Month,Year,Spotname,Weather,City,Cost,SpotScore,SurroundScore\n";
	for (const auto& r : data) {
		file << r.username << ","
			<< r.gender << ","
			<< r.travel_month << ","
			<< r.travel_year << ","
			<< r.spot_name << ","
			<< r.weather << ","
			<< r.city << ","
			<< r.estimated_cost << ","
			<< r.spot_score << ","
			<< r.surround_score << "\n";
	}
	file.close();
	logAction("System", "保存数据", "成功保存" + std::to_string(data.size()) + "条记录");
}
void viewDataRecords(const std::string& currentUser) {
	printTitle("查看旅游数据 - 当前用户: " + currentUser);

	std::cout << "请输入搜索关键词（输入'all'查看全部）：";
	std::string keyword;
	std::cin >> keyword;
	auto data = loadAllData(DATA_FILE);
	if (data.empty()) {
		std::cout << "[提示]当前没有数据记录。" << std::endl;
		logAction(currentUser, "查看旅游数据", "无数据");
		return;
	}
	std::cout << "ID	性别	月份	年份	景点		城市	天气	消费		景点分	周边分" << std::endl;
	std::cout << std::string(85, '-') << std::endl;
	int count = 0;
	for (size_t i = 0;i < data.size();++i) {
		if (data[i].username != currentUser) {
			continue;
		}
		bool match = (keyword == "all");
		if (!match&&(data[i].spot_name.find(keyword) != std::string::npos ||
			data[i].city.find(keyword) != std::string::npos)) {
			match = true;
		}
		if (match) {
			count++;
			std::cout << count << "	"
				<< data[i].gender << "	"
				<< data[i].travel_month << "	"
				<< data[i].travel_year << "	"
				<< data[i].spot_name << "		"
				<< data[i].city << "	"
				<< data[i].weather << "	"
				<< data[i].estimated_cost << "		"
				<< data[i].spot_score << "	"
				<< data[i].surround_score << std::endl;
		}
	}
	std::cout << "共找到" << count << "条记录。" << std::endl;
	logAction(currentUser, "查看旅游数据", "成功");
}
void deleteDataRecord(const std::string& currentUser) {
	printTitle("删除旅游数据 - 当前用户: " + currentUser);

	auto data = loadAllData(DATA_FILE);

	// 直接列出当前用户全部记录（不带搜索，保证显示ID与删除ID一致）
	std::cout << "ID	性别	月份	年份	景点		城市	天气	消费		景点分	周边分" << std::endl;
	std::cout << std::string(85, '-') << std::endl;
	int showId = 0;
	for (size_t i = 0; i < data.size(); ++i) {
		if (data[i].username == currentUser) {
			showId++;
			std::cout << showId << "	"
				<< data[i].gender << "	"
				<< data[i].travel_month << "	"
				<< data[i].travel_year << "	"
				<< data[i].spot_name << "		"
				<< data[i].city << "	"
				<< data[i].weather << "	"
				<< data[i].estimated_cost << "		"
				<< data[i].spot_score << "	"
				<< data[i].surround_score << std::endl;
		}
	}
	if (showId == 0) {
		std::cout << "[提示]您没有可删除的数据记录。" << std::endl;
		logAction(currentUser, "删除旅游数据", "无数据");
		return;
	}

	std::cout << "请输入要删除的记录的ID（见上方列表第一列）: ";
	int displayId;
	std::cin >> displayId;

	if (displayId <= 0 || displayId > showId) {
		std::cout << "无效ID，删除失败。" << std::endl;
		logAction(currentUser, "删除旅游数据", "无效ID");
		return;
	}

	// 根据显示ID找到实际索引
	int actualIndex = -1;
	int matchCount = 0;
	for (size_t i = 0; i < data.size(); ++i) {
		if (data[i].username == currentUser) {
			matchCount++;
			if (matchCount == displayId) {
				actualIndex = static_cast<int>(i);
				break;
			}
		}
	}

	std::string prompt = "确定要删除 [" + data[actualIndex].spot_name + "] (" + data[actualIndex].city + ") 的记录吗?";
	if (confirmAction(prompt)) {
		data.erase(data.begin() + actualIndex);
		saveAllData(DATA_FILE, data);
		std::cout << "记录已删除。" << std::endl;
		logAction(currentUser, "删除旅游数据", "成功");
	}
	else {
		std::cout << "已取消操作。" << std::endl;
		logAction(currentUser, "删除旅游数据", "已取消");
	}
}
void viewAllUsersData() {
	clearScreen();
	printTitle("查看所有用户数据");

	auto data = loadAllData(DATA_FILE);
	if (data.empty()) {
		std::cout << "[提示] 当前没有任何数据记录。" << std::endl;
		return;
	}

	std::cout << "请输入搜索关键词（输入'all'查看全部）：";
	std::string keyword;
	std::cin >> keyword;

	std::cout << "\n序号  用户名        性别  月份  年份  景点          城市    天气  消费        景点分  周边分" << std::endl;
	std::cout << std::string(95, '-') << std::endl;

	int count = 0;
	for (size_t i = 0; i < data.size(); ++i) {
		bool match = (keyword == "all");
		if (!match && (data[i].spot_name.find(keyword) != std::string::npos ||
			data[i].city.find(keyword) != std::string::npos ||
			data[i].username.find(keyword) != std::string::npos)) {
			match = true;
		}
		if (match) {
			count++;
			std::cout << count << "	"
				<< data[i].username << "		"
				<< data[i].gender << "	"
				<< data[i].travel_month << "	"
				<< data[i].travel_year << "	"
				<< data[i].spot_name << "		"
				<< data[i].city << "	"
				<< data[i].weather << "	"
				<< data[i].estimated_cost << "		"
				<< data[i].spot_score << "	"
				<< data[i].surround_score << std::endl;
		}
	}
	std::cout << "\n共找到 " << count << " 条记录（来自所有用户）。" << std::endl;
}

void viewAllUsers() {
	clearScreen();
	printTitle("系统用户列表");

	std::ifstream file("user.txt");
	if (!file.is_open()) {
		std::cout << "[提示] 用户文件不存在或无法打开。" << std::endl;
		return;
	}

	std::cout << "序号  用户名          加密密码" << std::endl;
	std::cout << std::string(45, '-') << std::endl;

	std::string line;
	int count = 0;
	while (std::getline(file, line)) {
		if (line.empty()) continue;
		std::istringstream iss(line);
		std::string username, encryptedPass;
		if (iss >> username >> encryptedPass) {
			count++;
			std::cout << count << "	" << username << "		" << encryptedPass << std::endl;
		}
	}
	file.close();
	std::cout << "\n共 " << count << " 个注册用户。" << std::endl;
}
