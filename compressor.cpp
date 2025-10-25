#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>
#include <string>

using namespace std;

// Mutex for synchronized console output
mutex mtx;

// Function to compress a part of the file
void compressPart(const vector<char>& input, vector<char>& output, size_t start, size_t end) {
    for (size_t i = start; i < end; ) {
        char current = input[i];
        size_t count = 1;
        while (i + count < end && input[i + count] == current && count < 255) {
            count++;
        }
        output.push_back(current);
        output.push_back(static_cast<char>(count));
        i += count;
    }
}

// Function to decompress a part of the file
void decompressPart(const vector<char>& input, vector<char>& output, size_t start, size_t end) {
    for (size_t i = start; i + 1 < end; i += 2) {
        char value = input[i];
        unsigned char count = static_cast<unsigned char>(input[i + 1]);
        for (unsigned char j = 0; j < count; j++) {
            output.push_back(value);
        }
    }
}

// Function to read file into memory
bool readFile(const string& filename, vector<char>& data) {
    ifstream file(filename, ios::binary);
    if (!file) return false;
    file.seekg(0, ios::end);
    size_t size = file.tellg();
    file.seekg(0);
    data.resize(size);
    file.read(data.data(), size);
    return true;
}

// Function to write data to a file
bool writeFile(const string& filename, const vector<char>& data) {
    ofstream file(filename, ios::binary);
    if (!file) return false;
    file.write(data.data(), data.size());
    return true;
}

int main() {
    cout << "Simple Multithreaded File Compressor/Decompressor\n";
    cout << "------------------------------------------------\n";
    cout << "1. Compress a file\n";
    cout << "2. Decompress a file\n";
    cout << "Choose (1 or 2): ";

    int choice;
    cin >> choice;

    string inputFile, outputFile;
    cout << "Enter input file name: ";
    cin >> inputFile;
    cout << "Enter output file name: ";
    cin >> outputFile;

    vector<char> inputData;
    if (!readFile(inputFile, inputData)) {
        cerr << "Error: Cannot open input file!\n";
        return 1;
    }

    // Split work into 4 threads
    int threadCount = 4;
    vector<thread> threads;
    vector<vector<char>> partialResults(threadCount);
    size_t partSize = inputData.size() / threadCount;

    cout << "Processing using " << threadCount << " threads...\n";

    if (choice == 1) { // Compress
        for (int t = 0; t < threadCount; t++) {
            size_t start = t * partSize;
            size_t end = (t == threadCount - 1) ? inputData.size() : start + partSize;
            threads.emplace_back(compressPart, cref(inputData), ref(partialResults[t]), start, end);
        }
    } else if (choice == 2) { // Decompress
        for (int t = 0; t < threadCount; t++) {
            size_t start = t * partSize;
            size_t end = (t == threadCount - 1) ? inputData.size() : start + partSize;
            threads.emplace_back(decompressPart, cref(inputData), ref(partialResults[t]), start, end);
        }
    } else {
        cerr << "Invalid choice!\n";
        return 1;
    }

    for (auto& th : threads) th.join();

    // Merge results
    vector<char> outputData;
    for (auto& part : partialResults)
        outputData.insert(outputData.end(), part.begin(), part.end());

    if (!writeFile(outputFile, outputData)) {
        cerr << "Error: Cannot write output file!\n";
        return 1;
    }

    cout << "Done! Output file: " << outputFile << endl;
    return 0;
}



