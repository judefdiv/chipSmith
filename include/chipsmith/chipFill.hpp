/**
 * Author:      Jude de Villiers
 * Origin:      E&E Engineering - Stellenbosch University
 * For:         Supertools, Coldflux Project - IARPA
 * Created:     2020-04-21
 * Modified:
 * license:
 * Description: Creates and populates the GDS chip
 * File:        chipFill.hpp
 */

#ifndef chipfill
#define chipfill

#include <string>
#include <vector>
#include <map>
#include <set>
#include <iostream>
#include <cmath>
#include "toml/toml.hpp"
#include "chipsmith/ParserLef.hpp"
#include "chipsmith/ParserDef.hpp"
#include "gdscpp/gdsCpp.hpp"

using namespace std;

int constrain(int inVal, int lowerLimit, int upperLimit);

class chipSmith{
  private:
    string name;

    lef_file lefFile;
    def_file defFile;

    gdscpp gdsF;

    vector<string> usedGates;

    map<string, string> gdsFileLoc;
    map<string, string> lef2gdsNames;
    map<string, string> gdsFillFileLoc;
	
	// NEW: layer translation and GDS mapping
    map<string, string> layerLookup;    // DEF layer -> canonical metal (e.g. "metal1" -> "M1")
    map<string, int> metalLayerGds;  // canonical metal -> GDS layer number (e.g. "M1" -> 10)'
	
	// NEW: via strategy
    // from canonical metal layer -> (to canonical layer -> GDS via cell name)
    map<string, map<string, string>> viaStrategy;

    // map<string, vector<int>> cellSize;
    vector<vector<vector<bool>>> grid;
    // grid[0] - All; grid[n] - M_n;

    bool fillEnable = true;
    unsigned int gateHeight = 0;
    float PTLwidth = 0;
	float mainBiasLineWidth = 0;  // NEW: width of main bias grid lines
    float biasBranchWidth   = 0;  // NEW: width of bias branches to gates
    vector<int> fillCor;
    unsigned int gridSize = 0;
    map<string, int> GateBiasCorX;

    // Grid limits (size of the grid)
    unsigned int gridLX = 0;
    unsigned int gridLY = 0;

    map<string, vector<int>> cellSizes;

    int importGates();
    int importFill();
    int placeGates();
    int placeNets();
    int placeFill();
    int placeBias();
	
	double cfgUnits = 1e-6;   // e.g., microns from config
    double gdsUnits = 1e-9;   // gdsForge writes in 1e-9 meters
    double U = 1000.0;        // scale = cfgUnits / gdsUnits (default 1e-6 / 1e-9)

    // helper to convert “config units” → integer GDS database units
    inline int toGDSi(double v) const { return (int)std::lround(v * U); }

  public:
    chipSmith(){};
    ~chipSmith(){};

    int importData(const string &lefFileName,
                   const string &defFileName,
                   const string &conFileName);

    int toGDS(const string &gdsFileName);
};

#endif