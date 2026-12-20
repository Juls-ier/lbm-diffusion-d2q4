#include "Core.h"
#include <cmath>
#include <sstream>
#include <fstream>
#include <algorithm>

bool Mesh::isWall(int x, int y) const 
{
	if (x < 0 || y < 0 || x >= W || y >= H) // Out of bounds
    {
        return true;
    }
    return wall[idx(x, y)] == 1;
}

void Mesh::setWall(int x, int y, bool value)
{
    if (x < 0 || y < 0 || x >= W || y >= H) return;
    wall[idx(x, y)] = value ? 1 : 0;
}


// all fields are set to zero
void Mesh::clearFields()
{
    std::fill(in.begin(), in.end(), 0.0);
    std::fill(eq.begin(), eq.end(), 0.0);
    std::fill(out.begin(), out.end(), 0.0);
    std::fill(conc.begin(), conc.end(), 0.0);
}



//-------------------- CORE ------------------

// DX and DY arrays define the direction vectors for right, up, left, and down movements in the grid. 
// The WEIGHT constant is used to calculate the equilibrium distribution based on the concentration at each cell.
static const int    DX[4] = { 1, 0, -1, 0 };
static const int    DY[4] = { 0, -1, 0, 1 };
static const double WEIGHT = 0.25;



void Core::buildChamber(Mesh& mesh)
{
    const int W = mesh.W;
    const int H = mesh.H;
    const int T = 2;

    std::fill(mesh.wall.begin(), mesh.wall.end(), 0);

    for (int t = 0; t < T; ++t)
    {
        for (int x = 0; x < W; ++x) { mesh.setWall(x, t, true); mesh.setWall(x, H - 1 - t, true); }
        for (int y = 0; y < H; ++y) { mesh.setWall(t, y, true); mesh.setWall(W - 1 - t, y, true); }
    }

    const int partX = W / 3;
    const int gapCenter = static_cast<int>(H * 0.44);
    const int gapHalf = 16;
    for (int y = 0; y < H; ++y)
    {
        if (std::abs(y - gapCenter) <= gapHalf) continue;
        for (int t = 0; t < T; ++t)
            mesh.setWall(partX + t, y, true);
    }
}

//sets c and in values for a rectangular region defined by (x0, y0) to (x1, y1)
void Core::fillConcentration(Mesh& mesh, double c, int x0, int y0, int x1, int y1)
{
    for (int y = y0; y < y1; ++y)
        for (int x = x0; x < x1; ++x)
        {
            if (mesh.isWall(x, y)) continue;
            mesh.C(x, y) = c;
            for (int d = 0; d < 4; ++d)
                mesh.In(x, y, d) = WEIGHT * c;
        }
}


// sets initial state 
void Core::reset(Mesh& mesh)
{
    mesh.clearFields();
    buildChamber(mesh);
    fillConcentration(mesh, 1.00, 0, 0, mesh.W / 3, mesh.H);        
    fillConcentration(mesh, 0.97, mesh.W / 3, 0, mesh.W, mesh.H);   
}

// compute the concentration at each cell by summing the incoming values from all directions

void Core::computeConcentration(Mesh& mesh)
{
    #pragma omp parallel for
    for (int y = 0; y < mesh.H; ++y)
        for (int x = 0; x < mesh.W; ++x)
        {
            if (mesh.isWall(x, y)) continue;
            double c = 0.0;
            for (int d = 0; d < 4; ++d) c += mesh.In(x, y, d);
            mesh.C(x, y) = c;
        }
}

// compute the equilibrium distribution for each cell based on its concentration

void Core::computeEquilibrium(Mesh& mesh)
{
    #pragma omp parallel for
    for (int y = 0; y < mesh.H; ++y)
        for (int x = 0; x < mesh.W; ++x)
        {
            if (mesh.isWall(x, y)) continue;
            for (int d = 0; d < 4; ++d)
                mesh.Eq(x, y, d) = WEIGHT * mesh.C(x, y);
        }
}

// relax the system towards equilibrium based on the relaxation time tau

void Core::relax(Mesh& mesh)
{
    #pragma omp parallel for
    for (int y = 0; y < mesh.H; ++y)
        for (int x = 0; x < mesh.W; ++x)
        {
            if (mesh.isWall(x, y)) continue;
            for (int d = 0; d < 4; ++d)
                mesh.Out(x, y, d) = mesh.In(x, y, d) + (mesh.Eq(x, y, d) - mesh.In(x, y, d)) / tau;
        }
}

//three steps of the LBM algorythm
void Core::collision(Mesh& mesh)
{
    computeConcentration(mesh);
    computeEquilibrium(mesh);
    relax(mesh);
}


// streaming step: move the out values to the in values of neighboring cells
void Core::streaming(Mesh& mesh)
{
    #pragma omp parallel for
    for (int y = 0; y < mesh.H; ++y)
        for (int x = 0; x < mesh.W; ++x)
        {
            if (mesh.isWall(x, y)) continue;

            for (int d = 0; d < 4; ++d)
            {
                int sx = x - DX[d];
                int sy = y - DY[d];

                if (mesh.isWall(sx, sy))
                    mesh.In(x, y, d) = mesh.Out(x, y, (d + 2) % 4);   
                else
                    mesh.In(x, y, d) = mesh.Out(sx, sy, d);        
            }
        }
}

void Core::step(Mesh& mesh)
{
    collision(mesh);
    streaming(mesh);
}

double Core::totalConcentration(Mesh& mesh)
{
    double sum = 0.0;
    for (int y = 0; y < mesh.H; ++y)
        for (int x = 0; x < mesh.W; ++x)
        {
            if (mesh.isWall(x, y)) continue;
            for (int d = 0; d < 4; ++d) sum += mesh.In(x, y, d);
        }
    return sum;
}

void Core::loadTest(Mesh& mesh, int n)
{
    mesh.clearFields();
    buildChamber(mesh);

    if (n == 1)        
    {
        fillConcentration(mesh, 1.0, mesh.W / 6, mesh.H / 2, mesh.W / 6 + 1, mesh.H / 2 + 1);
    }
    else if (n == 2)     
    {
        fillConcentration(mesh, 1.0, 0, 0, mesh.W / 3, mesh.H);
    }
    else                
    {
        reset(mesh);
    }
}