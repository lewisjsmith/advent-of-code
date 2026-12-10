#include <string>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <queue>

int main(int argc, char* argv[]) {

    if(argc != 2) {
        std::cout << "input path required on call" << std::endl; 
        return -1;
    }

    std::string filename(argv[1]);
    std::fstream f{filename, f.in};

    if(!f.is_open()) {
        std::cout << "file failed to open on given path" << std::endl; 
        return -1;
    }

    /*
        Comparison function  orders the first argument on top of the second if true
        Whilst the priority queue reverses that order
    */

    std::unordered_map<int, int> fmap;

    std::string in;
    while(std::getline(f, in)) {
        int n = std::stoi(in);
        fmap[n] += 1;
    }

    // Part 1
    // auto cmp = [](std::pair<int, int> a, std::pair<int, int> b){return a.first < b.first;};
    // Part 2
    auto cmp = [](std::pair<int, int> a, std::pair<int, int> b){return a.first > b.first;};
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, decltype(cmp)> pq(cmp);
    for(auto kv : fmap) {
        pq.push({kv.second, kv.first});
    }

    int product = 1;
    for(int i = 0; i < 3; i++) {
        product *= pq.top().second;
        pq.pop();
    }

    std::ofstream of("output.txt");
    of << product;

    return 0;
}

/*
    Time complexity:
    - n for map insertion step
    - nlog(n) for priority queue insertion step
    = n(log(n)) time complexity

    A more optimum solution:
    - Most frequent, min-heap and remove the top when a frequency larger than the top arrives
    - Least frequent, max-heap and remove the top when a lwoer frequency arrives
    - However, the puzzle doesn't specify tie-breaks and this influences the end product
*/
