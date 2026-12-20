#pragma once
#include <vector>
#include <iostream>
#include <cmath>
#include <algorithm>



enum Dir { RIGHT = 0, UP = 1, LEFT = 2, DOWN = 3 };


class Mesh
{
public:
    int W, H;
											// each cell has 4 directions (right, up, left, down):
	std::vector<double> in;							// what enters the cell 
	std::vector<double> eq;						 //local equilibrium
	std::vector<double> out;						// what leaves the cell
														//one value per cell:
	std::vector<double> conc;						// concentration 
	std::vector<int> wall;						// 1-> wall 0 -> no wall																		 // 1 -> wall , 0 -> empty

																															// Constructor; 4 integers per cell for in and out
	Mesh(int w, int h): W(w), H(h),in(w* h * 4, 0.0), eq(w* h * 4, 0.0), out(w* h * 4, 0.0),conc(w* h, 0.0), wall(w* h, 0) {}
																																	// Get the index of cell
	int idx(int x, int y) const { return y * W + x; }
    bool isWall(int x, int y) const;
	void setWall(int x, int y, bool value);

	double& In(int x, int y, int d) { return in[idx(x, y) * 4 + d]; }
	double& Eq(int x, int y, int d) { return eq[idx(x, y) * 4 + d]; }
	double& Out(int x, int y, int d) { return out[idx(x, y) * 4 + d]; }
	double& C(int x, int y) { return conc[idx(x, y)]; }

	void clearFields();

};

class Core {

public:
	double tau = 1.5;
	Core() = default;

	void buildChamber(Mesh& mesh);
	void fillConcentration(Mesh& mesh, double c, int x0, int y0, int x1, int y1);
	void reset(Mesh& mesh);

	void computeConcentration(Mesh& mesh);
	void computeEquilibrium(Mesh& mesh);
	void relax(Mesh& mesh);
	void collision(Mesh& mesh);
	void streaming(Mesh& mesh);
	void step(Mesh& mesh);
	double totalConcentration(Mesh& mesh);
	void loadTest(Mesh& mesh, int n);


};