#pragma once
#include "G4SystemOfUnits.hh"
#include "G4PhysicalConstants.hh"
#include "globals.hh"
#include <array>

namespace SimConfig {

  // ===== World =====
  static constexpr G4double WORLD_SIZE_X = 10.0*m;
  static constexpr G4double WORLD_SIZE_Y = 10.0*m;
  static constexpr G4double WORLD_SIZE_Z = 15.0*m;

  // ===== Target (Iron) =====
  static constexpr G4double TARGET_THICKNESS = 0.008*mm;
  static constexpr G4double TARGET_SIZE_X    = 0.10*m;
  static constexpr G4double TARGET_SIZE_Y    = 0.10*m;
  static constexpr G4double TARGET_Z_CENTER  = 0.0*mm;

  // ===== Beam =====
  static constexpr G4double BEAM_ENERGY    = 110.0*MeV;
  static constexpr G4double BEAM_RADIUS    = 0.5*mm;
  static constexpr G4double BEAM_Z_START   = -1.0*mm;
  static constexpr G4int    BEAM_PARTICLES_PER_EVENT = 1;



  // ===== Magnet (Uniform Dipole Field in y) =====
  static constexpr std::array<G4double,2> MAGNET_Z_START   = {0.25*m, 4.1*m};
  static constexpr std::array<G4double,2> MAGNET_LENGTH    = {0.6*m, 0.1*m};
  static constexpr std::array<G4double,2> MAGNET_Z_END     = {MAGNET_Z_START[0] + MAGNET_LENGTH[0], MAGNET_Z_START[1] + MAGNET_LENGTH[1]};
  static constexpr std::array<G4double,2> MAGNET_APERTURE_X= {4*m, 3.5*m};
  static constexpr std::array<G4double,2> MAGNET_APERTURE_Y= {4*m, 3.5*m};
  static constexpr std::array<G4double,2> MAGNET_BDL       = {-0.5367*tesla*m, 0.02*tesla*m};
  static constexpr std::array<G4double,2> MAGNET_BY        = {-0.5367*tesla, MAGNET_BDL[1] / MAGNET_LENGTH[1]};    
  static constexpr std::array<G4double,2> MAGNET_Z_CENTER  = {MAGNET_Z_START[0] + 0.5*MAGNET_LENGTH[0], MAGNET_Z_START[1] + 0.5*MAGNET_LENGTH[1]};


  
  // ===== Collimator (Tungsten) =====
  static constexpr G4double COLLIMATOR_THICKNESS = 5.0*cm;                           // 1 cm
  static constexpr std::array<G4double,2> COLLIMATOR_Z_CENTER  = {-0.25*m, MAGNET_Z_END[0] + 0.125*m};
  static constexpr G4double COLLIMATOR_OUTER_X   = 10*cm;                              // outer frame size
  static constexpr G4double COLLIMATOR_OUTER_Y   = 10*cm;
  static constexpr G4double COLLIMATOR_HOLE_X    = 5*cm;                  // hole same size as magnet aperture
  static constexpr G4double COLLIMATOR_HOLE_Y    = 5*cm;

  // === beamdump (Graphite center, borated polyethylene walls) ===
  static constexpr G4double BEAMDUMP_THICKNESS = 0.10*m;
  static constexpr G4double BEAMDUMP_RADIUS    = 0.05*m;
  static constexpr G4double BEAMDUMP_R_INNER   = 0.03*m;
  static constexpr G4double BEAMDUMP_L_INNER  = 0.08*m;
  static constexpr G4double BEAMDUMP_Z_CENTER  = 0.05*m;//place within first magnet



  // Tracking planes 
  static constexpr G4int    DET_NARMS = 2;
  static constexpr G4int    DET_NPLANES = 4;
  static constexpr G4double DET_THICKNESS = 0.30*mm;
  static constexpr G4double DET_HEIGHT    = 2*m;
  static constexpr std::array<G4double,DET_NPLANES> ARM_X = {0.075*m,0.075*m,0.075*m,0.075*m};
  static constexpr std::array<G4double,DET_NPLANES> DET_WIDTHS = { 1.6*m, 1.6*m, 1.6*m, 1.6*m };
  static constexpr std::array<G4double,DET_NPLANES> DET_Z = {- 0.25*m, -0.75*m, -1.25*m, -1.75*m};

  // ===== Materials names =====
  static constexpr const char* MAT_WORLD    = "G4_Galactic";
  static constexpr const char* MAT_TARGET   = "G4_Fe";
  static constexpr const char* MAT_MAGNET   = "G4_Galactic";
  static constexpr const char* MAT_DETECTOR = "G4_Si";
  static constexpr const char* MAT_COLLIMATOR = "G4_W";
  static constexpr const char* MAT_BEAMDUMP = "G4_GRAPHITE";
  static constexpr const char* MAT_BEAMDUMP_WALL = "G4_W";//need to build this material in code

	

  // ===== Analysis output (ROOT with Geant4 analysis) =====
  static constexpr const char* OUT_FILE_BASENAME = "sim"; // "sim.root" will be created

  // ===== Run control =====
  static constexpr G4int DEFAULT_EVENTS = 1000;

} // namespace SimConfig
