#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <optional>

using namespace std;

static const string code = "roygbv";

optional<string> reorder(const string& route, const string& program) {
    if(route.size() == 0 || program.size() == 0) return {};

    string schema = program.substr(1, program.size() - 1);
    schema += program[0];

    unordered_map<char, int> mapping;
    for(int i = 0; i < schema.size(); i++) {
        mapping[schema[i]] = i;
    }

    vector<string> subcomponents(program.size(), {""});
    for(auto& c : route) {
        if(!mapping.count(c)) return {}; 
        subcomponents[mapping[c]] += c;
    }

    ostringstream oss;
    for(int i = subcomponents.size() - 1; i >= 0; i--) {
        oss << subcomponents[i];
    }

    return oss.str();
}

unordered_map<char, unordered_map<char, int>> to_map(const string& program) {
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
        cout << "Error: input.txt required" << endl;
        return -1;
    }

    auto map = to_map(code);

    string filename = argv[1];
    fstream f(filename, f.in);
    if(!f.is_open()) {
        cout << "Error: file could not be opened using provided path" << endl;
        return -1;
    }

    int distance = 0;

    // // Part 1
    // char first = 'r';
    // char second = 'r';

    // char in;
    // while(f >> second && !f.eof()) {
    //     distance += map[first][second];
    //     first = second;
    // }

    // Part 2
    ostringstream input;

    char in;
    while(f >> in) {
        input << in;
    }

    optional<string> reordered = reorder(input.str(), code);
    if(!reordered) {
        cout << "Error: reordering" << endl;
        return -1;
    }

    char first = 'r';
    for(auto& second : *reordered) {
        distance += map[first][second];
        first = second;
    }

    ofstream o("output.txt");
    o << argv[1] << ": " << distance;

    return 0;
}