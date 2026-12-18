#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

static const string code = "roygbv";

string rearrange(string route, string program) {

    string reorder = program.substr(1, program.size() - 1);
    reorder += program[0];

    unordered_map<char, int> mapping;
    for(int i = 0; i < reorder.size(); i++) {
        mapping[reorder[i]] = i;
    }

    vector<string> subcomponents(program.size(), {""});
    for(auto& c : route) {
        ostringstream oss;
        oss << subcomponents[mapping[c]] << c;
        subcomponents[mapping[c]] = oss.str();
    }

    ostringstream oss;
    for(int i = subcomponents.size() - 1; i >= 0; i--) {
        oss << subcomponents[i];
    }

    return oss.str();
}

unordered_map<char, unordered_map<char, int>> to_map(string program) {
    unordered_map<char, unordered_map<char, int>> map;

    for(int i = 0; i < program.size(); i++) {
        int j = i + 1;
        for(int count = 0; count < program.size(); count++) {
            if(j == program.size()) j = 0;
            map[program[i]][program[j]] = count + 1;
            j++;
        }
    }

    return map;
}

int main(int argc, char* argv[]) {

    if(argc != 2) {
        cout << "input.txt required" << endl;
    }

    auto map = to_map(code);

    string filename = argv[1];
    fstream f(filename, f.in);

    int distance = 0;

    // char first = 'r';
    // char second = 'r';

    // char in;
    // while(f >> second && !f.eof()) {
    //     distance += map[first][second];
    //     first = second;
    // }

    ostringstream input;

    char in;
    while(f >> in && !f.eof()) {
        input << in;
    }

    string reordered = rearrange(input.str(), code);

    char first = 'r';
    for(auto& second : reordered) {
        distance += map[first][second];
        first = second;
    }

    ofstream o("output.txt");
    o << argv[1] << ": " << distance;

    return 0;
}