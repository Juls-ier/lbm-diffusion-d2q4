#pragma once

#include <SFML/Graphics.hpp>
#include "Core.h"
#include "Renderer.h"

class App
{
private:

    static const int CELL = 8;        
    static const int GRID_W = 100;      
    static const int GRID_H = 100;
    static const int STEPS_PER_FRAME = 1;

    sf::RenderWindow window;
    Mesh mesh;         
    Core core;
    Renderer renderer;

    bool paused = true;
    bool stepOnce = false;

    bool screenshotRequested = false;
    int  stepsPerFrame = STEPS_PER_FRAME;

    long long stepCount = 0;
    int  particlesAtStart = 0;


    void input_reader();
    void update();
    void render();
    void restart();
    void startTest(int n);
    
    void saveScreenshot();
    void computeDensities(double& left, double& right);
    void updateTitle();


public:
    
    App();
    void run();
};