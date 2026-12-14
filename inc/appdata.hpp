#pragma once

#include "objects/cursor.hpp"

struct VitaFNAF1Data
{
    int night = 1;
    Game::Objects::Cursor o_cursor;
};

enum Trophy : int32_t
{
    EmployeeOfTheWeek = 0,    // 000 - Platinum (auto-unlocked by OS)
    OneNightAtFreddys = 1,    // 001 - Survive night 1
    TwoNightsAtFreddys = 2,   // 002 - Survive night 2
    ThreeNightsAtFreddys = 3, // 003 - Survive night 3
    FourNightsAtFreddys = 4,  // 004 - Survive night 4
    FiveNightsAtFreddys = 5,  // 005 - Survive night 5
    WeekendShift = 6,         // 006 - Survive night 6
    TheKingOfFnaf = 7,        // 007 - Complete 20/20/20/20 mode
    BiteOf87 = 8,             // 008 - Find the secret code
    Honk = 9,                 // 009 - Click Freddy's nose
    Lucky = 10,               // 010 - Survive with 0% power
    YoureFired = 11           // 011 - Get jumpscared
};
