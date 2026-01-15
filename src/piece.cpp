#include "labels.hpp"
#include "piece.hpp"

std::string piece::resDir = "res/";

piece::piece(pieceType pType, std::vector<int> pos)
: coords(pos), alive(true), active(false), selected(false)
{
    moveTexture.loadFromFile("res/move.png");
    int row;
    int column;
    switch (pType)
    {
        case pieceType::wPawn: //Pawn
        {
            moves = {{0, -1}, {0, -2}, {-1, -1}, {1, -1}}; //game is initialized from perspective of white player
            pieceTexture.loadFromFile(resDir + "bP.png");

            for (std::vector<int> move : moves)
            {
                auto sprite = std::make_unique<sf::Sprite>();

                row = coords[0] + move[0];
                column = coords[1] + move[1];

                sprite->setTexture(moveTexture);
                sprite->setPosition({row, column});
                moveSprites.emplace_back(sprite);
            }
        break;
        }
        case pieceType::bPawn:
        {
            moves = {{0, 1}, {0, 2}, {-1, 1}, {1, 1}};
            pieceTexture.loadFromFile(resDir + "bP.png");

            for (std::vector<int> move : moves)
            {
                auto sprite = std::make_unique<sf::Sprite>();

                row = coords[0] + move[0];
                column = coords[1] + move[1];

                sprite->setTexture(moveTexture);
                sprite->setPosition({row, column});
                moveSprites.emplace_back(sprite);
            }
            break;
        }

        case pieceType::wBishop: //Bishop
        {
            for (int i = 1; i <= 7; i++)
            {
                moves.push_back({i, i});
                moves.push_back({-i, i});
                moves.push_back({-i, -i});
                moves.push_back({i, -i});
            }
            pieceTexture.loadFromFile(resDir + "bB.png");
        break;
        }
        case pieceType::wKnight: //Knight
        {
            moves = {{1, 2}, {2, 1}, {-1, 2}, {-2, 1}, {-1, -2}, {-2, -1}, {1, -2}, {2, -1}}; 
            pieceTexture.loadFromFile(resDir + "bN.png");
        break;
        }
        case pieceType::wRook: //Rook
        {
            for (int i = 1; i <= 7; i++)
            {
                moves.push_back({i, 0});
                moves.push_back({-i, 0});
                moves.push_back({0, i});
                moves.push_back({0, -i});
            }
            pieceTexture.loadFromFile(resDir + "bR.png"); 
        break;
        }
        case pieceType::wQueen: //Queen 
        {
            for (int i = 1; i <= 7; i++)
            {
                moves.push_back({i, 0});
                moves.push_back({-i, 0});
                moves.push_back({0, i});
                moves.push_back({0, -i});
            }

            for (int i = 1; i <= 7; i++)
            {
                moves.push_back({i, i});
                moves.push_back({-i, i});
                moves.push_back({-i, -i});
                moves.push_back({i, -i}); 
            }
            pieceTexture.loadFromFile(resDir + "bQ.png"); 
        break;
        }
        case pieceType::wKing: //King
        {
            moves = {{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}};
            pieceTexture.loadFromFile(resDir + "wK.png"); 
        break;
        }
    }
    pieceSprite.setTexture(pieceTexture);
};

void piece::drawSprite(sf::RenderWindow& win)
{
    win.draw(pieceSprite);
}

void piece::drawMoves(sf::RenderWindow& win)
{
    win.draw(boxSprite);

    for (sf::Sprite sprite : moveSprites)
    {
        win.draw(sprite);
    }
}

sf::FloatRect piece::bounds()
{
    return pieceSprite.getGlobalBounds();
}

void piece::activate()
{   
    active = true;
}

bool piece::isActive()
{
    return active;
}

void piece::release()
{
    active = false;
}

void piece::toggle()
{
    selected = !selected;
}

bool piece::toggled()
{
    return selected;
}