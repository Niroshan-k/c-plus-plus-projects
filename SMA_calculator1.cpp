#include <iostream>
#include <fstream> // file stream: for read files
#include <sstream> // string stream: to help parse each line of the file
#include <string> // handle text
#include <vector> // store price data
#include <iomanip> // format output nicely

using namespace std;

struct PriceData {
	string date;
	double price;
};

//SMA
void calculateSMA(const vector<PriceData>& history, int windowSize) {
	cout << "\n--- " << windowSize << "-Day SMA ---" << endl;

	for (int i = windowSize - 1; i < history.size(); ++i) {
		double sum = 0.0;
		//inner loop sum up he ' windowSize' days
		for (int j = 0; j < windowSize; ++j) {
			// (i-j) gives us: i, i-1, i-2, ...
			sum += history[i - j].price;
		}

		double sma = sum / windowSize;

		cout << "Date: " << history[i].date
			<< ", Price: " << fixed << setprecision(2) << history[i].price
			<< ", SMA:" << sma << endl;
	}
}

int main() {
	std::vector<PriceData> priceHistory;
	string filename = "prices.csv";
	ifstream file(filename);

	if (!file.is_open()) {
		cerr << "Error: could not open file" << filename << endl;
		return 1; // exit with an error 
	}

	string line;

	// 1. read and skip the header line ( data, price)
	getline(file, line);

	// 2. read the rest of the file
	while (getline(file, line)) {
		stringstream ss(line); // create a string stream from the line
		string dataStr;
		string priceStr;

		// 3. parse the line (split by comma)
		getline(ss, dataStr, ',');
		getline(ss, priceStr, ',');

		//4. create your pricedata object and store it
		PriceData data;
		data.date = dataStr;
		data.price = stod(priceStr); // stod -> string to double

		priceHistory.push_back(data);
	}

	file.close();

	cout << "successfully read" << priceHistory.size() << " data points" << endl;

	int smaWindow = 5;
	calculateSMA(priceHistory, smaWindow);

	return 0;
}