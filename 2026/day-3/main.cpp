#include <string>
#include <fstream>
#include <iostream>

#include <vector>
#include <utility>

// class Point {
//     public:
//     Point(int width, int length, int start) : 
//         width_(width),
//         length_(length), 
//         need(start + length_ - 1), 
//         point(2) {};

//     int need;
//     int point;

//     bool update() {
//         if(point == 4) return true;
//         else if(point == 2) {
//             need += (length_ - 1)*width_;
//         } else {
//             need += (length_ - 1); 
//         }
//         point++;
//         return false;
//     }

//     private:
//     int width_;
//     int length_;
// };

typedef std::vector<std::pair<int, int>> Cell;
typedef std::vector<Cell> Row;
typedef std::vector<Row> Board;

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

    /*
        Collections of four points, equidistant through modulo calculation
        Idea #1: boolean array of all possible outputs and count true
        Idea #2: per row as "starts", add "next points" to be aware of, stored as a pair, look for first value, second is 2-4 and is "square-aware"
    */

    std::vector<std::vector<std::vector<std::pair<int, int>>>> board;

    int square_count = 0;

    std::string line;
    std::size_t row = 0;
    while(std::getline(f, line)) {

        int row_width = line.size();

        while(row >= board.size()) board.push_back(Row(row_width));
        std::vector<int> square_starts = {};

        for(int col = 0; col < row_width; col++) {
            if(line[col] != '#') continue;

            int position = (row*row_width) + col;

            while(row >= board.size()) board.push_back(Row(row_width));

            for(auto& start : square_starts) {
                int square_width = col - start;
                while(row + square_width >= board.size()) board.push_back(Row(row_width));
                board[row + square_width][start].push_back(std::pair<int, int>{3, square_width});
            }

            for(auto& pair : board[row][col]) {
                if(pair.first == 3) {
                    board[row][col + pair.second].push_back(std::pair<int, int>{4, pair.second});
                } else if(pair.first == 4) {
                    square_count += 1;
                }
            }

            square_starts.push_back(col);
        }

        row++;
    }
    
    std::cout << square_count << std::endl;

    return 0;
}