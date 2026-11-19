#pragma once

#include "G4String.hh"
#include <vector>
#include "G4SystemOfUnits.hh"
using std::vector;

class Settings
{
    public:
    int gunMode = 0; // 0: default (e+ and e-), 1: e- Only, 2: e+ Only, 3: e- beam, 4: e+ beam
    double thetaMin = 0*deg;
    double thetaMax = 180*deg;
    double phiMin = -180*deg;
    double phiMax = 180*deg;
    Settings();
    ~Settings();
};

extern Settings* const globalSettings;


