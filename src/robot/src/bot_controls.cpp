#include "robot/bot_controls.hpp"

void Robot::discover_tile(const Position& pos, const Position& real_pos){
    map_memo.insert({pos, 
                (map[real_pos.y][real_pos.x] == ' ') ? TileState::EMPTY : TileState::WALL});

    mind_map[pos.y][pos.x] = ((map[real_pos.y][real_pos.x] == ' ') ? ' ' : '#');
}

void Robot::resize_map(const Direction& dir){
    if(dir == Direction::LEFT){
        if(virtual_position.x - 1 == 0){
            for (int i = 0; i < mind_map.size(); i++)mind_map[i].insert(mind_map[i].begin(), ' ');
            this->virtual_position.x += 1;

            std::unordered_map<Position, TileState, PositionHash> new_map;

            for(const auto &pair : map_memo){
                Position new_pos{pair.first.y, pair.first.x + 1};

                new_map.insert({new_pos, pair.second});
            }

            map_memo = std::move(new_map);
        }
    }

    else if(dir == Direction::UP){
        if(virtual_position.y - 1 == 0){
            mind_map.insert(mind_map.begin(), std::vector <char>(mind_map[virtual_position.y].size(), ' '));
            virtual_position.y += 1;
            std::unordered_map<Position, TileState, PositionHash> new_map;

            for(const auto &pair : map_memo){
                Position new_pos{pair.first.y + 1, pair.first.x};

                new_map.insert({new_pos, pair.second});
            }
            map_memo = std::move(new_map);
        }
    }

    else if(dir == Direction::RIGHT){
        if(virtual_position.x + 1 == mind_map[virtual_position.y].size() - 1)for(int i = 0; i < mind_map.size(); i++)mind_map[i].push_back(' ');
    }
    

    else if(dir == Direction::DOWN){
        if(virtual_position.y + 1 == mind_map.size() - 1)mind_map.push_back(std::vector <char>(mind_map[virtual_position.y].size(), ' '));
    }
    else{
        std::cout << "\nsome error\n";
    }
}

Robot::Robot(){
    this->virtual_position = {2, 2};
    this->current_position = {2, 2};

    //insert sekeliling ke map memo dulu. biar ga error PENTINGGG!!!!!!!!!!!!!!!
    for(const Position& offset : offsets){
        Position p{
            virtual_position.y + offset.y,
            virtual_position.x + offset.x
        };

        map_memo.insert({p, map[p.y][p.x] == ' ' ? TileState::EMPTY : TileState::WALL});
    }
}

void Robot::move(const Direction& dir){
    std::array<Position, 3> offset;
    switch(dir){
        case Direction::LEFT : offset = movement_offsets[0]; break;
        case Direction::RIGHT : offset = movement_offsets[1]; break;
        case Direction::UP : offset = movement_offsets[2]; break;
        case Direction::DOWN : offset = movement_offsets[3]; break;
    }

    auto iterator = map_memo.find({virtual_position.y + offset[0].y, virtual_position.x + offset[0].x});
    if(iterator->second != TileState::WALL){
        //std::cout << "\na";
        this->virtual_position.x += offset[0].x;
        this->virtual_position.y += offset[0].y;
        this->current_position.x += offset[0].x;
        this->current_position.y += offset[0].y;

        for(int i = 0; i < offset.size(); i++){
            if(map_memo.find({virtual_position.y + offset[i].y, virtual_position.x + offset[i].x}) == map_memo.end()){
                discover_tile({virtual_position.y + offset[i].y, virtual_position.x + offset[i].x}, {current_position.y + offset[i].y, current_position.x + offset[i].x});
            }
        }
        resize_map(dir);
    }
    else return;
}

void Robot::print(){
    for(int i = 0; i < mind_map.size(); i++){
        for(int j = 0; j < mind_map[i].size(); j++){
            auto iterator = map_memo.find(Position{i, j});
            if(iterator == map_memo.end()) std::cout << '?';
            else if(i == virtual_position.y && j == virtual_position.x)std::cout << 'o';
            else{
                TileState state = iterator->second;
                std::cout << ((state == TileState::WALL) ? '#' : ' ');
            }
            //else std::cout << mind_map[i][j];
        }
        std::cout << "                                      ";
        std::cout << '\n';
    }
    std::cout << "x : " << mind_map[virtual_position.y].size() << "                 ";
    std::cout << "\ny : " << mind_map.size() << "                         ";
    //std::cout << "\npos x : " << this->current_position.x;
    //std::cout << "\npos y : " << this->current_position.y;
    std::cout << "\npos x virt : " << this->virtual_position.x << "                         ";
    std::cout << "\npos y virt : " << this->virtual_position.y << "                     \n";
}