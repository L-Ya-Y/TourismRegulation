#include<iostream>
#include<string>
#include"utils.h"
#include"DataPredictorFunction.h"
#include"TourismPredictor.h"
#include"logRegulation.h"

const std::string MODEL_FILE = "models/tourism_model.pt";
const std::string DATA_FILE = "tourism_data.csv";

void showDataPredictionMenu() {
	std::cout << "================数据预测与模型训练===========" << std::endl;
	std::cout << "===               1. 模型训练             ===" << std::endl;
	std::cout << "===               2. 预测                 ===" << std::endl;
	std::cout << "===               3. 加载模型             ===" << std::endl;
	std::cout << "===               0. 退出                 ===" << std::endl;
	std::cout << "=============================================" << std::endl;
}

void trainModel() {
	TourismPredictor model;
	ModelTrainer trainer;
	DataProcessor processor;

	trainer.trainAndSave(model, DATA_FILE, MODEL_FILE, 1000);
	pauseScreen();
}

void PredictTour(const std::string& currentUser) {
	TourismPredictor model;
	ModelTrainer trainer;
	DataProcessor processor;
	if (!trainer.loadModel(model,MODEL_FILE)) {
		std::cout << "\n[警告] 未找到已训练的模型文件！\n";
		std::cout << "请先选择 [1. 模型训练] 进行训练。\n";
		logAction(currentUser, "数据预测", "模型未找到");
		pauseScreen();
		return;
	}

	printTitle("请输入您的旅行信息以方便模型预测");
	std::cout << "请输入性别（男/女）：";std::string genderStr;std::cin >> genderStr;
	std::cout << "请输入旅游月份（1-12）：";float month;std::cin >> month;
	std::cout << "请输入旅游年份（2000-2025）：";float year;std::cin >> year;
	std::cout << "请输入景点名称：";std::string spotStr;std::cin >> spotStr;
	std::cout << "请输入天气（晴/多云/阴/雨/雪）：";std::string weatherStr;std::cin >> weatherStr;

	float input_data[5] = {
		processor.getGenderValue(genderStr),
		month,
		year,
		processor.getSpotValue(spotStr),
		processor.getWeatherValue(weatherStr)
	};

	//模型推理
	model->eval();
	torch::NoGradGuard no_grad;

	auto input_tensor = torch::from_blob(input_data, { 1,5 }, torch::kFloat32).clone();
	auto output_tensor = model->forward(input_tensor);
	auto output = output_tensor.accessor<float, 2>();

	clearScreen();
	printTitle("预测结果");
	std::cout << "预估消费金额（元）：" << std::fixed << std::setprecision(2) << output[0][0] << std::endl;
	std::cout << "景区体验评分:" << output[0][1] << std::endl;
	std::cout << "景区周边评分：" << output[0][2] << std::endl;

	logAction(currentUser, "数据预测", "成功");
	pauseScreen();
}

void loadCurrentModel() {
	clearScreen();
	printTitle("加载已训练模型");

	TourismPredictor model;
	ModelTrainer trainer;

	if (trainer.loadModel(model, MODEL_FILE)) {
		std::cout << "\n[成功] 模型已成功加载！" << std::endl;
		std::cout << "模型文件: " << MODEL_FILE << std::endl;

		// 打印模型结构信息
		std::cout << "\n模型结构:" << std::endl;
		std::cout << "  输入层: 5 个特征 (性别/月份/年份/景点/天气)" << std::endl;
		std::cout << "  隐藏层1: 64 个神经元 (ReLU)" << std::endl;
		std::cout << "  隐藏层2: 32 个神经元 (ReLU)" << std::endl;
		std::cout << "  输出层: 3 个值 (预估消费/景区体验评分/景区周边评分)" << std::endl;
	} else {
		std::cout << "\n[提示] 未找到已训练的模型文件。" << std::endl;
		std::cout << "请先选择 [1. 模型训练] 来训练并保存模型。" << std::endl;
	}

	pauseScreen();
}

void PredictScores(const std::string& currentUser) {
	clearScreen();
	printTitle("预测景区评分");

	TourismPredictor model;
	ModelTrainer trainer;
	DataProcessor processor;

	std::string userModelFile = "models/tourism_model_" + currentUser + ".pt";
	if (!trainer.loadModel(model, userModelFile)) {
		std::cout << "\n[警告] 未找到您的个人模型文件！" << std::endl;
		std::cout << "请先选择 [3. 训练我的模型] 来训练您的专属模型。" << std::endl;
		logAction(currentUser, "预测景区评分", "模型未找到");
		pauseScreen();
		return;
	}

	std::cout << "请输入以下信息以预测景区评分：" << std::endl;
	std::cout << "请输入性别（男/女）："; std::string genderStr; std::cin >> genderStr;
	std::cout << "请输入旅游月份（1-12）："; float month; std::cin >> month;
	std::cout << "请输入旅游年份（2000-2025）："; float year; std::cin >> year;
	std::cout << "请输入景点名称："; std::string spotStr; std::cin >> spotStr;
	std::cout << "请输入天气（晴/多云/阴/雨/雪）："; std::string weatherStr; std::cin >> weatherStr;

	float input_data[5] = {
		processor.getGenderValue(genderStr),
		month,
		year,
		processor.getSpotValue(spotStr),
		processor.getWeatherValue(weatherStr)
	};

	model->eval();
	torch::NoGradGuard no_grad;

	auto input_tensor = torch::from_blob(input_data, { 1,5 }, torch::kFloat32).clone();
	auto output_tensor = model->forward(input_tensor);
	auto output = output_tensor.accessor<float, 2>();

	clearScreen();
	float spotScore = output[0][1];
	float surroundScore = output[0][2];
	float recommendIndex = spotScore * 0.6f + surroundScore * 0.4f;

	std::string stars;
	std::string level;
	if (recommendIndex >= 4.5f)      { stars = "★★★★★"; level = "强烈推荐"; }
	else if (recommendIndex >= 4.0f) { stars = "★★★★☆"; level = "推荐"; }
	else if (recommendIndex >= 3.0f) { stars = "★★★☆☆"; level = "一般"; }
	else if (recommendIndex >= 2.0f) { stars = "★★☆☆☆"; level = "不太推荐"; }
	else                             { stars = "★☆☆☆☆"; level = "不推荐"; }

	printTitle("预测结果");
	std::cout << "景点: " << spotStr << std::endl;
	std::cout << "景区体验评分: " << std::fixed << std::setprecision(2) << spotScore << std::endl;
	std::cout << "景区周边评分: " << surroundScore << std::endl;
	std::cout << "────────────────────────────" << std::endl;
	std::cout << "推荐指数: " << std::fixed << std::setprecision(2) << recommendIndex
	          << "  " << stars << " " << level << std::endl;
	std::cout << std::endl;
	std::cout << "（推荐指数 = 景区体验评分 × 0.6 + 景区周边评分 × 0.4）" << std::endl;

	logAction(currentUser, "预测景区评分", "成功");
	pauseScreen();
}

void trainUserModel(const std::string& currentUser) {
	clearScreen();
	printTitle("训练我的专属模型");

	TourismPredictor model;
	ModelTrainer trainer;

	std::string userModelFile = "models/tourism_model_" + currentUser + ".pt";

	try {
		trainer.trainAndSaveForUser(model, DATA_FILE, userModelFile, currentUser, 1000);
		logAction(currentUser, "训练个人模型", "成功");
	} catch (const std::exception& e) {
		std::cerr << "[错误] " << e.what() << std::endl;
		logAction(currentUser, "训练个人模型", "失败");
	}
	pauseScreen();
}
