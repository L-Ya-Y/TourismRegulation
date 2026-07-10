#include"TourismPredictor.h"
#include<iostream>
#include<filesystem>

float DataProcessor::getGenderValue(const std::string& gender) {
	if (gender.find("男") != std::string::npos)return 1.0f;
	if (gender.find("女") != std::string::npos)return 0.0f;
	return 0.5f;
}

float DataProcessor::getWeatherValue(const std::string& weather) {
	if (weather=="晴")return 1.0f;
	if (weather == "多云")return 2.0f;
	if (weather == "阴")return 3.0f;
	if (weather == "雨")return 4.0f;
	if (weather == "雪")return 5.0f;
	return 0.0f;
}

float DataProcessor::getSpotValue(const std::string& spotname) {
	auto it = spotNameMap.find(spotname);
	if (it!=spotNameMap.end()) return it->second;
	spotNameMap[spotname] = nextSpotId;
	return nextSpotId++;
}

std::tuple<torch::Tensor, torch::Tensor> DataProcessor::loadAndProcessData(const std::string& filename) {
	std::ifstream file(filename);
	if (!file.is_open())throw std::runtime_error("无法打开数据文件："+filename);
	std::vector<float> inputData, targetData;
	std::string line;
	std::getline(file,line);
	while (std::getline(file,line)) {
		std::stringstream ss(line);std::string token;std::vector<std::string> row;
		while (std::getline(ss, token, ',')) row.push_back(token);
		if (row.size() < 10)continue;
		try {
			inputData.insert(inputData.end(), { getGenderValue(row[1]), std::stof(row[2]), std::stof(row[3]),
				getSpotValue(row[4]), getWeatherValue(row[5]) });
			targetData.insert(targetData.end(), { std::stof(row[7]), std::stof(row[8]), std::stof(row[9]) });
		}
		catch (...) {}
	}
	auto xTensor = torch::from_blob(inputData.data(), { (int64_t)inputData.size() / 5, 5 }, torch::kFloat32).clone();
	auto yTensor = torch::from_blob(targetData.data(), { (int64_t)targetData.size() / 3, 3 }, torch::kFloat32).clone();
	std::cout << "数据加载成功! 样本数: " << xTensor.size(0) << std::endl;
	return { xTensor, yTensor };
}

void ModelTrainer::trainAndSave(TourismPredictor& model,const std::string& csvPath,const std::string& savePath,int epochs) {
	DataProcessor processor;
	auto [xTrain, yTrain] = processor.loadAndProcessData(csvPath);

	torch::optim::Adam optimizer(model->parameters(),torch::optim::AdamOptions(1e-3));
	torch::nn::MSELoss criterion;

	std::cout << "开始训练模型..." << std::endl;
	model->train();
	for (int epoch = 0;epoch < epochs;++epoch) {
		optimizer.zero_grad();
		torch::Tensor prediction = model->forward(xTrain);
		torch::Tensor loss = criterion(prediction,yTrain);
		loss.backward();
		optimizer.step();
		if ((epoch+1)%20==0) {
			std::cout << "Epoch[" << epoch + 1 << "/" << epochs << "], Loss:" << loss.item<float>() << std::endl;
		}
	}
	torch::save(model,savePath);
	std::cout << "训练完成！模型参数已保存至：" << savePath << std::endl;
}

bool ModelTrainer::loadModel(TourismPredictor& model,const std::string& savePath) {
	if (!std::filesystem::exists(savePath)) {
		std::cout << "未找到已训练的模型参数文件（"<<savePath <<"），请先进行训练。" <<std::endl;
		return false;
	}
	try {
		torch::load(model,savePath);
		std::cout << "成功加载已训练的模型！" << std::endl;
		return true;
	}
	catch(const std::exception& e){
		std::cerr << "加载模型失败：" << e.what() << std::endl;
		return false;
	}
}
std::tuple<torch::Tensor, torch::Tensor> DataProcessor::loadAndProcessUserData(const std::string& filename, const std::string& username) {
	std::ifstream file(filename);
	if (!file.is_open())throw std::runtime_error("无法打开数据文件："+filename);
	std::vector<float> inputData, targetData;
	std::string line;
	std::getline(file,line);
	while (std::getline(file,line)) {
		std::stringstream ss(line);std::string token;std::vector<std::string> row;
		while (std::getline(ss, token, ',')) row.push_back(token);
		if (row.size() < 10)continue;
		if (row[0] != username)continue;
		try {
			inputData.insert(inputData.end(), { getGenderValue(row[1]), std::stof(row[2]), std::stof(row[3]),
				getSpotValue(row[4]), getWeatherValue(row[5]) });
			targetData.insert(targetData.end(), { std::stof(row[7]), std::stof(row[8]), std::stof(row[9]) });
		}
		catch (...) {}
	}
	if (inputData.empty())throw std::runtime_error("用户 " + username + " 没有录入数据，请先录入旅游数据再训练模型。");
	auto xTensor = torch::from_blob(inputData.data(), { (int64_t)inputData.size() / 5, 5 }, torch::kFloat32).clone();
	auto yTensor = torch::from_blob(targetData.data(), { (int64_t)targetData.size() / 3, 3 }, torch::kFloat32).clone();
	std::cout << "用户 " << username << " 的数据加载成功! 样本数: " << xTensor.size(0) << std::endl;
	return { xTensor, yTensor };
}

void ModelTrainer::trainAndSaveForUser(TourismPredictor& model,const std::string& csvPath,const std::string& savePath,const std::string& username,int epochs) {
	DataProcessor processor;
	auto [xTrain, yTrain] = processor.loadAndProcessUserData(csvPath, username);

	torch::optim::Adam optimizer(model->parameters(),torch::optim::AdamOptions(1e-3));
	torch::nn::MSELoss criterion;

	std::cout << "开始为用户 " << username << " 训练模型..." << std::endl;
	model->train();
	for (int epoch = 0;epoch < epochs;++epoch) {
		optimizer.zero_grad();
		torch::Tensor prediction = model->forward(xTrain);
		torch::Tensor loss = criterion(prediction,yTrain);
		loss.backward();
		optimizer.step();
		if ((epoch+1)%20==0) {
			std::cout << "Epoch[" << epoch + 1 << "/" << epochs << "], Loss:" << loss.item<float>() << std::endl;
		}
	}
	torch::save(model,savePath);
	std::cout << "训练完成！用户模型已保存至：" << savePath << std::endl;
}
