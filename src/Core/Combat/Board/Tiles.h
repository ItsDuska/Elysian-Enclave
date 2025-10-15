#pragma once
#include <cstdint>

namespace fight
{

    enum TileFlags : uint8_t {
        NONE = 0,
        WALKABLE = 1 << 0,
        FIRE = 1 << 1,
        POISON = 1 << 2,
        SPIDER_WEB = 1 << 3,
        TALL_GRASS = 1 << 4, // TODENNÄKÖISESTI SLOWNESS KAIT
        WATER = 1 << 5,
        OIL = 1 << 6,
        MOVABLE = 1 << 7 // TÄÄ POIS KOSKA SE VOIS OLLA ENTITY MIELUUMMI
    };


    struct Tile
    {
        Tile(uint8_t data)
            : data(data)
        {
        }

        bool hasFlag(TileFlags flag) const
        {
            return (data & flag) != 0;
        }

        void setFlag(TileFlags flag)
        {
            data |= flag;
        }
        void removeFlag(TileFlags flag)
        {
            data &= ~flag; 
        }

    private:
        uint8_t data;
    };

    
}
