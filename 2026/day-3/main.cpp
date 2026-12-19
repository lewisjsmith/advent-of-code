#include <string>
#include <fstream>
#include <iostream>
#include <vector>
#include <utility>
#include <set>

// const int mode = 1;
const int mode = 2;

std::pair<int, int> getCoord(std::size_t width, std::size_t position) {
    std::pair<int, int> coords = {};
    coords.first = position % width;
    coords.second = position / width;
    return coords;
}

int getPosition(std::size_t width, std::pair<int, int> coords) {
    return (width * coords.second) + coords.first;
}

int main(int argc, char* argv[]) {

    if(argc != 2) {
        std::cout << "Include input path in execution call" << std::endl;
        return -1;
    }

    std::string filename = argv[1];

    std::fstream f(filename, f.in);
    if(!f.is_open()) {
        std::cout << "Filepath failed to open" << std::endl;
        return -1;
    }

    std::string line;
    std::vector<bool> grid;
    std::size_t width = 0;

    while(std::getline(f, line)) {
        for(auto& c : line) {
            if(c == '#') grid.push_back(true);
            else grid.push_back(false);
            if(!width) width = line.size();
        }
    }

    std::set<std::pair<int, int>> pairs; 

    for(int i = 0; i < grid.size(); i++) {
        if(!grid[i]) continue;
        for(int j = i+1; j < grid.size(); j++) {
            if(!grid[j]) continue;
            pairs.insert(std::pair<int, int>{i, j});
        }
    }

    int counter = 0;

    for(auto& p : pairs) {
        int left = p.first;
        int right = p.second;
        std::pair<int, int> left_coords = getCoord(width, left);
        std::pair<int, int> right_coords = getCoord(width, right);

        int dx = right_coords.first - left_coords.first;
        int dy = right_coords.second - left_coords.second;
        if(mode == 1 && dy != 0 ) continue;

        std::pair<int, int> a;
        a.first = left_coords.first - dy;
        a.second = left_coords.second + dx;
        if(a.first < 0 || a.first >= width || a.second < 0 && a.second >= grid.size()/width) continue;
        int a_pos = getPosition(width, a);
        if(a_pos < 0 || a_pos > grid.size()) continue;

        std::pair<int, int> b;
        b.first = right_coords.first - dy;
        b.second = right_coords.second + dx;
        if(b.first < 0 || b.first >= width || b.second < 0 && b.second >= grid.size()/width) continue;
        int b_pos = getPosition(width, b);
        if(b_pos < 0 || b_pos > grid.size()) continue;

        if(grid[a_pos] && grid[b_pos]) counter++;
    }

    if(mode == 1) std::cout << counter << std::endl;
    if(mode == 2) std::cout << counter/2 << std::endl;

    return 0;
}
