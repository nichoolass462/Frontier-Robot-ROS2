#include <vector>

extern const std::vector<std::vector<char>> map;


struct Position{
    int y;
    int x;

    bool operator==(const Position& other) const{
        return x == other.x && y == other.y;
    }
};

struct PositionHash{
    std::size_t operator()(const Position& other) const{
        return (std::hash<int>{}(other.x) ^ std::hash<int>{}(other.y) << 1);
    }
};

enum class TileState{
    EMPTY, 
    WALL
};

enum class Direction{
    LEFT,
    RIGHT, 
    UP, 
    DOWN    
};
