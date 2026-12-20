#pragma once
#include <SFML/Graphics.hpp>
#include "Core.h"

class Renderer
{
private:
	int cellSize;
	sf::VertexArray vertices;
	double cMin = 0.95;
	double cMax = 1.00;
	void addCell(int x, int y, sf::Color color);
public:

	Renderer(int cellSize = 4);
	void setRange(double lo, double hi) { cMin = lo; cMax = hi; }
	void draw(sf::RenderWindow& window, Mesh& mesh);

};