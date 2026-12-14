#include <iostream>
#include <string>
#include "perft.h"
#include <charconv>
#include <cstdint>
#include <vector>
#include <utility>
#include <system_error>
using namespace std;

int main(int argc, char* argv[]) {

    if(argc == 1){
        cout << "Shatranj One Chess Engine\n";
        cout << "Version: 0.1\n";
        return 0;
    }

    if(argc != 3){
        cerr << "Usage: shatranj-one.exe divide <depth>\n";
        return 1;
    }

    string command = argv[1];
   
    if(command != "divide"){
        cerr << "Invalid command\n";
        return 1;
    }
     string depthStr = argv[2];
int depth = 0;

auto result = from_chars(
    depthStr.data(),
    depthStr.data() + depthStr.size(),
    depth
);

if(result.ec != errc{} ||
   result.ptr != depthStr.data() + depthStr.size() ||
   depth < 1){
    cerr << "Invalid depth\n";
    return 1;
}
     Position pos;

if(!pos.loadFEN("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1")){
    cerr << "Failed to load starting position\n";
    return 1;
}
auto results = perftDivide(pos, depth);
   
 uint64_t totalNodes = 0;
    for(const auto& [move, count] : results){
        cout << move << ": " << count << endl;
        totalNodes += count;
    }
    cout << "Total nodes: " << totalNodes << endl;

    return 0;
}