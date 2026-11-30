#include <vector>
#include <string>
#include <iostream>
#include <thread>
#include <chrono>
#include <random>
#include <unordered_map>
#include <array>
#include <utility>

#include "map.hpp"

class Robot{
    private :
        std::vector <std::vector<char>> mind_map = {
            {' ', '?', '?', '?', ' '},
            {'?', ' ', ' ', ' ', '?'},
            {'?', ' ', ' ', ' ', '?'},
            {'?', ' ', ' ', ' ', '?'},
            {' ', '?', '?', '?', ' '}
        };
        
        const std::array<Position, 9> offsets{{
            { 0,  0},//self
            { 0, -1},//kiri
            { 0,  1},//kanan
            {-1,  0},//atas
            { 1,  0},//bawah
            {-1, -1},//kiri atas
            { 1, -1},//kiri bawah
            {-1,  1},//kanan atas
            { 1,  1}//kanan bawah
        }};
        
        const std::array<Position, 3> left_offsets{{{0, -1}, {-1, -1}, {1, -1}}};
        const std::array<Position, 3> right_offsets{{{0, 1}, {-1, 1}, {1, 1}}};
        const std::array<Position, 3> up_offsets{{{-1, 0}, {-1, -1}, {-1, 1}}};
        const std::array<Position, 3> down_offsets{{{1, 0}, {1, 1}, {1, -1}}};
        
        const std::array<std::array<Position, 3>, 4> movement_offsets{{
            left_offsets,
            right_offsets,
            up_offsets,
            down_offsets
        }};

        std::unordered_map<Position, TileState, PositionHash> map_memo;

        void discover_tile(const Position& pos, const Position& real_pos);

        void resize_map(const Direction& dir);

    public :
        Position virtual_position;
        Position current_position;

        Robot();
        void move(const Direction& dir);
        void print();
};