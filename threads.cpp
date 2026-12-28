#include<iostream>
#include<fstream>
#include<vector>
#include<random>
#include<Windows.h>
#include<chrono>
#include<string>

using namespace std;

///////////////////////////////////////////////////////////////

struct condition {
	int first;
	int middle;
	int last;
};

struct fileData {
	int numNames = 0;
	int numConditions = 0;
	vector<string> names;
	vector<float> heights;
	vector<condition> conditions;
};

struct bestOrder {
	int paradox = 0;
	vector<float> heightsOrder;
	int childeIndex = 0;
};

///////////////////////////////////////////////////////////////

fileData readMainFile();
int extractNumFromConditon(string);
bool timer(int);
bestOrder findBestAnswer(int, int, vector<bestOrder>);
void menu();
void printBestOrder();
void printFullOrders();
void printAllParadox();

///////////////////////////////////////////////////////////////

DWORD WINAPI workerThread(LPVOID );
vector<float> shuffleHeightsSorting(fileData, vector<int>&, mt19937&);
int randMaker(int, mt19937&);
bool checkUsedIndex(int, vector<int>&);
bool findInVector(int, vector<int>&);


///////////////////////////////////////////////////////////////

fileData dataa;
volatile bool timerFlag = true;
vector<bestOrder> fullResult;
bestOrder bestAnswer;

///////////////////////////////////////////////////////////////

int main() {

	 dataa = readMainFile();


	SYSTEM_INFO core;
	GetSystemInfo(&core);
	int logicalProcess = core.dwNumberOfProcessors;


	int timeAsSecond = 0;
	cout << "inpt a time for run (seconds):\n";
	cin >> timeAsSecond;
	system("cls");

	fullResult.resize(logicalProcess);
	vector<int> threadIndex;
	threadIndex.resize(logicalProcess);
	vector<HANDLE> hThreads;

	for (int i = 0;i < logicalProcess;i++) {

		threadIndex[i] = i;
	
		HANDLE hThread = CreateThread(NULL, 0, workerThread, &threadIndex[i], 0, NULL);

		if (hThread == NULL) {
			cout << "CreateThread failed for thread " << i << endl;
			return 1;
		}

		hThreads.push_back(hThread);
	}

	int tempTime = timeAsSecond;
	while (timer(timeAsSecond)) {

		cout << "loading    ( " << tempTime << " sec ) ";
		tempTime--;
		if (tempTime == 0)break;
		Sleep(1000);
		system("cls");

		cout << "loading.   ( " << tempTime << " sec ) ";
		tempTime--;
		if (tempTime == 0)break;
		Sleep(1000);
		system("cls");

		cout << "loading..  ( " << tempTime << " sec ) ";
		tempTime--;
		if (tempTime == 0)break;
		Sleep(1000);
		system("cls");

		cout << "loading... ( " << tempTime << " sec ) ";
		tempTime--;
		if (tempTime == 0)break;
		Sleep(1000);
		system("cls");

	}
	system("cls");

	timerFlag = false;

	for (int i = 0; i < logicalProcess; i++) {
		WaitForSingleObject(hThreads[i], INFINITE);
		CloseHandle(hThreads[i]);
	}

	bestAnswer = findBestAnswer(logicalProcess, dataa.numConditions, fullResult);

	menu();

	return 0;
}

///////////////////////////////////////////////////////////////

fileData readMainFile() {

	ifstream file("main.txt");

	if (!file) {
		cout << "we have a problem when trying open file....";
		exit(-1);
	}
	fileData data;

	int numNames, numConditions;

	file >> numNames;
	file >> numConditions;
	string name;
	float height;

	string cond;

	data.numNames = numNames;
	data.numConditions = numConditions;

	for (int i = 0; i < numNames; ++i) {
		file >> name;
		data.names.push_back(name);
	}

	for (int i = 0; i < numNames; ++i) {
		file >> height;
		data.heights.push_back(height);
	}

	for (int i = 0; i < numConditions; ++i) {
		condition c;
		file >> cond;
		c.first = extractNumFromConditon(cond);

		file >> cond;
		c.middle = extractNumFromConditon(cond);

		file >> cond;
		c.last = extractNumFromConditon(cond);

		data.conditions.push_back(c);
	}
	file.close();
	return data;
}

int extractNumFromConditon(string str) {

	return stoi(str.substr(1));

}

bool timer(int seconds)
{
	static bool started = false;
	static auto start = chrono::steady_clock::now();

	if (!started) {
		start = chrono::steady_clock::now();
		started = true;
	}

	auto pass = chrono::steady_clock::now() - start;

	if (pass < chrono::seconds(seconds))
		return true;

	started = false;
	return false;
}

