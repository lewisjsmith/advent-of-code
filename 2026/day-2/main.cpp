#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>

using namespace std;

static const string code = "roygbv";

int main(int argc, char* argv[]) {

    if(argc != 2) {
        cout << "input.txt required" << endl;
    }

    unordered_map<char, unordered_map<char, int>> map;

    for(int i = 0; i < code.size(); i++) {
        int j = i + 1;
        for(int count = 0; count < code.size(); count++) {
            if(j == code.size()) j = 0;
            map[code[i]][code[j]] = count + 1;
            j++;
        }
    }

    string filename = argv[1];
    fstream f(filename, f.in);

    int distance = 0;

    char first = 'r';
    char second = 'r';

    char in;
    while(f >> second && !f.eof()) {
        distance += map[first][second];
        first = second;
    }

    ofstream o("output.txt");
    o << argv[1] << ": " << distance;

    return 0;
}