#pragma once

enum class pieceType
{
    wPawn,
    wBishop,
    wKnight, 
    wRook, 
    wQueen, 
    wKing,

    bPawn, 
    bBishop,
    bKnight,
    bRook, 
    bQueen, 
    bKing
};

enum class color
{
    black,
    white
};

enum class menuType
{
    start,
    game,
    multiplayer,
    lan,
    online,
    pause,
    end
};

enum class actionType
{
    toSingleplayerGame,
    toMultiplayerMenu,
    toLANmenu, 
    toOnlinemenu,
    preferWhite, 
    preferBlack,
    resume,
    restart,
    exit
};

enum class gameType
{
    single,
    multi
};