bestOrder findBestAnswer(int childeCount, int mostParadox, vector<bestOrder> fullResualt)
{
	bestOrder bestAnswer;
	bestAnswer.paradox = mostParadox + 1;
	int bestIndex = -1;
	for (int i = 0;i < childeCount;i++) {
		if (fullResualt[i].paradox < bestAnswer.paradox) {
			bestAnswer.paradox = fullResualt[i].paradox;
			bestIndex = i;
		}
	}
	if (bestIndex == -1) {
		cout << "ERR_404.............";
		exit(-1);
	}

	bestAnswer.heightsOrder = fullResualt[bestIndex].heightsOrder;
	bestAnswer.childeIndex = bestIndex;
	return bestAnswer;
}

void menu() {

	while (1)
	{
		cout << "the lowest paradox = >> " << bestAnswer.paradox << " <<\n\n";

		cout << "1. Show the best heights order\n";
		cout << "2. show full childes heights orders\n";
		cout << "3. show paradox for each childe\n";
		cout << "0. Exit\n";
		int menuIndex = 0;
		cin >> menuIndex;
		switch (menuIndex)
		{
		case 1:printBestOrder();break;
		case 2:printFullOrders();break;
		case 3:printAllParadox();break;
		case 0:exit(0);
		default:
			cout << "Invalid index choice....\n";
			break;
		}
	}
}

void printBestOrder() {
	system("cls");
	cout << "the best heights order from childe >>" << bestAnswer.childeIndex << "<< is :\n";
	for (int i = 0;i < bestAnswer.heightsOrder.size();i++) {
		cout << "A" << i << " = >>" << bestAnswer.heightsOrder[i] << "<<\n ";
	}
	system("pause");
	system("cls");
}

void printFullOrders() {
	system("cls");
	cout << "the full heights orders are :\n";
	for (int i = 0;i < fullResult.size();i++) {
		cout << "child " << i << " with " << fullResult[i].paradox << " paradox :\n";
		for (int j = 0;j < fullResult[i].heightsOrder.size();j++) {
			cout << "A" << j << " = >>" << fullResult[i].heightsOrder[j] << "<<\n ";
		}
		cout << "\n\n";
	}
	system("pause");
	system("cls");
}

void printAllParadox() {
	system("cls");
	cout << "the paradox for each childe  :\n";
	for (int i = 0;i < fullResult.size();i++) {
		cout << "child (" << i << ") with ->>" << fullResult[i].paradox << "<<- paradox \n";
		cout << "\n";
	}
	system("pause");
	system("cls");

}

///////////////////////////////////////////////////////////////

DWORD WINAPI workerThread(LPVOID Param) {
	int threadIndex = *(int*)Param;
	vector<int> INDEX;
	random_device ran;
	mt19937 gen(ran());

	vector<float> shuffledHeights = dataa.heights;
	bestOrder answer;

	answer.childeIndex = threadIndex;
	answer.paradox = dataa.numConditions + 1;
	answer.heightsOrder = dataa.heights;

	while (timerFlag) {
		int paradox = 0;
		shuffledHeights = shuffleHeightsSorting(dataa,INDEX,gen);

		for (int i = 0;i < dataa.numConditions;i++)
		{
			float HF = shuffledHeights[dataa.conditions[i].first];
			float HM = shuffledHeights[dataa.conditions[i].middle];
			float HL = shuffledHeights[dataa.conditions[i].last];

			bool isOk = (HF < HM && HM < HL) || (HL < HM && HM < HF);

			if (!isOk) {
				paradox++;
			}
		}
		if (paradox < answer.paradox) {
			answer.paradox = paradox;
			answer.heightsOrder = shuffledHeights;
		}
		if (answer.paradox == 0) {
			break;
		}
	}
	fullResult[threadIndex] = answer;
	return 0;

}

vector<float> shuffleHeightsSorting(fileData data , vector<int>& INDEX, mt19937& gen)
{
	int index = 0;
	vector<float>shuffledData;
	for (int i = 0;i < data.numNames;i++) {
		do {
			index = randMaker(data.numNames,gen);

		} while (checkUsedIndex(index,INDEX));
		shuffledData.push_back(data.heights[index]);
	}
	INDEX.clear();
	return shuffledData;
}

int randMaker(int max,  mt19937& gen)
{

	uniform_int_distribution<int> dist(0, max - 1);
	int randNum = dist(gen);
	return randNum;
}

bool checkUsedIndex(int index, vector<int>& INDEX)
{
	if (findInVector(index,INDEX)) {
		return true;
	}
	else {
		INDEX.push_back(index);
		return false;
	}

}

bool findInVector(int index , vector<int>& INDEX)
{
	for (int i = 0;i < INDEX.size();i++) {
		if (INDEX[i] == index) {
			return true;
		}
	}
	return false;
}


