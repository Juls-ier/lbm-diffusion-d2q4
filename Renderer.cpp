#include "Renderer.h"


Renderer::Renderer(int cellSize) : cellSize(cellSize), vertices(sf::Quads){}

static const sf::Color WALL_COLOR(215, 220, 230);
static const sf::Color LOW_COLOR(255, 255, 255);     
static const sf::Color HIGH_COLOR (12, 22, 85);    
static sf::Color lerpColor(const sf::Color& a, const sf::Color& b, double t)
{
    return sf::Color(
        static_cast<sf::Uint8>(a.r + (b.r - a.r) * t),
        static_cast<sf::Uint8>(a.g + (b.g - a.g) * t),
        static_cast<sf::Uint8>(a.b + (b.b - a.b) * t));
}

void Renderer::addCell(int x, int y, sf::Color color)
{
    float s = static_cast<float>(cellSize);
    float px = x * s;
    float py = y * s;
    vertices.append(sf::Vertex(sf::Vector2f(px, py), color));
    vertices.append(sf::Vertex(sf::Vector2f(px + s, py), color));
    vertices.append(sf::Vertex(sf::Vector2f(px + s, py + s), color));
    vertices.append(sf::Vertex(sf::Vector2f(px, py + s), color));
}

void Renderer::draw(sf::RenderWindow& window, Mesh& mesh)
{
    vertices.clear();

    const double range = (cMax > cMin) ? (cMax - cMin) : 1.0;

    for (int y = 0; y < mesh.H; ++y)
        for (int x = 0; x < mesh.W; ++x)
        {
            if (mesh.isWall(x, y))
            {
                addCell(x, y, WALL_COLOR);
                continue;
            }

            double t = (mesh.C(x, y) - cMin) / range;  
            t = std::min(1.0, std::max(0.0, t));
            addCell(x, y, lerpColor(LOW_COLOR, HIGH_COLOR, t));
        }

    window.draw(vertices);
}